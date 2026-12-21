// Acesso generico as tabelas. TODA gravacao passa por aqui: modo somente leitura,
// backup da linha antes, registro em log e conferencia de alteracao concorrente.
// Duas implementacoes: SQL Server (OdbcSource) e demonstracao em memoria (DemoSource).
#pragma once
#include "common.h"
#include "config.h"
#include "db.h"

namespace mu
{
enum DbId { ACC = 0, CHR = 1 };

// "AAAA-MM-DD[ HH:MM[:SS]]" -> "AAAA-MM-DDTHH:MM:SS": o SQL Server nao troca dia e mes, seja qual for o idioma
inline wstring IsoDate(const wstring & v)
{
	if (v.size() < 10 || v[4] != L'-' || v[7] != L'-') return v;
	wstring s = v;
	if (s.size() == 10) return s + L"T00:00:00";
	if (s[10] == L' ') s[10] = L'T';
	if (s.size() == 16) s += L":00";
	return s;
}

struct Filter
{
	enum Op { EQ, LIKE, ISNULL };
	wstring col, value;
	Op op = EQ;
};

struct Column
{
	wstring name, type;
	int size = 0;
	bool identity = false, nullable = true, primary = false;

	bool isBinary() const { return type == L"binary" || type == L"varbinary" || type == L"image"; }
	// tipos que comparam exatamente como texto (usados na conferencia de concorrencia)
	bool comparable() const
	{
		return (isBinary() && type != L"image") || type == L"int" || type == L"bigint" || type == L"smallint" || type == L"tinyint" || type == L"bit" ||
			type == L"varchar" || type == L"char" || type == L"nvarchar";
	}
};

class Source
{
public:
	bool readOnly = true;
	bool demo = false;
	fs::path backupDir;
	wstring error;
	std::function<void(bool ok, const wstring & message)> onEvent;	// resultado de cada gravacao (janela de log)
	std::function<void(const wstring & sql)> onSql;					// comando enviado ao banco (opcional)

	virtual ~Source() {}

	void Emit(bool ok, const wstring & message)
	{
		if (onEvent) onEvent(ok, message);
	}

	virtual bool Schema(DbId db, const wstring & table, std::vector<Column> & cols) = 0;
	virtual bool TableList(DbId db, std::vector<wstring> & tables) = 0;
	// where = E; anyLike = OU (busca)
	virtual bool Select(DbId db, const wstring & table, const std::vector<Filter> & where, const std::vector<Filter> & anyLike,
		const wstring & orderBy, int limit, Table & out) = 0;
	virtual long long NextSerial() = 0;
	virtual long long NextGremorySerial() = 0;

	bool Exists(DbId db, const wstring & table)
	{
		std::vector<Column> c;
		return Schema(db, table, c) && !c.empty();
	}

	bool One(DbId db, const wstring & table, const std::vector<Filter> & where, Row & row)
	{
		Table t;
		row.clear();
		if (!Select(db, table, where, {}, L"", 1, t) || t.size() == 0) return false;
		row = t.row(0);
		return true;
	}

	// altera as colunas de 'set' (ausente em 'nulls' = valor texto; binario = hex).
	// 'old' = valores lidos antes: se o banco mudou nesse meio tempo, nada e gravado.
	bool Update(DbId db, const wstring & table, const std::vector<Filter> & where, const Row & set, const std::set<wstring> & nulls,
		const Row * old)
	{
		if (set.empty() && nulls.empty()) return true;
		error.clear();
		wstring cols;
		for (const auto & kv : set) cols += (cols.empty() ? L"" : L", ") + kv.first;
		for (const auto & c : nulls) cols += (cols.empty() ? L"" : L", ") + c;
		const bool ok = UpdateRows(db, table, where, set, nulls, old);
		Emit(ok, (ok ? L"Alteracao gravada em " : L"Falha ao alterar ") + Describe(table, where) + L" [" + cols + L"]" + (ok ? L"" : L": " + error));
		return ok;
	}

private:
	static wstring Describe(const wstring & table, const std::vector<Filter> & where)
	{
		wstring s = table;
		for (const Filter & f : where) s += L" " + f.col + L"=" + f.value.substr(0, 24);
		return s;
	}

	bool AccountsOffline(DbId db, const wstring & table, const std::vector<Filter> & where)
	{
		const wstring name = Lower(table);
		if (name != L"character" && name != L"warehouse" && name != L"accountcharacter") return true;
		Table rows;
		if (!Select(db, table, where, {}, L"", 0, rows)) return false;
		for (size_t i = 0; i < rows.size(); ++i)
		{
			const wstring account = Get(rows.row(i), name == L"accountcharacter" ? L"Id" : L"AccountID");
			Table stat;
			if (account.empty()) continue;
			if (!Select(ACC, L"MEMB_STAT", { { L"memb___id", account }, { L"ConnectStat", L"1" } }, {}, L"", 1, stat)) return false;
			if (stat.size() != 0)
			{
				error = L"A conta " + account + L" esta ONLINE: o servidor sobrescreveria a alteracao. Peca para deslogar.";
				return false;
			}
		}
		return true;
	}

	bool UpdateRows(DbId db, const wstring & table, const std::vector<Filter> & where, const Row & set, const std::set<wstring> & nulls,
		const Row * old)
	{
		if (!CanWrite()) return false;
		if (where.empty()) { error = L"Gravacao sem filtro bloqueada."; return false; }
		if (!AccountsOffline(db, table, where)) return false;
		if (!Backup(db, table, where)) return false;

		std::vector<Filter> guard = where;
		if (old)
		{
			std::vector<Column> cols;
			Schema(db, table, cols);
			for (const Column & c : cols)
			{
				if (!c.comparable() || (set.count(c.name) == 0 && nulls.count(c.name) == 0)) continue;
				auto it = old->find(c.name);
				if (it == old->end()) guard.push_back({ c.name, L"", Filter::ISNULL });
				else guard.push_back({ c.name, it->second, Filter::EQ });
			}
		}

		const long long n = DoUpdate(db, table, guard, set, nulls);
		if (n < 0) return false;
		if (n == 0) { error = L"Nada gravado: o registro mudou no banco (ou nao existe). Recarregue e tente de novo."; return false; }

		Audit(L"UPDATE", db, table, where, set);
		return true;
	}

public:
	bool Insert(DbId db, const wstring & table, const Row & values)
	{
		error.clear();
		const bool ok = CanWrite() && DoInsert(db, table, values);
		if (ok) Audit(L"INSERT", db, table, {}, values);
		Emit(ok, ok ? L"Registro incluido em " + table : L"Falha ao incluir em " + table + L": " + error);
		return ok;
	}

	bool Delete(DbId db, const wstring & table, const std::vector<Filter> & where)
	{
		error.clear();
		const bool ok = DeleteRows(db, table, where);
		Emit(ok, (ok ? L"Registro excluido de " : L"Falha ao excluir de ") + Describe(table, where) + (ok ? L"" : L": " + error));
		return ok;
	}

private:
	bool DeleteRows(DbId db, const wstring & table, const std::vector<Filter> & where)
	{
		if (!CanWrite()) return false;
		if (where.empty()) { error = L"Exclusao sem filtro bloqueada."; return false; }
		if (!AccountsOffline(db, table, where)) return false;
		if (!Backup(db, table, where)) return false;
		if (DoDelete(db, table, where) < 0) return false;
		Audit(L"DELETE", db, table, where, {});
		return true;
	}

public:
	// arquivo de backup: banco, tabela, filtro e todas as linhas afetadas
	bool Restore(const fs::path & file, wstring & summary)
	{
		if (!CanWrite()) return false;
		wstring text;
		if (!ReadUtf8(file, text)) { error = L"Nao foi possivel ler o backup."; return false; }

		DbId db = CHR;
		wstring table;
		std::vector<Filter> where;
		std::vector<Row> rows;

		for (size_t pos = 0; pos < text.size();)
		{
			size_t end = text.find(L'\n', pos);
			if (end == wstring::npos) end = text.size();
			wstring line = text.substr(pos, end - pos);
			pos = end + 1;
			if (!line.empty() && line.back() == L'\r') line.pop_back();

			const size_t t1 = line.find(L'\t'), t2 = t1 == wstring::npos ? wstring::npos : line.find(L'\t', t1 + 1);
			const wstring tag = line.substr(0, t1);
			const wstring a = t1 == wstring::npos ? L"" : line.substr(t1 + 1, t2 == wstring::npos ? wstring::npos : t2 - t1 - 1);
			const wstring b = t2 == wstring::npos ? L"" : line.substr(t2 + 1);

			if (tag == L"DB") db = a == L"0" ? ACC : CHR;
			else if (tag == L"TABLE") table = a;
			else if (tag == L"WHERE") where.push_back({ a, b, Filter::EQ });
			else if (tag == L"ROW") rows.emplace_back();
			else if (tag == L"COL" && !rows.empty()) rows.back()[a] = Unescape(b);
		}

		std::vector<Column> cols;
		if (table.empty() || rows.empty() || !Schema(db, table, cols)) { error = L"Arquivo de backup invalido."; return false; }

		int done = 0;
		for (const Row & r : rows)
		{
			// identifica a linha pela chave primaria; sem chave, pelo filtro original
			std::vector<Filter> key;
			for (const Column & c : cols)
				if (c.primary && r.count(c.name)) key.push_back({ c.name, r.at(c.name), Filter::EQ });
			if (key.empty()) key = where;
			if (key.empty()) continue;

			Row set, current;
			std::set<wstring> nulls;
			for (const Column & c : cols)
			{
				if (c.identity) continue;
				if (r.count(c.name)) set[c.name] = r.at(c.name);
				else if (c.nullable) nulls.insert(c.name);
			}

			const bool ok = One(db, table, key, current) ? Update(db, table, key, set, nulls, nullptr) : Insert(db, table, set);
			if (!ok) return false;
			++done;
		}

		summary = L"Restauradas " + ToStr(done) + L" linha(s) em " + table + L".";
		return true;
	}

protected:
	virtual long long DoUpdate(DbId db, const wstring & table, const std::vector<Filter> & where, const Row & set, const std::set<wstring> & nulls) = 0;
	virtual bool DoInsert(DbId db, const wstring & table, const Row & values) = 0;
	virtual long long DoDelete(DbId db, const wstring & table, const std::vector<Filter> & where) = 0;

	bool CanWrite()
	{
		if (readOnly) { error = L"Editor em modo SOMENTE LEITURA. Desmarque em Conexao para gravar."; return false; }
		return true;
	}

	static wstring Escape(const wstring & v)
	{
		wstring o;
		for (wchar_t c : v)
		{
			if (c == L'\\') o += L"\\\\";
			else if (c == L'\n') o += L"\\n";
			else if (c == L'\r') o += L"\\r";
			else if (c == L'\t') o += L"\\t";
			else o += c;
		}
		return o;
	}

	static wstring Unescape(const wstring & v)
	{
		wstring o;
		for (size_t i = 0; i < v.size(); ++i)
		{
			if (v[i] == L'\\' && i + 1 < v.size())
			{
				const wchar_t n = v[++i];
				o += n == L'n' ? L'\n' : n == L'r' ? L'\r' : n == L't' ? L'\t' : n;
			}
			else o += v[i];
		}
		return o;
	}

	bool Backup(DbId db, const wstring & table, const std::vector<Filter> & where)
	{
		Table t;
		if (!Select(db, table, where, {}, L"", 2000, t)) { error = L"Backup falhou, nada foi gravado: " + error; return false; }
		if (t.size() == 0) return true;

		std::error_code ec;
		fs::create_directories(backupDir, ec);

		wstring text = L"DB\t" + ToStr(db) + L"\r\nTABLE\t" + table + L"\r\n";
		wstring tag;
		for (const Filter & f : where)
		{
			if (f.op == Filter::EQ && f.value.size() < 64) { text += L"WHERE\t" + f.col + L"\t" + f.value + L"\r\n"; tag += L"_" + f.value; }
		}
		for (size_t i = 0; i < t.size(); ++i)
		{
			text += L"ROW\r\n";
			for (const auto & kv : t.row(i))
				text += L"COL\t" + kv.first + L"\t" + Escape(kv.second) + L"\r\n";
		}

		for (wchar_t & c : tag)
			if (wcschr(L"\\/:*?\"<>|", c)) c = L'-';

		static int seq = 0;
		const fs::path file = backupDir / (TimeStamp(L"%Y%m%d_%H%M%S") + L"_" + ToStr(++seq) + L"_" + table + tag.substr(0, 40) + L".bak.txt");

		if (!WriteUtf8(file, text, false)) { error = L"Nao consegui escrever o backup em " + file.wstring() + L". Nada foi gravado."; return false; }
		return true;
	}

	void Audit(const wchar_t * op, DbId db, const wstring & table, const std::vector<Filter> & where, const Row & set)
	{
		wstring line = wstring(demo ? L"[DEMO] " : L"") + op + L" " + (db == ACC ? L"acc." : L"chr.") + table;
		for (const Filter & f : where) line += L" " + f.col + L"=" + f.value.substr(0, 40);
		line += L" |";
		for (const auto & kv : set)
		{
			const bool secret = kv.first == L"memb__pwd" || kv.first == L"pw";
			line += L" " + kv.first + L"=" + (secret ? wstring(L"***") : kv.second.size() > 48 ? L"(" + ToStr(kv.second.size()) + L" chars)" : kv.second);
		}
		AuditLog(line);
	}
};

// ---------------------------------------------------------------- SQL Server
class OdbcSource : public Source
{
public:
	bool Open(const Config & cfg)
	{
		if (!m_db[ACC].Open(cfg.server, cfg.accountDb, cfg.user, cfg.pass)) { error = cfg.accountDb + L": " + m_db[ACC].error(); return false; }
		if (!m_db[CHR].Open(cfg.server, cfg.characterDb, cfg.user, cfg.pass)) { error = cfg.characterDb + L": " + m_db[CHR].error(); return false; }
		return true;
	}

	bool Schema(DbId db, const wstring & table, std::vector<Column> & cols) override
	{
		auto & cache = m_schema[db];
		const wstring key = Lower(table);
		auto it = cache.find(key);
		if (it != cache.end()) { cols = it->second; return true; }

		Table t;
		const wstring sql =
			L"SELECT c.name, TYPE_NAME(c.system_type_id), c.max_length, c.is_identity, c.is_nullable, "
			L"CASE WHEN EXISTS (SELECT 1 FROM sys.index_columns ic JOIN sys.indexes i ON i.object_id = ic.object_id AND i.index_id = ic.index_id "
			L"WHERE i.is_primary_key = 1 AND ic.object_id = c.object_id AND ic.column_id = c.column_id) THEN 1 ELSE 0 END "
			L"FROM sys.columns c WHERE c.object_id = OBJECT_ID(?) ORDER BY c.column_id";

		if (!m_db[db].Query(sql, { Param(L"dbo." + Quote(table)) }, &t)) { error = m_db[db].error(); return false; }

		cols.clear();
		for (const auto & r : t.rows)
		{
			Column c;
			c.name = r[0];
			c.type = Lower(r[1]);
			c.size = (int)ToInt(r[2]);
			c.identity = r[3] == L"1";
			c.nullable = r[4] == L"1";
			c.primary = r[5] == L"1";
			cols.push_back(c);
		}
		if (!cols.empty()) cache[key] = cols;
		return true;
	}

	bool TableList(DbId db, std::vector<wstring> & tables) override
	{
		Table t;
		if (!m_db[db].Query(L"SELECT name FROM sys.tables ORDER BY name", {}, &t)) { error = m_db[db].error(); return false; }
		tables.clear();
		for (const auto & r : t.rows) tables.push_back(r[0]);
		return true;
	}

	bool Select(DbId db, const wstring & table, const std::vector<Filter> & where, const std::vector<Filter> & anyLike,
		const wstring & orderBy, int limit, Table & out) override
	{
		std::vector<Param> params;
		wstring sql = L"SELECT " + (limit > 0 ? L"TOP " + ToStr(limit) + L" " : L"") + L"* FROM dbo." + Quote(table);
		wstring cond = Conditions(db, table, where, params);

		wstring likes;
		for (const Filter & f : anyLike)
		{
			if (!likes.empty()) likes += L" OR ";
			likes += L"CAST(" + Quote(f.col) + L" AS nvarchar(200)) LIKE ?";
			params.push_back(Param(L"%" + LikeText(f.value) + L"%"));
		}
		if (!likes.empty()) cond += (cond.empty() ? L"(" : L" AND (") + likes + L")";
		if (!cond.empty()) sql += L" WHERE " + cond;
		if (!orderBy.empty()) sql += L" ORDER BY " + orderBy;

		out = Table();
		if (!m_db[db].Query(sql, params, &out, nullptr, 500000)) { error = m_db[db].error(); return false; }
		return true;
	}

	long long NextSerial() override { return Serial(L"EXEC dbo.WZ_GetItemSerial2 1"); }
	long long NextGremorySerial() override { return Serial(L"EXEC dbo.IGC_GetGremoryCaseSerial 1"); }

protected:
	long long DoUpdate(DbId db, const wstring & table, const std::vector<Filter> & where, const Row & set, const std::set<wstring> & nulls) override
	{
		std::vector<Param> params;
		wstring list;
		for (const auto & kv : set)
		{
			list += (list.empty() ? L"" : L", ") + Quote(kv.first) + L" = ?";
			params.push_back(Value(db, table, kv.first, kv.second));
		}
		for (const wstring & c : nulls)
			list += (list.empty() ? L"" : L", ") + Quote(c) + L" = NULL";

		const wstring sql = L"UPDATE dbo." + Quote(table) + L" SET " + list + L" WHERE " + Conditions(db, table, where, params);
		long long n = 0;
		if (onSql) onSql(sql);
		if (!m_db[db].Query(sql, params, nullptr, &n)) { error = m_db[db].error(); return -1; }
		return n;
	}

	bool DoInsert(DbId db, const wstring & table, const Row & values) override
	{
		std::vector<Param> params;
		wstring names, marks;
		for (const auto & kv : values)
		{
			names += (names.empty() ? L"" : L", ") + Quote(kv.first);
			marks += marks.empty() ? L"?" : L", ?";
			params.push_back(Value(db, table, kv.first, kv.second));
		}
		const wstring sql = L"INSERT INTO dbo." + Quote(table) + L" (" + names + L") VALUES (" + marks + L")";
		if (onSql) onSql(sql);
		if (!m_db[db].Query(sql, params, nullptr))
		{
			error = m_db[db].error();
			return false;
		}
		return true;
	}

	long long DoDelete(DbId db, const wstring & table, const std::vector<Filter> & where) override
	{
		std::vector<Param> params;
		const wstring sql = L"DELETE FROM dbo." + Quote(table) + L" WHERE " + Conditions(db, table, where, params);
		long long n = 0;
		if (onSql) onSql(sql);
		if (!m_db[db].Query(sql, params, nullptr, &n)) { error = m_db[db].error(); return -1; }
		return n;
	}

private:
	long long Serial(const wchar_t * sql)
	{
		if (!CanWrite()) return -1;
		Table t;
		if (!m_db[CHR].Query(sql, {}, &t) || t.size() == 0) { error = L"Falha ao gerar serial: " + m_db[CHR].error(); return -1; }
		return ToInt(t.rows[0][0], -1);
	}

	static wstring Quote(const wstring & id)
	{
		wstring o = L"[";
		for (wchar_t c : id) { o += c; if (c == L']') o += L']'; }
		return o + L"]";
	}

	static wstring LikeText(const wstring & v)
	{
		wstring o;
		for (wchar_t c : v)
		{
			if (c == L'%' || c == L'_' || c == L'[') o += wstring(L"[") + c + L"]";
			else o += c;
		}
		return o;
	}

	Param Value(DbId db, const wstring & table, const wstring & col, const wstring & text)
	{
		std::vector<Column> cols;
		Schema(db, table, cols);
		for (const Column & c : cols)
		{
			if (_wcsicmp(c.name.c_str(), col.c_str()) != 0) continue;
			if (c.isBinary()) return Param(FromHex(text));
			if (c.type.find(L"date") != wstring::npos) return Param(IsoDate(text));
		}
		return Param(text);
	}

	wstring Conditions(DbId db, const wstring & table, const std::vector<Filter> & where, std::vector<Param> & params)
	{
		wstring cond;
		for (const Filter & f : where)
		{
			if (!cond.empty()) cond += L" AND ";
			if (f.op == Filter::ISNULL) cond += Quote(f.col) + L" IS NULL";
			else
			{
				cond += Quote(f.col) + (f.op == Filter::LIKE ? L" LIKE ?" : L" = ?");
				params.push_back(f.op == Filter::LIKE ? Param(L"%" + LikeText(f.value) + L"%") : Value(db, table, f.col, f.value));
			}
		}
		return cond;
	}

	Db m_db[2];
	std::map<wstring, std::vector<Column>> m_schema[2];
};

// ---------------------------------------------------------------- demonstracao (sem banco)
class DemoSource : public Source
{
public:
	struct Mem { std::vector<Column> cols; std::vector<Row> rows; };
	std::map<wstring, Mem> tables;	// chave: nome em minusculas
	long long serial = 1000;

	void Define(const wstring & name, const std::vector<std::pair<wstring, wstring>> & cols, const wstring & primary)
	{
		Mem & m = tables[Lower(name)];
		m.cols.clear();
		for (const auto & c : cols)
		{
			Column x;
			x.name = c.first;
			x.type = c.second;
			x.primary = c.first == primary;
			m.cols.push_back(x);
		}
		m_names[Lower(name)] = name;
	}

	void Add(const wstring & table, const Row & row) { tables[Lower(table)].rows.push_back(row); }

	bool Schema(DbId, const wstring & table, std::vector<Column> & cols) override
	{
		auto it = tables.find(Lower(table));
		cols = it == tables.end() ? std::vector<Column>() : it->second.cols;
		return true;
	}

	bool TableList(DbId, std::vector<wstring> & out) override
	{
		out.clear();
		for (const auto & kv : m_names) out.push_back(kv.second);
		return true;
	}

	bool Select(DbId, const wstring & table, const std::vector<Filter> & where, const std::vector<Filter> & anyLike,
		const wstring &, int limit, Table & out) override
	{
		out = Table();
		auto it = tables.find(Lower(table));
		if (it == tables.end()) { error = L"Tabela ausente na demonstracao: " + table; return false; }

		for (const Column & c : it->second.cols) { out.cols.push_back(c.name); out.binary.push_back(c.isBinary()); }

		for (const Row & r : it->second.rows)
		{
			if (limit > 0 && (int)out.rows.size() >= limit) break;
			if (!Match(r, where)) continue;
			bool any = anyLike.empty();
			for (const Filter & f : anyLike)
				any = any || Lower(Get(r, f.col)).find(Lower(f.value)) != wstring::npos;
			if (!any) continue;

			std::vector<wstring> line;
			std::vector<bool> nul;
			for (const wstring & c : out.cols) { line.push_back(Get(r, c)); nul.push_back(r.count(c) == 0); }
			out.rows.push_back(line);
			out.nulls.push_back(nul);
		}
		return true;
	}

	long long NextSerial() override { return CanWrite() ? ++serial : -1; }
	long long NextGremorySerial() override { return NextSerial(); }

protected:
	long long DoUpdate(DbId, const wstring & table, const std::vector<Filter> & where, const Row & set, const std::set<wstring> & nulls) override
	{
		long long n = 0;
		for (Row & r : tables[Lower(table)].rows)
		{
			if (!Match(r, where)) continue;
			for (const auto & kv : set) r[kv.first] = kv.second;
			for (const wstring & c : nulls) r.erase(c);
			++n;
		}
		return n;
	}

	bool DoInsert(DbId, const wstring & table, const Row & values) override { tables[Lower(table)].rows.push_back(values); return true; }

	long long DoDelete(DbId, const wstring & table, const std::vector<Filter> & where) override
	{
		auto & rows = tables[Lower(table)].rows;
		const size_t before = rows.size();
		rows.erase(std::remove_if(rows.begin(), rows.end(), [&](const Row & r) { return Match(r, where); }), rows.end());
		return (long long)(before - rows.size());
	}

private:
	std::map<wstring, wstring> m_names;

	static bool Match(const Row & r, const std::vector<Filter> & where)
	{
		for (const Filter & f : where)
		{
			auto it = r.find(f.col);
			if (f.op == Filter::ISNULL) { if (it != r.end()) return false; }
			else if (f.op == Filter::LIKE) { if (it == r.end() || Lower(it->second).find(Lower(f.value)) == wstring::npos) return false; }
			else if (it == r.end() || _wcsicmp(it->second.c_str(), f.value.c_str()) != 0) return false;
		}
		return true;
	}
};
}
