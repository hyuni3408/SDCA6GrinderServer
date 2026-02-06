#pragma once
#include "stdafx.h"
#include "resource.h"

#include "CGraphDev.h"

class CFormViewGraph :
	public CRavidFormViewBase
{
	DECLARE_DYNCREATE(CFormViewGraph)

public:
	CFormViewGraph();
	virtual ~CFormViewGraph();

	enum eGraph
	{
		eGraph_Short_L = 0,
		eGraph_Short_R,

		eGraph_Long_L,
		eGraph_Long_R,

		eGraph_Long_S,
		eGraph_Long_T,
		eGraph_Long_B,

		eGraphCount,

	};
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_FORM_VIEW_GRAPH };
#endif
#ifdef _DEBUG
	virtual void AssertValid() const;
#ifndef _WIN32_WCE
	virtual void Dump(CDumpContext& dc) const;
#endif
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);

	DECLARE_MESSAGE_MAP()
private:

	CGraphDev m_Graph[eGraphCount];

	//Msg
public:
	afx_msg void OnPaint();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	virtual void OnInitialUpdate();
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg void OnDestroy();
	virtual void PreSubclassWindow();
	CRect m_rr;
	CBitmap m_memBm;


	void	SetDataTest(double db1,double db2,double db3);



	void	ClearGraphDataTest(int nIndex);

};

