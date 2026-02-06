#if !defined(GRID_CELL_BUTTON_H)
#define GRID_CELL_BUTTON_H

#if _MSC_VER > 1000
#pragma once
#endif 

#include "..\ExtCtrlsDef.h"
#include "GridCell.h"


class EXT_API CGridCellButton : public CGridCell
{
    friend class CGridCtrl;
	DECLARE_DYNCREATE(CGridCellButton)

public:
	CGridCellButton();

public:
	//Color Styles///////////////////////////////////////////////////////////
	//-1 is Not Change
	void SetBkColor(COLORREF crIn, COLORREF crOut = (COLORREF)-1, COLORREF crFocus = (COLORREF)-1);
	void SetFgColor(COLORREF crIn, COLORREF crOut = (COLORREF)-1, COLORREF crFocus = (COLORREF)-1);
	void SetBorderColor(COLORREF crIn, COLORREF crOut = (COLORREF)-1, COLORREF crFocus = (COLORREF)-1);
	void ResetColor();
	//////////////////////////////////////////////////////////////////////////

	void SetTextTopMargin(int nMargin) { m_nTextTopMargin = nMargin; }

// Operations
	virtual CSize GetCellExtent(CDC* pDC);
    virtual void OnClick( CPoint PointCellRelative);
    virtual BOOL GetTextRect( LPRECT pRect);

	void EnableButton(BOOL bEnable);
	BOOL IsEnabledButton();

protected:
	CRect GetCheckPlacement();

    virtual BOOL Draw(CDC* pDC, int nRow, int nCol, CRect rect, BOOL bEraseBkgnd = TRUE);

protected:
	int m_nTextTopMargin;
    CRect m_Rect;

	virtual void OnMouseEnter();
	virtual void OnMouseOver();
	virtual void OnMouseLeave();
	virtual void OnClickDown(CPoint PointCellRelative);

	enum	
	{
		BTN_COLOR_BK_IN = 0,			//In : When Pressed Button
		BTN_COLOR_FG_IN,				//Out : When Off the mouse
		BTN_COLOR_BORDER_IN,
		BTN_COLOR_BK_OUT,				//Focus : When On the mouse
		BTN_COLOR_FG_OUT,
		BTN_COLOR_BORDER_OUT,
		BTN_COLOR_BK_FOCUS,
		BTN_COLOR_FG_FOCUS,
		BTN_COLOR_BORDER_FOCUS,
		BTN_MAX_COLORS
	};

	BOOL m_bIsPressed;
	BOOL m_bMouseOnButton;
	BOOL m_bIsDisabled;
	COLORREF m_crColors[BTN_MAX_COLORS];

	DWORD OnDrawBackground(CDC* pDC, CRect* pRect);
	DWORD OnDrawBorder(CDC* pDC, CRect* pRect);

	void DrawTheText(CDC* pDC, LPCTSTR lpszText, RECT* rpItem, CRect* rpCaption, BOOL bIsPressed, BOOL bIsDisabled);
};

#endif
