// Query.cpp: implementation of the CQuery class.
// S22: CQuery of the dump (see Query.h)
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "Query.h"
#include "TLog.h"
#include "Config.h"
#include "DelayHandler.h"
#include "TServerInfoDisplayer.h"

#define SQL_QUERY_COLOR		RGB(0x00, 0xFF, 0xFF)	// 0xFFFF00
#define SQL_ERROR_COLOR		RGB(0x41, 0x69, 0xE1)	// 0xE16941 (RoyalBlue)

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CQuery::CQuery()
{
	this->m_ColCount = -1;
	this->m_hConnection = NULL;
	this->m_hEnviroment = NULL;
	this->m_hStmt = NULL;
	memset(this->m_SQLColName, 0, sizeof(this->m_SQLColName));
	memset(this->m_SQLData, 0, sizeof(this->m_SQLData));
	SQLAllocHandle(SQL_HANDLE_ENV, SQL_NULL_HANDLE, &this->m_hEnviroment);
	SQLSetEnvAttr(this->m_hEnviroment, SQL_ATTR_ODBC_VERSION, (SQLPOINTER)SQL_OV_ODBC3, SQL_NTS);
}

CQuery::~CQuery()
{
	if ( this->m_hStmt != SQL_NULL_HANDLE )
		SQLFreeHandle(SQL_HANDLE_STMT, this->m_hStmt);

	if ( this->m_hConnection != SQL_NULL_HANDLE )
		SQLFreeHandle(SQL_HANDLE_DBC, this->m_hConnection);

	if ( this->m_hEnviroment != SQL_NULL_HANDLE )
		SQLFreeHandle(SQL_HANDLE_ENV, this->m_hEnviroment);
}

// 1400658F0: login and connection timeouts of 10 seconds
BOOL CQuery::Connect(TCHAR * lpszDNS, TCHAR * lpszUser, TCHAR * lpszPassword, TCHAR * lpszServer)
{
	lstrcpy(this->m_szDNS, lpszDNS);
	lstrcpy(this->m_szUser, lpszUser);
	lstrcpy(this->m_szPassword, lpszPassword);
	lstrcpy(this->m_szServer, lpszServer);

	SQLSMALLINT cbOutCon = 0;
	SQLCHAR InCon[256] = {0};
	SQLCHAR OutCon[256] = {0};

	SQLAllocHandle(SQL_HANDLE_DBC, this->m_hEnviroment, &this->m_hConnection);
	SQLSetConnectAttr(this->m_hConnection, SQL_ATTR_LOGIN_TIMEOUT, (SQLPOINTER)10, 0);
	SQLSetConnectAttr(this->m_hConnection, SQL_ATTR_CONNECTION_TIMEOUT, (SQLPOINTER)10, 0);

	wsprintf((char *)InCon, "DRIVER=SQL Server;Server=%s;DATABASE=%s;UID=%s;PWD=%s;", lpszServer,
		lpszDNS, lpszUser, lpszPassword);

	SQLRETURN Result = SQLDriverConnect(this->m_hConnection, NULL, InCon, sizeof(InCon), OutCon, sizeof(OutCon), &cbOutCon, SQL_DRIVER_NOPROMPT);

	if ( Result == SQL_ERROR )
	{
		if ( this->m_hConnection != SQL_NULL_HDBC )
		{
			SQLSMALLINT sRecord = 1, MsgLen = 0;
			SQLTCHAR SqlState[6] = {0}, SQLMsgError[SQL_MAX_MESSAGE_LENGTH] = {0};
			SQLINTEGER NativeError = 0;

			while ( SQL_SUCCEEDED(SQLGetDiagRec(SQL_HANDLE_DBC, this->m_hConnection, sRecord, SqlState, &NativeError, SQLMsgError, sizeof(SQLMsgError), &MsgLen)) )
			{
				g_Log.AddC(LOG_MAIN, SQL_ERROR_COLOR, "SQLSTATE: %s, Diagnosis: %s", SqlState, SQLMsgError);
				g_Log.AddFile(LOG_SQL, "SQLSTATE: %s, Diagnosis: %s", SqlState, SQLMsgError);
				SqlState[0] = 0;
				SQLMsgError[0] = 0;
				MsgLen = 0;
				NativeError = 0;
				sRecord++;
			}
		}

		return FALSE;
	}

	Result = SQLAllocHandle(SQL_HANDLE_STMT, this->m_hConnection, &this->m_hStmt);

	if ( Result != SQL_SUCCESS && Result != SQL_SUCCESS_WITH_INFO )
		return FALSE;

	return TRUE;
}

// 140065B90
BOOL CQuery::ReConnect()
{
	return this->Connect(this->m_szDNS, this->m_szUser, this->m_szPassword, this->m_szServer);
}

// 140065BC0: statement up to 8 KB on the stack (longer ones are formatted in a heap buffer)
BOOL CQuery::ExecQuery(TCHAR * lpszStatement, ...)
{
	char szStack[0x2000];
	std::vector<char> vHeap;
	char * szStatement = szStack;

	va_list pArguments;
	va_start(pArguments, lpszStatement);
	int iLen = _vsnprintf(szStack, sizeof(szStack) - 1, lpszStatement, pArguments);
	va_end(pArguments);

	if ( iLen >= 0 && iLen < (int)sizeof(szStack) )
	{
		szStack[iLen] = 0;
	}
	else
	{
		va_start(pArguments, lpszStatement);
		iLen = _vscprintf(lpszStatement, pArguments);
		va_end(pArguments);

		if ( iLen < 0 )
		{
			g_Log.AddC(LOG_MAIN, RGB(255, 0, 0), "[CQuery] ExecQuery: bad format string");
			return FALSE;
		}

		vHeap.resize(iLen + 1);
		va_start(pArguments, lpszStatement);
		_vsnprintf(&vHeap[0], iLen + 1, lpszStatement, pArguments);
		va_end(pArguments);
		vHeap[iLen] = 0;
		szStatement = &vHeap[0];
	}

	// Several handlers of the dump leave a result set open (no Close after ExecQuery / Fetch). With an open cursor
	// the next SQLExecDirect of this statement fails with 24000 (invalid cursor state) and the connection stays
	// unusable; SQL_CLOSE discards any pending result (no effect when nothing is open).
	SQLFreeStmt(this->m_hStmt, SQL_CLOSE);

	while (true)
	{
		g_Log.AddFile(LOG_SQL, "%s", szStatement);

		if ( g_Config.DisplayAllQueries == true )
		{
			g_Log.AddView(SQL_QUERY_COLOR, "%s", szStatement);
		}

		SQLRETURN Result = SQLExecDirect(this->m_hStmt, (SQLTCHAR *)szStatement, SQL_NTS);

		if ( Result != SQL_SUCCESS && Result != SQL_SUCCESS_WITH_INFO && Result != SQL_NO_DATA )
		{
			SQLTCHAR SqlState[6] = {0};
			SQLTCHAR SQLMsgError[SQL_MAX_MESSAGE_LENGTH] = {0};
			SQLINTEGER NativeError = 0;
			SQLSMALLINT MsgLen = 0;

			SQLRETURN DiagResult = SQLGetDiagRec(SQL_HANDLE_STMT, this->m_hStmt, 1, SqlState, &NativeError, SQLMsgError, sizeof(SQLMsgError), &MsgLen);

			if ( DiagResult != SQL_SUCCESS && DiagResult != SQL_SUCCESS_WITH_INFO )
			{
				g_Log.AddC(LOG_MAIN, SQL_ERROR_COLOR, "[SQL Error] Result: %d, no diagnostic record (SQLGetDiagRec=%d) | Query: %s", Result, DiagResult, szStatement);
			}
			else
			{
				g_Log.AddC(LOG_MAIN, SQL_ERROR_COLOR, "[SQL Error] Result: %d, SQLSTATE: %s, Native: %d, Msg: %s | Query: %s", Result, SqlState, NativeError, SQLMsgError, szStatement);
				g_Log.AddFile(LOG_SQL, "[SQL Error] Result: %d, SQLSTATE: %s, Native: %d, Msg: %s | Query: %s", Result, SqlState, NativeError, SQLMsgError, szStatement);
			}

			g_ServerInfoDisplayer.SetSQLError();

			bool bReconnect = false;
			this->Diagnosis(bReconnect);

			if ( bReconnect == true )
			{
				Sleep(1);
				continue;
			}

			return FALSE;
		}

		SQLLEN RowCount;
		SQLRowCount(this->m_hStmt, &RowCount);
		SQLNumResultCols(this->m_hStmt, &this->m_ColCount);

		if ( this->m_ColCount >= MAX_COLUMNS - 1 )
		{
			g_Log.AddC(LOG_MAIN, RGB(255, 0, 0), "[CQuery] ColCount >= MAX_COLUMNS-1");
			return FALSE;
		}

		// Case just EXEC
		if ( this->m_ColCount == 0 )
		{
			this->Close();
			return TRUE;
		}

		for ( int iColPos = 0; iColPos < this->m_ColCount; iColPos++ )
		{
			SQLBindCol(this->m_hStmt, iColPos + 1, SQL_CHAR, this->m_SQLData[iColPos],
				sizeof(this->m_SQLData[0]) - 1, &this->m_SQLDataLen[iColPos]);
			SQLDescribeCol(this->m_hStmt, iColPos + 1, this->m_SQLColName[iColPos],
				sizeof(this->m_SQLColName[iColPos]), NULL, NULL, NULL, NULL, NULL);
		}

		return TRUE;
	}
}

void CQuery::Close()
{
	SQLCloseCursor(this->m_hStmt);
	SQLFreeStmt(this->m_hStmt, SQL_UNBIND);
}

SQLRETURN CQuery::Fetch()
{
	return SQLFetch(this->m_hStmt);
}

int CQuery::FindIndex(LPTSTR ColName)
{
	for ( short i = 0; i < this->m_ColCount; i++ )
	{
		if ( this->m_SQLColName[i][0] == ColName[0] )
		{
			if ( lstrcmp((TCHAR *)this->m_SQLColName[i], (TCHAR *)ColName) == 0 )
			{
				return i;
			}
		}
	}

	return -1;
}

void CQuery::GetAsString(LPTSTR ColName, LPTSTR pOutBuffer, int size)
{
	int iIndex = this->FindIndex(ColName);

	if ( iIndex != -1 )
	{
		this->GetAsString(iIndex, pOutBuffer, size);
		return;
	}

	pOutBuffer[0] = 0;
}

void CQuery::GetAsString(int iIndex, LPTSTR pOutBuffer, int size)
{
	if ( iIndex == -1 || this->m_SQLDataLen[iIndex] == SQL_NULL_DATA )
	{
		pOutBuffer[0] = 0;
		return;
	}

	strncpy(pOutBuffer, this->m_SQLData[iIndex], size);
}

DWORD CQuery::GetAsInteger(LPTSTR ColName)
{
	int iIndex = this->FindIndex(ColName);

	if ( iIndex != -1 )
	{
		return this->GetAsInteger(iIndex);
	}

	return -1;
}

DWORD CQuery::GetAsInteger(int iIndex)
{
	if ( iIndex == -1 || this->m_SQLDataLen[iIndex] == SQL_NULL_DATA )
	{
		return -1;
	}

	return atoi(this->m_SQLData[iIndex]);
}

INT64 CQuery::GetAsInteger64(LPTSTR ColName)
{
	int iIndex = this->FindIndex(ColName);

	if ( iIndex != -1 )
	{
		return this->GetAsInteger64(iIndex);
	}

	return -1LL;
}

INT64 CQuery::GetAsInteger64(int iIndex)
{
	if ( iIndex == -1 || this->m_SQLDataLen[iIndex] == SQL_NULL_DATA )
	{
		return -1LL;
	}

	return _atoi64(this->m_SQLData[iIndex]);
}

float CQuery::GetAsFloat(LPTSTR ColName)
{
	int iIndex = this->FindIndex(ColName);

	if ( iIndex != -1 )
	{
		return this->GetAsFloat(iIndex);
	}

	return -1;
}

float CQuery::GetAsFloat(int iIndex)
{
	if ( iIndex == -1 || this->m_SQLDataLen[iIndex] == SQL_NULL_DATA )
	{
		return -1;
	}

	return (float)atof(this->m_SQLData[iIndex]);
}

// 1400664D0: on "08S01" (communication link failure) reconnects and asks the caller to repeat
void CQuery::Diagnosis(bool &bReconnect)
{
	bReconnect = false;

	if ( this->m_hStmt == SQL_NULL_HSTMT )
	{
		g_Log.AddC(LOG_MAIN, SQL_ERROR_COLOR, "SQLSTATE: 08003, Diagnosis: Statement handle is NULL (not connected to SQL Server)");
		g_Log.AddFile(LOG_SQL, "SQLSTATE: 08003, Diagnosis: Statement handle is NULL (not connected to SQL Server)");
		return;
	}

	SQLSMALLINT sRecord = 1, MsgLen = 0;
	SQLTCHAR SqlState[6] = {0}, SQLMsgError[SQL_MAX_MESSAGE_LENGTH] = {0};
	SQLINTEGER NativeError = 0;
	bool bCommLinkFailure = false;

	while ( SQL_SUCCEEDED(SQLGetDiagRec(SQL_HANDLE_STMT, this->m_hStmt, sRecord, SqlState, &NativeError, SQLMsgError, sizeof(SQLMsgError), &MsgLen)) )
	{
		g_Log.AddC(LOG_MAIN, SQL_ERROR_COLOR, "SQLSTATE: %s, Diagnosis: %s", SqlState, SQLMsgError);
		g_Log.AddFile(LOG_SQL, "SQLSTATE: %s, Diagnosis: %s", SqlState, SQLMsgError);

		if ( !lstrcmp((TCHAR *)SqlState, "08S01") )	// Communication Link Failure
		{
			bCommLinkFailure = true;
		}

		SqlState[0] = 0;
		SQLMsgError[0] = 0;
		MsgLen = 0;
		NativeError = 0;
		sRecord++;
	}

	if ( bCommLinkFailure )
	{
		if ( this->ReConnect() == TRUE )
		{
			g_DelayHandler.IncreaseQuerySessionId();
			bReconnect = true;
		}
	}
}

int CQuery::GetResult(int iIndex)
{
	return atoi(this->m_SQLData[iIndex]);
}

// 140066660: first column of the result as binary, returns the size read (0 for NULL, -1 on error)
// S22 IGC.DataServer_dump.exe sub_140066660, fetch loops140066754..140066871.
// SQL failures close and return -1 instead of reentering a failed fetch; valid NULL/copy/truncation rules stay unchanged.
int CQuery::GetAsBinary(LPTSTR lpszStatement, LPBYTE OUT lpszReturnBuffer, int size)
{
	SQLCHAR SQLBinary[MAX_BINARY_SIZE];
	SQLLEN SQLLen = 0;
	SQLRETURN SQLResult;
	int iTotal = 0;
	int iResult = -1;

	SQLFreeStmt(this->m_hStmt, SQL_CLOSE);	// pending result of a previous statement (see ExecQuery)

	while (true)
	{
		g_Log.AddFile(LOG_SQL, "%s", lpszStatement);

		if ( g_Config.DisplayAllQueries == true )
		{
			g_Log.AddView(SQL_QUERY_COLOR, "%s", lpszStatement);
		}

		SQLResult = SQLExecDirect(this->m_hStmt, (SQLTCHAR *)lpszStatement, SQL_NTS);

		if ( SQLResult != SQL_SUCCESS && SQLResult != SQL_SUCCESS_WITH_INFO )
		{
			g_Log.AddC(LOG_MAIN, SQL_ERROR_COLOR, "[SQL Error] Error executing: %s, Result: %d", lpszStatement, SQLResult);
			g_ServerInfoDisplayer.SetSQLError();

			bool bReconnect = false;
			this->Diagnosis(bReconnect);

			if ( bReconnect == true )
			{
				Sleep(1);
				continue;
			}

			this->Close();
			return iResult;
		}

		break;
	}

	while (true)
	{
		SQLResult = SQLFetch(this->m_hStmt);

		if (SQLResult == SQL_NO_DATA)
		{
			break;
		}

		if (SQLResult != SQL_SUCCESS && SQLResult != SQL_SUCCESS_WITH_INFO)
		{
			g_Log.AddC(LOG_MAIN, SQL_ERROR_COLOR, "[SQL Error] Error fetching binary result: %s, Result: %d", lpszStatement, SQLResult);
			this->Close();
			return -1;
		}

		while ( true )
		{
			SQLResult = SQLGetData(this->m_hStmt, 1, SQL_C_BINARY, SQLBinary, sizeof(SQLBinary), &SQLLen);

			if (SQLResult == SQL_NO_DATA)
			{
				break;
			}

			if (SQLResult != SQL_SUCCESS && SQLResult != SQL_SUCCESS_WITH_INFO)
			{
				g_Log.AddC(LOG_MAIN, SQL_ERROR_COLOR, "[SQL Error] Error reading binary result: %s, Result: %d", lpszStatement, SQLResult);
				this->Close();
				return -1;
			}

			if ( SQLLen == SQL_NULL_DATA )
			{
				this->Close();
				return 0;
			}

			int iRead = (SQLResult == SQL_SUCCESS) ? (int)SQLLen : MAX_BINARY_SIZE;

			if ( lpszReturnBuffer != NULL )
			{
				if ( iTotal + iRead <= size )
				{
					memcpy(&lpszReturnBuffer[iTotal], SQLBinary, iRead);
				}
				else if ( iTotal < size )
				{
					memcpy(&lpszReturnBuffer[iTotal], SQLBinary, size - iTotal);
				}
			}

			iTotal += iRead;
			iResult = iRead;
		}
	}

	this->Close();
	return iResult;
}

// 1400668B0: "... = ?" with the buffer as the only parameter (SQL_LONGVARBINARY, data at execution)
void CQuery::SetAsBinary(LPTSTR lpszStatement, LPBYTE lpBinaryBuffer, SQLUINTEGER BinaryBufferSize)
{
	g_Log.AddFile(LOG_SQL, "%s", lpszStatement);

	if ( g_Config.DisplayAllQueries == true )
	{
		g_Log.AddView(SQL_QUERY_COLOR, "%s", lpszStatement);
	}

	SQLFreeStmt(this->m_hStmt, SQL_CLOSE);	// pending result of a previous statement (see ExecQuery)

	SQLLEN cbValueSize = SQL_LEN_DATA_AT_EXEC((SQLLEN)BinaryBufferSize);	// signed 64-bit: negating the 32-bit SQLUINTEGER gave a positive length and the driver read the token 1 as data
	SQLPOINTER pToken;
	BYTE cBUFFER[MAX_BINARY_SIZE];
	SQLRETURN Result;

	SQLBindParameter(this->m_hStmt, 1, SQL_PARAM_INPUT, SQL_C_BINARY, SQL_LONGVARBINARY, BinaryBufferSize, 0, (SQLPOINTER)1, 0, &cbValueSize);
	SQLExecDirect(this->m_hStmt, (SQLTCHAR *)lpszStatement, SQL_NTS);

	Result = SQLParamData(this->m_hStmt, &pToken);

	while ( Result == SQL_NEED_DATA )
	{
		memcpy(cBUFFER, lpBinaryBuffer, min(BinaryBufferSize, (SQLUINTEGER)sizeof(cBUFFER)));
		SQLPutData(this->m_hStmt, cBUFFER, BinaryBufferSize);
		Result = SQLParamData(this->m_hStmt, &pToken);
	}

	SQLParamData(this->m_hStmt, &pToken);
	this->Close();
}

// 140066A10
void CQuery::Disconnect()
{
	if ( this->m_hStmt )
		SQLFreeHandle(SQL_HANDLE_STMT, this->m_hStmt);

	if ( this->m_hConnection )
		SQLDisconnect(this->m_hConnection);

	if ( this->m_hConnection )
		SQLFreeHandle(SQL_HANDLE_DBC, this->m_hConnection);

	this->m_hStmt = NULL;
	this->m_hConnection = NULL;
}

SQLRETURN CQuery::BindParameterBinaryOutput(int nCol, BYTE *nValue, int iSize, SQLLEN *lLength)
{
	return SQLBindParameter(this->m_hStmt, nCol, SQL_PARAM_OUTPUT, SQL_C_BINARY, SQL_VARBINARY, iSize, 0, nValue, iSize, lLength);
}

// 140066A60: kind of number in a text value: 1 int, 2 int64 (out of the int range), 3 float, 0 none
int CQuery::GetValueType(const char * szValue)
{
	if ( szValue == NULL || szValue[0] == 0 )
	{
		return QUERY_VALUE_NONE;
	}

	size_t iLen = strlen(szValue);
	bool bDigits = false;
	size_t i;

	for ( i = 0; i < iLen; i++ )
	{
		if ( i == 0 && szValue[0] == '-' )
		{
			continue;
		}

		if ( isdigit((unsigned char)szValue[i]) == 0 )
		{
			break;
		}

		bDigits = true;
	}

	if ( i == iLen && bDigits == true )
	{
		INT64 iValue = _atoi64(szValue);
		return ((UINT64)(iValue + 0x80000000LL) > 0xFFFFFFFFULL) ? QUERY_VALUE_INT64 : QUERY_VALUE_INT;
	}

	bool bDot = false;
	bDigits = false;

	for ( i = 0; i < iLen; i++ )
	{
		if ( i == 0 && szValue[0] == '-' )
		{
			continue;
		}

		if ( szValue[i] == '.' && bDot == false )
		{
			bDot = true;
			continue;
		}

		if ( isdigit((unsigned char)szValue[i]) == 0 )
		{
			return QUERY_VALUE_NONE;
		}

		bDigits = true;
	}

	return (bDot == true && bDigits == true) ? QUERY_VALUE_FLOAT : QUERY_VALUE_NONE;
}

// Not in the dump (fix of the unescaped text values, see SQL_ESCAPE in Query.h): copy of szText with every cQuote
// doubled, read up to iMaxLen bytes (0: up to the terminator). NULL gives an empty text.
std::string CQuery::EscapeString(const char * szText, size_t iMaxLen, char cQuote)
{
	std::string strText;

	if ( szText == NULL )
	{
		return strText;
	}

	size_t iLen = (iMaxLen != 0) ? strnlen(szText, iMaxLen) : strlen(szText);

	strText.reserve(iLen + 8);

	for ( size_t i = 0; i < iLen; i++ )
	{
		strText += szText[i];

		if ( szText[i] == cQuote )
		{
			strText += cQuote;
		}
	}

	return strText;
}
