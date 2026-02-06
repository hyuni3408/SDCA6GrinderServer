#if !defined(LOG_MSG_CTRL_EX_H)
#define LOG_MSG_CTRL_EX_H

#if _MSC_VER > 1000
#pragma once
#endif 

#include "ExtCtrlsDef.h"
#include <afxmt.h>
#include <deque>
// CLogMsgCtrl

#define DEF_MAX_LOG_LINE_CNT	(1024)
#define MAX_LOG_LINE_LENGTH		(2048)

enum eLogMsgProcType
{
	eAddLog,
	eClearLog,
	eSaveLog
};
typedef struct tagLOGMSG
{
	eLogMsgProcType eType;
	CString strText;
	BOOL bBold;
	COLORREF crFontColor;
	int nFontSize;
}LOGMSG, *LPLOGMSG;

class EXT_API CLogMsgCtrl : public CRichEditCtrl
{
	DECLARE_DYNAMIC(CLogMsgCtrl)

public:
	CLogMsgCtrl();
	virtual ~CLogMsgCtrl();

protected:
	DECLARE_MESSAGE_MAP()

private:
	int m_nMaxLineCnt;

	BOOL m_bDynamicLogSave;
	TCHAR m_lpszDynamicLogSavePath[MAX_PATH];

	//CCriticalSection m_csLog;

	BOOL m_bEnableTimePrint;

	std::deque<LPLOGMSG> m_dqLogMsg;
	CCriticalSection m_csMsg;
	HANDLE m_hMsgProc;
	BOOL m_bExitMsgProc;
	static UINT __stdcall ThreadMessageProc(void* pParam);
	void ThreadStart();
	void ThreadStop();

	void Push_Back(LPLOGMSG pMsg);
	LPLOGMSG Pop_Front();
	BOOL IsExistMsg();
	void RemoveAllMsg();

	void AddLogMsgProc(BOOL Bold, COLORREF FontColor, int FontSize, LPCTSTR lpszText);
	void ClearProc();
	void SaveLogProc(LPCTSTR lpszFilePath, BOOL bReCreate = FALSE);

	BOOL MakeSurePathExists(LPCTSTR lpszPath);

	BOOL m_bEnableLogger;

	LRESULT OnLogMessageProc(WPARAM wParam, LPARAM lParam);
public :
	void AddLogMsg(BOOL Bold, COLORREF FontColor, int FontSize, LPCTSTR format, ...);
	void AddLogMsg(BOOL Bold, COLORREF FontColor, LPCTSTR format, ...);
	void AddLogMsg(BOOL Bold, LPCTSTR format, ...);
	void AddLogMsg(LPCTSTR format, ...);	

	void ClearLog();

	void SetMaxLineCnt(int nMaxLineCnt);
	int GetMaxLineCnt();

	void SaveLog(LPCTSTR lpszFilePath, BOOL bReCreate = FALSE);

	BOOL IsDynamicLogSave(){return m_bDynamicLogSave;}
	void SetUseDynamicLogSave(BOOL bUse){m_bDynamicLogSave = bUse;}
	
	LPCTSTR GetDynamicLogSavePath(){return (LPCTSTR) m_lpszDynamicLogSavePath;}
	void SetDynamicLogSavePath(LPCTSTR lpszPath, int nPathLen);


	void EnableTimePrint(BOOL bEnable){ m_bEnableTimePrint = bEnable; };
	BOOL IsEnableTImePrint(){ return m_bEnableTimePrint; };
	virtual void PreSubclassWindow();

	void SetEnableLogger(BOOL bEnable) { m_bEnableLogger = bEnable; };

	void Free();
};

#endif