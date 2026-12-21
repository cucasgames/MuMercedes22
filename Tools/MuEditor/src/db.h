// ODBC com parametros ligados (nada de montar SQL com texto do usuario).
// Mesmo driver do DataServer: "SQL Server".
#pragma once
#include "common.h"
#include <sql.h>
#include <sqlext.h>
#pragma comment(lib, "odbc32.lib")

namespace mu
{
struct Param
{
	wstring text;
	Bytes bin;
	bool isBin = false;
	bool isNull = false;

	Param(const wstring & s) : text(s) {}
	Param(const wchar_t * s) : text(s) {}
	Param(long long v) : text(ToStr(v)) {}
	Param(int v) : text(ToStr(v)) {}
	Param(const Bytes & b) : bin(b), isBin(true) {}
	static Param Null() { Param p(L""); p.isNull = true; return p; }
};

struct Table
{
	std::vector<wstring> cols;
	std::vector<bool> binary;
	std::vector<std::vector<wstring>> rows;			// colunas binarias vem como hexadecimal
	std::vector<std::vector<bool>> nulls;

	size_t size() const { return rows.size(); }

	Row row(size_t r) const
	{
		Row m;
		if (r >= rows.size()) return m;
		for (size_t c = 0; c < cols.size(); ++c)
			if (!nulls[r][c]) m[cols[c]] = rows[r][c];
		return m;
	}
};

class Db
{
public:
	~Db() { Close(); }

	bool Open(const wstring & server, const wstring & database, const wstring & user, const wstring & pass)
	{
		Close();
		SQLAllocHandle(SQL_HANDLE_ENV, SQL_NULL_HANDLE, &m_env);
		SQLSetEnvAttr(m_env, SQL_ATTR_ODBC_VERSION, (SQLPOINTER)SQL_OV_ODBC3, 0);
		SQLAllocHandle(SQL_HANDLE_DBC, m_env, &m_dbc);
		SQLSetConnectAttr(m_dbc, SQL_ATTR_LOGIN_TIMEOUT, (SQLPOINTER)8, 0);

		auto quote = [](const wstring & v)
		{
			wstring out = L"{";
			for (wchar_t c : v) { out += c; if (c == L'}') out += L'}'; }
			return out + L"}";
		};

		wstring cs = L"DRIVER={SQL Server};Server=" + quote(server) + L";DATABASE=" + quote(database) + L";";
		cs += user.empty() ? wstring(L"Trusted_Connection=Yes;") : (L"UID=" + quote(user) + L";PWD=" + quote(pass) + L";");

		SQLWCHAR out[1024];
		SQLSMALLINT len = 0;
		SQLRETURN r = SQLDriverConnectW(m_dbc, nullptr, (SQLWCHAR *)cs.c_str(), SQL_NTS, out, 1024, &len, SQL_DRIVER_NOPROMPT);

		if (!SQL_SUCCEEDED(r))
		{
			m_error = Diag(SQL_HANDLE_DBC, m_dbc);
			Close();
			return false;
		}

		m_connected = true;
		return true;
	}

	void Close()
	{
		if (m_dbc) { if (m_connected) SQLDisconnect(m_dbc); SQLFreeHandle(SQL_HANDLE_DBC, m_dbc); }
		if (m_env) SQLFreeHandle(SQL_HANDLE_ENV, m_env);
		m_dbc = nullptr;
		m_env = nullptr;
		m_connected = false;
	}

	bool connected() const { return m_connected; }
	const wstring & error() const { return m_error; }

	bool Query(const wstring & sql, const std::vector<Param> & params, Table * result, long long * affected = nullptr, size_t maxRows = 20000)
	{
		if (!m_connected) { m_error = L"Sem conexao com o banco."; return false; }

		SQLHSTMT st = nullptr;
		SQLAllocHandle(SQL_HANDLE_STMT, m_dbc, &st);
		SQLSetStmtAttr(st, SQL_ATTR_QUERY_TIMEOUT, (SQLPOINTER)60, 0);

		std::vector<SQLLEN> ind(params.size());

		for (size_t i = 0; i < params.size(); ++i)
		{
			const Param & p = params[i];
			if (p.isBin)
			{
				ind[i] = p.isNull ? SQL_NULL_DATA : (SQLLEN)p.bin.size();
				SQLBindParameter(st, (SQLUSMALLINT)(i + 1), SQL_PARAM_INPUT, SQL_C_BINARY, SQL_VARBINARY,
					std::max<size_t>(p.bin.size(), 1), 0, (SQLPOINTER)p.bin.data(), (SQLLEN)p.bin.size(), &ind[i]);
			}
			else
			{
				ind[i] = p.isNull ? SQL_NULL_DATA : SQL_NTS;
				SQLBindParameter(st, (SQLUSMALLINT)(i + 1), SQL_PARAM_INPUT, SQL_C_WCHAR, SQL_WVARCHAR,
					std::max<size_t>(p.text.size(), 1), 0, (SQLPOINTER)p.text.c_str(), 0, &ind[i]);
			}
		}

		SQLRETURN r = SQLExecDirectW(st, (SQLWCHAR *)sql.c_str(), SQL_NTS);

		if (!SQL_SUCCEEDED(r) && r != SQL_NO_DATA)
		{
			m_error = Diag(SQL_HANDLE_STMT, st);
			SQLFreeHandle(SQL_HANDLE_STMT, st);
			return false;
		}

		if (affected)
		{
			SQLLEN n = 0;
			SQLRowCount(st, &n);
			*affected = n;
		}

		if (result && r != SQL_NO_DATA)
		{
			SQLSMALLINT cols = 0;
			SQLNumResultCols(st, &cols);

			while (cols == 0 && SQL_SUCCEEDED(SQLMoreResults(st)))	// procedures
				SQLNumResultCols(st, &cols);

			Read(st, cols, *result, maxRows);
		}

		SQLFreeHandle(SQL_HANDLE_STMT, st);
		return true;
	}

	bool Begin() { return SQL_SUCCEEDED(SQLSetConnectAttr(m_dbc, SQL_ATTR_AUTOCOMMIT, (SQLPOINTER)SQL_AUTOCOMMIT_OFF, 0)); }

	bool End(bool commit)
	{
		SQLRETURN r = SQLEndTran(SQL_HANDLE_DBC, m_dbc, commit ? SQL_COMMIT : SQL_ROLLBACK);
		SQLSetConnectAttr(m_dbc, SQL_ATTR_AUTOCOMMIT, (SQLPOINTER)SQL_AUTOCOMMIT_ON, 0);
		return SQL_SUCCEEDED(r);
	}

private:
	static wstring Diag(SQLSMALLINT type, SQLHANDLE h)
	{
		SQLWCHAR state[6], msg[1024];
		SQLINTEGER native;
		SQLSMALLINT len;
		wstring all;
		for (SQLSMALLINT i = 1; i <= 3 && SQL_SUCCEEDED(SQLGetDiagRecW(type, h, i, state, &native, msg, 1024, &len)); ++i)
		{
			if (!all.empty()) all += L"\n";
			all += wstring((const wchar_t *)state) + L": " + (const wchar_t *)msg;
		}
		return all.empty() ? L"Erro ODBC desconhecido." : all;
	}

	static void Read(SQLHSTMT st, SQLSMALLINT cols, Table & t, size_t maxRows)
	{
		for (SQLSMALLINT c = 1; c <= cols; ++c)
		{
			SQLWCHAR name[256];
			SQLSMALLINT nameLen, type, digits, nullable;
			SQLULEN size;
			SQLDescribeColW(st, c, name, 256, &nameLen, &type, &size, &digits, &nullable);
			t.cols.push_back((const wchar_t *)name);
			t.binary.push_back(type == SQL_BINARY || type == SQL_VARBINARY || type == SQL_LONGVARBINARY);
		}

		while (t.rows.size() < maxRows && SQL_SUCCEEDED(SQLFetch(st)))
		{
			std::vector<wstring> row(cols);
			std::vector<bool> nul(cols, false);

			for (SQLSMALLINT c = 1; c <= cols; ++c)
			{
				const bool bin = t.binary[c - 1];
				Bytes all;
				wstring text;
				uint8_t buf[4096];
				SQLLEN ind = 0;

				for (;;)
				{
					SQLRETURN r = SQLGetData(st, c, bin ? SQL_C_BINARY : SQL_C_WCHAR, buf, sizeof(buf), &ind);
					if (r == SQL_NO_DATA || !SQL_SUCCEEDED(r)) break;
					if (ind == SQL_NULL_DATA) { nul[c - 1] = true; break; }

					if (bin)
					{
						size_t got = (ind == SQL_NO_TOTAL || ind > (SQLLEN)sizeof(buf)) ? sizeof(buf) : (size_t)ind;
						all.insert(all.end(), buf, buf + got);
					}
					else
					{
						text += (const wchar_t *)buf;
					}

					if (r == SQL_SUCCESS) break;
				}

				row[c - 1] = bin ? Hex(all.data(), all.size(), all.size()) : text;
			}

			t.rows.push_back(std::move(row));
			t.nulls.push_back(std::move(nul));
		}
	}

	SQLHENV m_env = nullptr;
	SQLHDBC m_dbc = nullptr;
	bool m_connected = false;
	wstring m_error;
};
}
