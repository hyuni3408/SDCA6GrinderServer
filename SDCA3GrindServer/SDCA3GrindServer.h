#pragma once

#ifndef __AFXWIN_H__
	#error "PCH에 대해 이 파일을 포함하기 전에 'stdafx.h'를 포함합니다."
#endif

#include "resource.h"
#include "SDCA3GrindServer_Extern.h"

class CSDCA3GrindServer : public CWinAppEx
{
private:
	ULONG_PTR m_gdiplusToken;

public:
	CSDCA3GrindServer();

public:
	virtual BOOL InitInstance();
	virtual int ExitInstance();

	CEventHandlerMain* GetEvtMain();

private:
	CString m_strVer = _T(__DATE__);

public:
	CString GetVerStr()const { return m_strVer; }

	word GetPcTemp();


	DECLARE_MESSAGE_MAP()
	virtual BOOL PreTranslateMessage(MSG* pMsg);

public:
	CMVTime m_NewImgPathTime;

};

extern CSDCA3GrindServer theApp;
