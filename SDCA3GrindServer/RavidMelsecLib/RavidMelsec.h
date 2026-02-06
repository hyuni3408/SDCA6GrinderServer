#pragma once

#include <afxmt.h>

class AFX_EXT_CLASS CRavidMelsec
{
private:
	CRavidMelsec();
public:
	virtual ~CRavidMelsec();

	static CRavidMelsec* GetInstance();

	static bool Initialize();
	static bool Terminate();

	static bool IsInitialized();


	static bool Open(int nLogicalStationNumber);
	static bool Close();

	static bool SendData(LPCTSTR lpszAddr, long nCount, short* lpsData, bool bRandomFlag = false);
	static bool SendData(LPCTSTR lpszAddr, long nCount, long* lplData, bool bRandomFlag = false);

	static bool RecvData(LPCTSTR lpszAddr, long nCount, short* lpsData, bool bRandomFlag = false);
	static bool RecvData(LPCTSTR lpszAddr, long nCount, long* lplData, bool bRandomFlag = false);

	static bool SendBufferData(long lStartIO, long lAddress, long lSize, short *lpsData);
	static bool RecvBufferData(long lStartIO, long lAddress, long lSize, short *lpsData);

	static UINT ProxyThread(LPVOID pParam);

private:

	static int GetRealAddrIndex(CStringA strAddr);
	
	bool m_bIsInitialized = false;
	bool m_bProxyIsRunning = false;
	HANDLE m_hProxyHandle = 0;
	CWinThread* m_pThread = nullptr;
	bool m_bIsOpen = false;

	CCriticalSection m_cs;

	bool WriteLog();
	CString m_strLog = _T("");
};

