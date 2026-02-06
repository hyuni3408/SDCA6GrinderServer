#include "stdafx.h"
#include "CFormViewGraph.h"
#include <ctime>
#define random() (rand() % 10)*2 

IMPLEMENT_DYNCREATE(CFormViewGraph, CRavidFormViewBase)

CFormViewGraph::CFormViewGraph()
	: CRavidFormViewBase(IDD_FORM_VIEW_GRAPH)
{
	m_rr.SetRect(0,0,0,0);
}

CFormViewGraph::~CFormViewGraph()
{
}




BEGIN_MESSAGE_MAP(CFormViewGraph, CRavidFormViewBase)
	//ON_WM_PAINT()
	ON_WM_SIZE()
	ON_WM_TIMER()
	ON_WM_DESTROY()
	
END_MESSAGE_MAP()

#ifdef _DEBUG
void CFormViewGraph::AssertValid() const
{
	CRavidFormViewBase::AssertValid();
}

#ifndef _WIN32_WCE
void CFormViewGraph::Dump(CDumpContext& dc) const
{
	CRavidFormViewBase::Dump(dc);
}
#endif
#endif //_DEBUG


void CFormViewGraph::DoDataExchange(CDataExchange * pDX)
{
	CRavidFormViewBase::DoDataExchange(pDX);

	DDX_Control(pDX, IDC_ST_LEFT_SHORT_GRAPH, m_Graph[eGraph_Short_L]);
	DDX_Control(pDX, IDC_ST_RIGHT_SHORT_GRAPH, m_Graph[eGraph_Short_R]);
	DDX_Control(pDX, IDC_ST_LEFT_LONG_GRAPH, m_Graph[eGraph_Long_L]);
	DDX_Control(pDX, IDC_ST_RIGHT_LONG_GRAPH, m_Graph[eGraph_Long_R]);
	DDX_Control(pDX, IDC_ST_SIDE_LONG_GRAPH, m_Graph[eGraph_Long_S]);
	DDX_Control(pDX, IDC_ST_TOP_LONG_GRAPH, m_Graph[eGraph_Long_T]);
	DDX_Control(pDX, IDC_ST_BTM_LONG_GRAPH, m_Graph[eGraph_Long_B]);

	
}



void CFormViewGraph::OnPaint()
{
	CPaintDC dc(this); // device context for painting
					   // TODO: 여기에 메시지 처리기 코드를 추가합니다.
					   // 그리기 메시지에 대해서는 CStatic::OnPaint()을(를) 호출하지 마십시오.

	CRect rcClient;
	GetClientRect(rcClient);


	CDC memDC;
	memDC.CreateCompatibleDC(&dc);

	BITMAP bmInfo;
	m_memBm.GetBitmap(&bmInfo);


	CBitmap* pOldBm = memDC.SelectObject(&m_memBm);


	if(bmInfo.bmWidth != rcClient.Width()
	   || bmInfo.bmHeight != rcClient.Height())
	{
		memDC.SelectObject(pOldBm);
		m_memBm.DeleteObject();
		m_memBm.CreateCompatibleBitmap(&dc, rcClient.Width(), rcClient.Height());
		pOldBm = memDC.SelectObject(&m_memBm);
	}

	memDC.FillSolidRect(rcClient, RGB(200,200,200));

	CClientDC clientDC(this);
	//clientDC.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);



	int nRowCount = 0;
	int nColCount = 7; //Dlg Item Count


	int nDistance = 0;
	nDistance = rcClient.Height() / nColCount;

	CRect rcTemp;
	rcTemp.SetRect(rcClient.TopLeft(), rcClient.BottomRight());

	int nIndex = 0;

// 	GetDlgItem(IDC_ST_LEFT_SHORT_GRAPH)->MoveWindow(rcTemp.left, rcTemp.top, rcTemp.right, nDistance);
// 	GetDlgItem(IDC_ST_RIGHT_SHORT_GRAPH)->MoveWindow(rcTemp.left, nDistance * ++nIndex, rcTemp.Width(), nDistance);
// 	GetDlgItem(IDC_ST_LEFT_LONG_GRAPH)->MoveWindow(rcClient.left, nDistance * ++nIndex, rcTemp.Width(), nDistance);
// 	GetDlgItem(IDC_ST_RIGHT_LONG_GRAPH)->MoveWindow(rcClient.left, nDistance * ++nIndex, rcClient.right, rcClient.top + nDistance);
// 	GetDlgItem(IDC_ST_SIDE_LONG_GRAPH)->MoveWindow(rcClient.left, nDistance * ++nIndex, rcClient.right, rcClient.top + nDistance);
// 	GetDlgItem(IDC_ST_TOP_LONG_GRAPH)->MoveWindow(rcClient.left, nDistance * ++nIndex, rcClient.right, rcClient.top + nDistance);
// 	GetDlgItem(IDC_ST_BTM_LONG_GRAPH)->MoveWindow(rcClient.left, nDistance * ++nIndex, rcClient.right, rcClient.top + nDistance);


	memDC.SelectObject(pOldBm);
}

void CFormViewGraph::OnSize(UINT nType, int cx, int cy)
{
	CFormView::OnSize(nType, cx, cy);

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
}


void CFormViewGraph::OnInitialUpdate()
{

	CRavidFormViewBase::OnInitialUpdate();
	
	CRect rcBase;
	this->GetClientRect(rcBase);

	m_rr.SetRect(rcBase.TopLeft(),rcBase.BottomRight());

	//ScreenToClient(rcBase);

	

	this->SetControlColor(ERavidControlColorType_Background, WHITE);

	

	m_Graph[eGraph_Short_L].SetGraph(0, 1, RGB(240,240,240), 10, 10, 3,0.3);
	m_Graph[eGraph_Short_L].SetTitle(_T("Short Left"));
	m_Graph[eGraph_Short_L].SetXAxisUnit(_T("Ea"));
	m_Graph[eGraph_Short_L].SetYAxisUnit(_T("mm"));
	m_Graph[eGraph_Short_L].InitialrizeGraph();


	m_Graph[eGraph_Short_R].SetGraph(1, 1, RGB(240,240,240), 10, 10, 3,0.3);
	m_Graph[eGraph_Short_R].SetTitle(_T("Short Right"));
	m_Graph[eGraph_Short_R].SetXAxisUnit(_T("Ea"));
	m_Graph[eGraph_Short_R].SetYAxisUnit(_T("mm"));
	m_Graph[eGraph_Short_R].InitialrizeGraph();


	m_Graph[eGraph_Long_L].SetGraph(2, 1, RGB(240,240,240), 10, 10, 3,0.3);
	m_Graph[eGraph_Long_L].SetTitle(_T("Long Left"));
	m_Graph[eGraph_Long_L].SetXAxisUnit(_T("Ea"));
	m_Graph[eGraph_Long_L].SetYAxisUnit(_T("mm"));
	m_Graph[eGraph_Long_L].InitialrizeGraph();


	m_Graph[eGraph_Long_R].SetGraph(3, 1, RGB(240,240,240), 10, 10, 3,0.3);
	m_Graph[eGraph_Long_R].SetTitle(_T("Long Right"));
	m_Graph[eGraph_Long_R].SetXAxisUnit(_T("Ea"));
	m_Graph[eGraph_Long_R].SetYAxisUnit(_T("mm"));
	m_Graph[eGraph_Long_R].InitialrizeGraph();


	m_Graph[eGraph_Long_S].SetGraph(4, 1, RGB(240,240,240), 10, 10, 4,0.4);
	m_Graph[eGraph_Long_S].SetTitle(_T("Long Side"));
	m_Graph[eGraph_Long_S].SetXAxisUnit(_T("Ea"));
	m_Graph[eGraph_Long_S].SetYAxisUnit(_T("mm"));
	m_Graph[eGraph_Long_S].InitialrizeGraph();


	m_Graph[eGraph_Long_T].SetGraph(5, 1, RGB(240,240,240), 10, 10, 3,0.3);
	m_Graph[eGraph_Long_T].SetTitle(_T("Long Top"));
	m_Graph[eGraph_Long_T].SetXAxisUnit(_T("Ea"));
	m_Graph[eGraph_Long_T].SetYAxisUnit(_T("mm"));
	m_Graph[eGraph_Long_T].InitialrizeGraph();


	m_Graph[eGraph_Long_B].SetGraph(6, 1, RGB(240,240,240), 10, 10, 3,0.3);
	m_Graph[eGraph_Long_B].SetTitle(_T("Long Btm"));
	m_Graph[eGraph_Long_B].SetXAxisUnit(_T("Ea"));
	m_Graph[eGraph_Long_B].SetYAxisUnit(_T("mm"));
	m_Graph[eGraph_Long_B].InitialrizeGraph();


#pragma region Name


#pragma endregion

#pragma region Title


#pragma  endregion




	//SetTimer(0, 10, nullptr);


	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
}

void CFormViewGraph::OnTimer(UINT_PTR nIDEvent)
{
}

void CFormViewGraph::OnDestroy()
{
	CRavidFormViewBase::OnDestroy();
}

void CFormViewGraph::PreSubclassWindow()
{
// 	try
// 	{
// 		if(!GetSafeHwnd())	throw (DWORD)0;
// 
// 		ModifyStyle(0, SS_NOTIFY | WS_CLIPCHILDREN | SS_SIMPLE | CS_DBLCLKS);
// 
// 		CClientDC dc(this);
// 		CRect rcClient;
// 		GetClientRect(rcClient);
// 
// 		//bmp Map
// 		m_memBm.CreateCompatibleBitmap(&dc, rcClient.Width(), rcClient.Height());
// 	}
// 	catch(DWORD err)
// 	{
// 		err;
// 	}
// 
// 
// 	CFormView::PreSubclassWindow();

}

void CFormViewGraph::SetDataTest(double db1, double db2, double db3)
{
	CGraphDev::GRAPH_DATA eData;
	

	


	eData.dbMax = 0.283;
	eData.dbAvr = 0.1782;
	eData.dbMin = 0.0834;
	
	m_Graph[0].SetGraphData(eData);
	m_Graph[1].SetGraphData(eData);
	m_Graph[2].SetGraphData(eData);
	m_Graph[3].SetGraphData(eData);
	m_Graph[4].SetGraphData(eData);
	m_Graph[5].SetGraphData(eData);
	m_Graph[6].SetGraphData(eData);
	
}

void CFormViewGraph::ClearGraphDataTest(int nIndex)
{
	m_Graph[nIndex].ClearGraphData();
}
