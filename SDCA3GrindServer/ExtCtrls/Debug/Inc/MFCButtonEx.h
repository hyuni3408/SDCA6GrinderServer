#if !defined(MFC_BUTTON_EX)
#define MFC_BUTTON_EX

#if _MSC_VER > 1000
#pragma once
#endif 

#include "ExtCtrlsDef.h"
#include <afxcontrolbars.h>

// CMFCButtonEx

class EXT_API CMFCButtonEx : public CMFCButton
{
	DECLARE_DYNAMIC(CMFCButtonEx)

public:
	CMFCButtonEx();
	virtual ~CMFCButtonEx();

protected:
	virtual void OnDrawText(CDC* pDC, const CRect& rect, const CString& strText, UINT uiDTFlags, UINT uiState);
	virtual void DrawBorder(CDC* pDC, CRect& rectClient, UINT uiState);
	virtual void OnDrawBorder(CDC* pDC, CRect& rectClient, UINT uiState);
	DECLARE_MESSAGE_MAP()
};

#endif