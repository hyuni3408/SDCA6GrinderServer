#include "stdafx.h"
#include "GraphView.h"

IMPLEMENT_DYNCREATE(GraphView, CRavidGraphView)

GraphView::GraphView()
{
}

GraphView::~GraphView()
{
}

CRavidDoc * GraphView::GetDocument() const
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CRavidDoc)));
	return (CRavidDoc*)m_pDocument;
}


BEGIN_MESSAGE_MAP(GraphView, CRavidGraphView)
	ON_WM_SIZE()
	ON_WM_CREATE()
	ON_WM_DESTROY()
END_MESSAGE_MAP()

#ifdef _DEBUG
void GraphView::AssertValid() const
{
	CRavidGraphView::AssertValid();
}

#ifndef _WIN32_WCE
void GraphView::Dump(CDumpContext& dc) const
{
	CRavidGraphView::Dump(dc);
}

#endif
#endif //_DEBUG

void GraphView::OnInitialUpdate()
{
	__super::OnInitialUpdate();

	ShowToolTip(false);
	ShowStatus(false);
	

}

BOOL GraphView::PreCreateWindow(CREATESTRUCT & cs)
{
	if(!CRavidGraphView::PreCreateWindow(cs))
		return FALSE;

	return TRUE;
}

bool GraphView::InitTitleName()
{
	bool bResult = false;
	do
	{

		CString strGraphName = _T("");

		strGraphName.Format(_T("%s"), GetGraphName((eGraphView)GetObjectID()));

		SetGraphTitle(strGraphName);
		ShowPlotPoint(false);
		SetRange(0.0, 10.0, 0.0, 0.6);
		SetXAxisUnit(_T("EA"));
		SetYAxisUnit(_T("mm"));



		bResult = true;

	}
	while(false);

	return bResult;
}


