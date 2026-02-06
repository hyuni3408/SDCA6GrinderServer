#if !defined(STYLE_PROGRESS_EX_H)
#define STYLE_PROGRESS_EX_H

#if _MSC_VER > 1000
#pragma once
#endif 

#include "ExtCtrlsDef.h"
#include "StyleCtrlBase.h"
#include <list>

using namespace StyleCtrls;
using namespace std;
class EXT_API CStyleProgressEx : public CProgressCtrl, public ContainControl
{

public:
	CStyleProgressEx(void);
	~CStyleProgressEx(void);

	enum StdStackStyle
	{
		eStdStyle_Default = 0,
		eStdStyle_Progress1 = eStdStyle_Default,
		eStdStyle_Progress2,
		eStdStyle_Indicator1,
		eStdStyle_Indicator2,
	};

	enum TextAlign
	{
		eTextAlign_Left = 0,
		eTextAlign_Center,
		eTextAlign_Right
	};

	// For Standard Style
	void SetStdStyle(StdStackStyle eStyle);

	// for custom bar
	void AddStack(Stack stack);
	void AddStepStack(Stack stack);
	void SetStepLayer(int layerIdx);
	void SetText(LPCTSTR szText, int nSize = 10, COLORREF crColor = Black, BOOL bBold = FALSE, BOOL bItalic = FALSE, TextAlign Align = eTextAlign_Center, LPCTSTR szFont = _T("Tahoma"));
	void ClearStack();

	// for default bar
	void SetBackColor(COLORREF color, int Alpha = 255);
	void SetForeColor(COLORREF color, int Alpha = 255);

	COLORREF	m_ForeColor;
	COLORREF	m_BackColor;
	int			m_ForeAlpha;
	int			m_BackAlpha;

	int		StepIt();
	int		SetPos(int pos);
	int		SetStep(int step);
	void	SetRange(int lower, int upper);

	void	CreateDefaultStack();

	Style		m_Style;

	void AddContainControl(LPContainControl pCtrl);
	void SetContainer(LPContainControl pContainer);
	void UpdatedContainer();
protected:
	DECLARE_MESSAGE_MAP()
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnPaint();
	afx_msg void OnNcPaint();

	void	UpdateStack();

private:

	int			m_Pos;
	int			m_Step;
	int			m_Upper;
	int			m_Lower;

	CRect		m_ProgRect;
	BOOL		m_bCreated;

	int			m_StepStackIdx;
	int			m_StepLayerIdx;
	int			m_StepLayerWidth;

	int			m_nTextStackIdx;

	std::list<LPContainControl> m_lstContainedCtrls;
	LPContainControl m_pContainer;

public:
	virtual void PreSubclassWindow();
};

#endif