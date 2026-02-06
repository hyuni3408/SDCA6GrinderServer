#if !defined(GRADIENT_STATIC_EX)
#define GRADIENT_STATIC_EX

#if _MSC_VER > 1000
#pragma once
#endif 

#include "ExtCtrlsDef.h"
#include <vector>
#include <list>

// CGradientStatic
typedef UINT (CALLBACK* LPFNDLLFUNC1)(HDC,CONST PTRIVERTEX,DWORD,CONST PVOID,DWORD,DWORD);

class EXT_API CGradientStaticEx : public CStatic
{
	DECLARE_DYNAMIC(CGradientStaticEx)

public:
	enum AlignType
	{
		ALIGN_MIN = 0,
		ALIGN_LEFT = ALIGN_MIN,
		ALIGN_CENTER,
		ALIGN_RIGHT,
		ALIGN_MAX
	};

	void SetText(LPCTSTR fmt, ...);
	LPCTSTR GetText() { return (LPCTSTR)m_sTEXT.GetString(); };

	void SetWindowText(LPCTSTR a_lpstr){ SetText(a_lpstr); };
	LPCTSTR GetWindowText(){ return GetText(); };
	
	//Color Set////////////////////////////////////////////////////////////////////////
	void SetColor(COLORREF crLT, COLORREF crRT, COLORREF crText, BOOL bVertical = FALSE);	//Set All Color

	void SetColor(COLORREF cr) { m_crLeft = cr; };			//Left Or Top Color
	COLORREF GetColor() { return m_crLeft; };

	void SetGradientColor(COLORREF cr) { m_crRight = cr; };	//Right or Bottom Color
	COLORREF GetGradientColor() { return m_crRight; };

	void SetTextColor(COLORREF cr) { m_crText = cr; };
	COLORREF GetTextColor() { return m_crText; };
	////////////////////////////////////////////////////////////////////////////////////


	//Font Set///////////////////////////////////////////////////////////////////////////
	void SetFont(LPCTSTR szFontName, int nHeight, int nWeight = FW_NORMAL
		, AlignType atAlign = ALIGN_CENTER, BOOL bItalic = FALSE, BOOL bUnderline = FALSE);

	void SetFont(CFont* pFont);

	CFont* GetFont(){ return &m_font; };
	//////////////////////////////////////////////////////////////////////////////////////
	
	void SetReverseGradient();
	
	void SetLeftSpacing(int iNoOfPixels) { m_iLeftSpacing = iNoOfPixels; };
	int GetLeftSpacing(){ return m_iLeftSpacing; };

	void SetTextAlign(AlignType atAlign) { m_iAlign = (int)atAlign; };
	AlignType GetTextAlign(){ return (AlignType)m_iAlign; };

	void SetVerticalGradient(BOOL a_bVertical = TRUE) { m_bVertical = a_bVertical; };
	BOOL GetVerticalGradient(){ return m_bVertical; };

	void SetCenterGradient(BOOL a_bCenterGradient = TRUE) { m_bCenterGradient = a_bCenterGradient; };
	BOOL GetCenterGradient(){ return m_bVertical; };

	void SetTransparentBk(BOOL bEnable = TRUE) { m_bTransparentBK = bEnable; }
	BOOL GetTransparentBK() { return m_bTransparentBK; }

	void SetExcludeClipCtrl(CWnd* pWnd);
	void SetExcludeClipCtrl(size_t _count, ...);

	void CopyStyle(CGradientStaticEx* pSrc);
	
private:
	CString m_sTEXT;
	int m_iLeftSpacing;
	COLORREF m_crLeft;
	COLORREF m_crRight;
	COLORREF m_crText;
	int m_iAlign;
	HINSTANCE hinst_msimg32;
	BOOL m_bCanDoGradientFill;
	BOOL m_bVertical;
	BOOL m_bCenterGradient;
	LPFNDLLFUNC1 dllfunc_GradientFill;
	std::vector<CWnd*> m_vtExcludeWnd;
	CFont m_font;

	BOOL m_bTransparentBK;
	CBitmap* m_pbmBK;
	CBitmap m_memBm;

	CCriticalSection m_csDrawing;

	DECLARE_MESSAGE_MAP()

public:
	CGradientStaticEx();
	virtual ~CGradientStaticEx();

	afx_msg void OnPaint();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	virtual void PreSubclassWindow();
	virtual BOOL Create(LPCTSTR lpszText, DWORD dwStyle, const RECT& rect, CWnd* pParentWnd, UINT nID = 0xffff);
};

#endif

