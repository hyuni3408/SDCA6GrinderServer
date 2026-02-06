#include "stdafx.h"
#include "MVEdit.h"
//#include "../DSCtrlCommon.h"


CMVEdit::CMVEdit(void)
{
	m_Mode = CMFCEditBrowseCtrl::BrowseMode_None;

	m_rgbBk = ::GetSysColor(COLOR_WINDOW);
	m_rgbText = RGB(0, 0, 0);

	m_brBackGnd.CreateSolidBrush(m_rgbBk);
}


CMVEdit::~CMVEdit(void)
{
	if (m_font.GetSafeHandle())
		m_font.DeleteObject();
	if (m_brBackGnd.GetSafeHandle())
		m_brBackGnd.DeleteObject();
}

void CMVEdit::OnDrawBrowseButton(CDC* pDC, CRect rect, BOOL bIsButtonPressed, BOOL bIsButtonHot)
{
	CMemDC dc(*pDC, rect);
	__super::OnDrawBrowseButton(&dc.GetDC(), rect,bIsButtonPressed, bIsButtonHot);
}

void CMVEdit::OnBrowse()
{
	if(m_Mode == CMFCEditBrowseCtrl::BrowseMode_Default)
//		MessageBox(_T("browse"));
		;
	else
		CMFCEditBrowseCtrl::OnBrowse();
}

void CMVEdit::SetBrowseMode(UINT uBrowseMode/*=DSEDIT_BROWSE_NONE*/)
{
	switch (uBrowseMode)
	{
	case DSEDIT_BROWSE_FILE:
		CMFCEditBrowseCtrl::EnableFileBrowseButton();
		break;
	case DSEDIT_BROWSE_FOLDER:
		CMFCEditBrowseCtrl::EnableFolderBrowseButton();
		break;
	case DSEDIT_BROWSE_DEFAULT:
		CMFCEditBrowseCtrl::EnableBrowseButton();
		break;
	case DSEDIT_BROWSE_NONE:
	default:
		break;
	}	
}

void CMVEdit::SetFont(const LOGFONT& lf, BOOL bRedraw /*= TRUE*/)
{
	m_font.DeleteObject();
	m_font.CreatePointFontIndirect(&lf);
	CMFCEditBrowseCtrl::SetFont(&m_font, bRedraw);
}

BEGIN_MESSAGE_MAP(CMVEdit, CMFCEditBrowseCtrl)
	ON_WM_CTLCOLOR_REFLECT()
END_MESSAGE_MAP()


HBRUSH CMVEdit::CtlColor(CDC* pDC, UINT nCtlColor)
{
	pDC->SetTextColor(m_rgbText);
	pDC->SetBkColor(m_rgbBk);

	if (m_brBackGnd.GetSafeHandle())
		m_brBackGnd.DeleteObject();
	
	//set brush to new color
	m_brBackGnd.CreateSolidBrush(m_rgbBk);

	return m_brBackGnd;
}

void CMVEdit::SetBackColor(COLORREF rgb)
{
	m_rgbBk = rgb;
	if(IsWindowVisible())
		Invalidate(FALSE);
}
void CMVEdit::SetTextColor(COLORREF rgb)
{
	m_rgbText = rgb;
	if(IsWindowVisible())
		Invalidate(FALSE);
}

void CMVEdit::SetColors(COLORREF rgbText, COLORREF rgbBase)
{
	SetBackColor(rgbBase);
	SetTextColor(rgbText);
}
