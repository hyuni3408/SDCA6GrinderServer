#include "stdafx.h"
#include "CGraphDev.h"
#include <omp.h>

#define HORIZONTAL_COUNT 10
#define VERTICAL_COUNT 3

#define ZOOM_CHANGE_UNIT (0.1)
#define ZOOM_MAX_VALUE (10.0)
#define ZOOM_MIN_VALUE (1.0)
#define TEXT_ZOOM_CHANGE_UNIT (1.5)

CGraphDev::CGraphDev()
{
	//GDI+
	GdiplusStartupInput gdiplusStartupInput;
	GdiplusStartup(&m_gdiplusToken, &gdiplusStartupInput, NULL);
	m_Graph = nullptr;


	m_dZoomRatio = 1.000;

	m_dPtPerD_X = 0.000;
	m_dDPerPt_X = 0.000;

	m_dPtPerD_Y = 0.000;
	m_dDPerPt_Y = 0.000;


	m_dPtPerRealD_Y = 0.000;
	m_dRealDPerPt_Y = 0.000;
}

CGraphDev::~CGraphDev()
{
	if (m_Graph)
	{
		delete m_Graph;
		m_Graph = nullptr;
	}

	GdiplusShutdown(m_gdiplusToken);
}

BEGIN_MESSAGE_MAP(CGraphDev, CStatic)
	ON_WM_PAINT()
	ON_WM_SIZE()
	ON_WM_LBUTTONDOWN()
	ON_WM_MOUSEWHEEL()
	ON_WM_LBUTTONUP()
	ON_WM_MBUTTONDBLCLK()
	ON_WM_MBUTTONDOWN()
	ON_WM_MOUSEMOVE()
	ON_WM_MBUTTONUP()
	ON_WM_DROPFILES()
	ON_WM_KEYDOWN()
	ON_WM_KEYUP()

END_MESSAGE_MAP()

BOOL CGraphDev::Create(LPCTSTR lpszText, DWORD dwStyle, const RECT & rect, CWnd * pParentWnd, UINT nID)
{
	return 0;
}

void CGraphDev::OnPaint()
{
	CPaintDC dc(this); // device context for painting
					   // TODO: 여기에 메시지 처리기 코드를 추가합니다.
					   // 그리기 메시지에 대해서는 CStatic::OnPaint()을(를) 호출하지 마십시오.

	
	m_csDrawing.Lock();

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

	
	//배경.....
	CRect rcFrame;

	rcFrame.SetRect(rcClient.left, rcClient.top, rcClient.right, rcClient.bottom);
	memDC.FillSolidRect(rcFrame, RGB(200,200,200));
	
	CRect rcFrameInner;
	rcFrameInner.SetRect(rcClient.TopLeft(),rcClient.BottomRight());
	
	rcFrameInner.left += 1;
	rcFrameInner.top += 1;
	rcFrameInner.right -= 1;
	rcFrameInner.bottom -= 1;

	memDC.FillSolidRect(rcFrameInner, WHITE);



	if (m_Graph != NULL)
	{
		
		
		//Draw Graph
		CPen myPen(PS_SOLID,1,BLACK);
 
		memDC.FillSolidRect(m_Graph->rcGraph, m_Graph->Gprph_Bkcolor);

  		memDC.SelectObject(myPen);
 		memDC.MoveTo(m_Graph->rcGraph.left-1, m_Graph->rcGraph.top);
  		memDC.LineTo(m_Graph->rcGraph.left-1,m_Graph->rcGraph.bottom+1);
  		memDC.MoveTo(m_Graph->rcGraph.left,m_Graph->rcGraph.bottom);
  		memDC.LineTo(m_Graph->rcGraph.right,m_Graph->rcGraph.bottom);
  
  	
 		myPen.DeleteObject();

		memDC.SetTextColor(BLACK);
		memDC.SetBkMode(TRANSPARENT);
		
		for(auto& item : m_Graph->vecX_RectInfo)
		{
			
			if (item.strName != _T("0"))
			{
				myPen.CreatePen(PS_SOLID, 1, BLACK);
				memDC.SelectObject(myPen);
				memDC.MoveTo(item.rcPosition.CenterPoint().x, m_Graph->rcGraph.top);
				memDC.LineTo(item.rcPosition.CenterPoint().x, m_Graph->rcGraph.bottom);
				myPen.DeleteObject();
			}
			
			
		}
			
		memDC.SetTextColor(BLACK);
		memDC.SetBkMode(TRANSPARENT);
		for(auto& item : m_Graph->vecY_RectInfo)
		{
			memDC.DrawText(item.strName, item.rcPosition, DT_CENTER | DT_SINGLELINE | DT_TOP);
			if(item.strName != _T("0.0"))
			{
				myPen.CreatePen(PS_DOT, 1, RED);
				memDC.SelectObject(myPen);
				memDC.MoveTo(m_Graph->rcGraph.left, item.rcPosition.CenterPoint().y);
				memDC.LineTo( m_Graph->rcGraph.right, item.rcPosition.CenterPoint().y);
				
				myPen.DeleteObject();
			}
		}
			
		memDC.SetTextColor(BLACK);
		memDC.SetBkMode(TRANSPARENT);

		for(auto& item : m_Graph->vecX_RectInfo)
			memDC.DrawText(item.strName, item.rcPosition, DT_CENTER | DT_SINGLELINE | DT_TOP);

		
		

		
		//실제 데이터
		if (m_Graph->queHorizontalData.size() !=0)
		{
			for (auto &item : m_Graph->queHorizontalData)
			{

				myPen.CreatePen(PS_SOLID, 1, BLACK); // 색상을 직접 지정하거나 매크로 등을 사용

				//CBrush 객체 생성
				CBrush brushMax(item.Max_Color);
				CBrush brushAvr(item.Avr_Color);
				CBrush brushMin(item.Min_Color);

				// Pen과 Brush 선택
				memDC.SelectObject(myPen);
				memDC.SelectObject(brushMax);

				// 사각형 그리기
				memDC.Rectangle(item.rcMax);

				// 다음 Brush로 교체
				memDC.SelectObject(brushAvr);
				memDC.Rectangle(item.rcAvr);

				memDC.SelectObject(brushMin);
				memDC.Rectangle(item.rcMin);

				myPen.DeleteObject();
// 				CPen myPen;//
// 
// 				CBrush brush(item.Max_Color);
// 				
// 
// 				myPen.CreatePen(PS_SOLID, 1, BLACK);
// 				memDC.SelectObject(myPen);
// 				
// 
// 				memDC.SelectObject(&brush);
// 				memDC.Rectangle(item.rcMax);
// 				brush.DeleteObject();
// 
// 				brush.CreateSolidBrush(item.Avr_Color);
// 				memDC.SelectObject(&brush);
// 				memDC.Rectangle(item.rcAvr);
// 				brush.DeleteObject();
// 
// 				brush.CreateSolidBrush(item.Min_Color);
// 				memDC.SelectObject(&brush);
// 				memDC.Rectangle(item.rcMin);
// 				brush.DeleteObject();

				
			}
		}

		//Draw Title

		memDC.DrawText(m_Graph->strTitle, rcClient, DT_CENTER | DT_SINGLELINE | DT_TOP);


		//Draw X Unit
		if(m_Graph->vecX_RectInfo.size() != 0)
			memDC.DrawText(m_Graph->strTitle, m_Graph->rcXUnit, DT_CENTER | DT_SINGLELINE | DT_TOP);

		if(m_Graph->vecY_RectInfo.size() != 0)
			memDC.DrawText(m_Graph->strTitle, m_Graph->rcXUnit, DT_LEFT | DT_SINGLELINE | DT_VCENTER);


	}







// 	if(m_Graph != NULL)
// 	{
// 		CRect rcGraph;
// 		rcGraph.SetRect(rcFrameInner.TopLeft(),rcFrameInner.BottomRight());
// 
// 		rcGraph.left += rcFrameInner.Width()/20;
// 		rcGraph.top += rcFrameInner.Height()/10;
// 		rcGraph.right -= rcFrameInner.Width()/40;
// 		rcGraph.bottom -= rcFrameInner.Height()/6;
// 
// 		CPen myPen(PS_SOLID,1,BLACK);
// 
//  		memDC.SelectObject(myPen);
// 		memDC.MoveTo(rcGraph.left-1, rcGraph.top);
//  		memDC.LineTo(rcGraph.left-1,rcGraph.bottom+1);
//  
//  		memDC.MoveTo(rcGraph.left,rcGraph.bottom);
//  		memDC.LineTo(rcGraph.right,rcGraph.bottom);
//  
//  	
// 		myPen.DeleteObject();
// 
// 
// 		memDC.FillSolidRect(rcGraph, m_Graph->Gprph_Bkcolor);
// 
// 		memDC.SetTextColor(BLACK);
// 		memDC.SetBkMode(TRANSPARENT);
// 		
// 	 	memDC.DrawText(m_Graph->strTitle,rcClient,DT_CENTER | DT_SINGLELINE | DT_TOP);
// 
// 		CString strData;
// 
// 		//X,Y UnitName Draw
// 		//X
// 		strData.Format(_T("[%s]"), m_Graph->strXUnit);
// 		memDC.DrawText(strData,
// 					   CRect(rcGraph.right+5 , rcGraph.bottom-15 , rcGraph.right + 30, rcGraph.bottom + 15)
// 					   , DT_LEFT | DT_SINGLELINE | DT_VCENTER);
// 		//Y
// 		strData.Format(_T("[%s]"), m_Graph->strYUnit);
// 		memDC.DrawText(strData,
// 					   CRect(rcGraph.left - 60, rcGraph.CenterPoint().y - 15, rcGraph.left + 30, rcGraph.CenterPoint().y + 15)
// 					   , DT_LEFT | DT_SINGLELINE | DT_VCENTER);
// 		//memDC.DrawText(m_Graph->strYUnit, rcFrameInner, DT_RIGHT | DT_SINGLELINE | DT_VCENTER);
// 
// 
// 
// 		//원점
// 		CPoint cpXAnchor(rcGraph.left - 7,rcGraph.bottom + 5);
// 		CPoint cpYAnchor(rcGraph.left -25,rcGraph.bottom - 10);
// 
// 		
// 		//X Unit 그리기
// 		int nData = rcGraph.Width() / m_Graph->nXCount;
// 		nData-=3;
// 
// 		int nCount = 0;
// 
// 		for (int i = 0 ; i < m_Graph->nXCount; ++i)
// 		{
// 			strData.Format(_T("%d"), i+1);
// 			memDC.DrawText((LPCTSTR)strData,
// 						   CRect(cpXAnchor.x + ((i+1)*nData), cpXAnchor.y, cpXAnchor.x + 14 + ((i+1)*nData), cpXAnchor.y + 15),
// 						   DT_CENTER | DT_SINGLELINE | DT_VCENTER);
// 			myPen.CreatePen(PS_SOLID, 1, BLACK);
// 			memDC.SelectObject(myPen);
// 			memDC.MoveTo(rcGraph.left + ((i+1)*nData), rcGraph.top);
// 			memDC.LineTo(rcGraph.left + ((i+1)*nData), rcGraph.bottom);
// 			myPen.DeleteObject();
// 		}
// 
// 
// // 		for(auto& elem : m_Graph->queHorizontalData) 
// // 		{ 
// // 			nCount++;
// // 			strData.Format(_T("%d"), elem.nCount+1);
// // 			memDC.DrawText((LPCTSTR)strData,
// // 						   CRect(cpXAnchor.x + (nCount*nData), cpXAnchor.y , cpXAnchor.x + 14 + (nCount*nData), cpXAnchor.y + 15),
// // 						   DT_CENTER | DT_SINGLELINE | DT_VCENTER);
// // 
// // 			myPen.CreatePen(PS_SOLID, 1, BLACK);
// // 			memDC.SelectObject(myPen);
// // 			memDC.MoveTo(rcGraph.left + (nCount*nData), rcGraph.top);
// // 			memDC.LineTo(rcGraph.left + (nCount*nData), rcGraph.bottom);
// // 			myPen.DeleteObject();
// // 
// // 		}
// 
// 
// 		nCount = 0;
// 		double dbYData = 0;
// 
// 		nData = rcGraph.Height() / m_Graph->nYCount;
// 		nData -=4;
// 		dbYData = m_Graph->dbYRange/m_Graph->nYCount;
// 		strData.Format(_T("%d"), 0);
// 		memDC.DrawText((LPCTSTR)strData,
// 					   CRect(cpYAnchor.x, cpYAnchor.y - (nData*nCount) , cpYAnchor.x +20 , cpYAnchor.y+15 - (nData*nCount)),
// 					   DT_CENTER | DT_SINGLELINE | DT_VCENTER);
// 
// 		for (int i = 0; i < m_Graph->nYCount; ++i)
// 		{
// 			strData.Format(_T("%.1lf"), dbYData*(i+1));
// 			memDC.DrawText((LPCTSTR)strData,
// 						   CRect(cpYAnchor.x, cpYAnchor.y - (nData*(i+1)), cpYAnchor.x + 20, cpYAnchor.y + 15 - (nData*(i+1))),
// 						   DT_CENTER | DT_SINGLELINE | DT_VCENTER);
// 
// 			myPen.CreatePen(PS_DOT, 1, RED);
// 			memDC.SelectObject(myPen);
// 
// 			if(i != m_Graph->nYCount)
// 			{
// 				memDC.MoveTo(rcGraph.left, rcGraph.bottom - (nData*(i+1)));
// 				memDC.LineTo(rcGraph.right, rcGraph.bottom - (nData*(i+1)));
// 			}
// 			
// 			myPen.DeleteObject();
// 
// 		}
// // 		for(auto& elem : m_Graph->vecVerticalData)
// // 		{
// // 			nCount++;
// // 			strData.Format(_T("%.1lf"), elem);
// // 			memDC.DrawText((LPCTSTR)strData,
// // 						   CRect(cpYAnchor.x, cpYAnchor.y - (nData*nCount) , cpYAnchor.x +20 , cpYAnchor.y+15 - (nData*nCount)),
// // 						   DT_CENTER | DT_SINGLELINE | DT_VCENTER);
// // 
// // 			myPen.CreatePen(PS_DOT, 1, RED);
// // 			memDC.SelectObject(myPen);
// // 			if (nCount != m_Graph->vecVerticalData.size())
// // 			{
// // 				memDC.MoveTo(rcGraph.left, rcGraph.bottom - (nData*nCount));
// // 				memDC.LineTo(rcGraph.right, rcGraph.bottom - (nData*nCount));
// // 			}
// // 			
// // 			myPen.DeleteObject();
// // 		}
// 
// 
// 	}
// 	else
// 	{
// 		//NoGraph
// 		int nCheck = 0;
// 
// 		CRect rcGraph;
// 		rcGraph.SetRect(rcFrameInner.TopLeft(), rcFrameInner.BottomRight());
// 
// 		rcGraph.left += rcFrameInner.Width() / 20;
// 		rcGraph.top += rcFrameInner.Height() / 10;
// 		rcGraph.right -= rcFrameInner.Width() / 40;
// 		rcGraph.bottom -= rcFrameInner.Height() / 6;
// 
// 		CPen myPen(PS_SOLID, 1, BLACK);
// 
// 		memDC.SelectObject(myPen);
// 		memDC.MoveTo(rcGraph.left - 1, rcGraph.top);
// 		memDC.LineTo(rcGraph.left - 1, rcGraph.bottom + 1);
// 
// 		memDC.MoveTo(rcGraph.left, rcGraph.bottom);
// 		memDC.LineTo(rcGraph.right, rcGraph.bottom);
// 
// 
// 		myPen.DeleteObject();
// 
// 
// 		memDC.FillSolidRect(rcGraph,  RGB(240,240,240));
// 
// 		memDC.SetTextColor(BLACK);
// 		memDC.SetBkMode(TRANSPARENT);
// 
// 
// 		memDC.DrawText(_T("No Graph"), rcClient, DT_CENTER | DT_SINGLELINE | DT_TOP);
// 	}
// 
// 	//여기서 Data Draw
// 	if(m_Graph != NULL)
// 	{
// 		for(auto& eData : m_Graph->queHorizontalData)
// 		{
// 			
// 			int nSuccess = 0;
// 			nSuccess = m_Graph->nGraphIndex;
// 			CString strCehck;
// 			strCehck.Format(_T("%d"),m_Graph->queHorizontalData.size());
// 			memDC.DrawText(strCehck, rcClient, DT_CENTER | DT_SINGLELINE | DT_TOP);
// 
// 		}
// 
// 	}
	

		//CPen myPen(PS_SOLID,5,BLACK);

// 		memDC.SelectObject(myPen);
// 		memDC.MoveTo(rcClient.left,rcClient.top);
// 		memDC.LineTo(rcClient.right,rcClient.top);
// 
// 		memDC.MoveTo(rcClient.right,rcClient.top);
// 		memDC.LineTo(rcClient.right,rcClient.bottom);
// 
// 		memDC.MoveTo(rcClient.right, rcClient.bottom);
// 		memDC.LineTo(rcClient.left, rcClient.bottom);
// 
// 		memDC.MoveTo(rcClient.left, rcClient.bottom);
// 		memDC.LineTo(rcClient.left, rcClient.top);
// 
// 		myPen.DeleteObject();
// 
// 		myPen.CreatePen(PS_SOLID,1,BLACK);
// 
// 		myPen.DeleteObject();
	
	//GDI+
// 	Gdiplus::Graphics g(memDC.GetSafeHdc());
// 	g.SetSmoothingMode(SmoothingModeAntiAlias);
// 	Gdiplus::SolidBrush brush(Gdiplus::Color::MakeARGB(255, 100, 10, 10));
// 	Gdiplus::Pen pen(Gdiplus::Color::MakeARGB(255, 100, 10, 10));
	


	//1. Draw Background
	//Gdiplus::Rect rc(rcClient.left, rcClient.top, rcClient.Width(), rcClient.Height());

	
	

	//g.FillRectangle(&brush, rc);

	
	CClientDC clientDC(this);
	clientDC.BitBlt(0, 0, rcClient.Width(), rcClient.Height(), &memDC, 0, 0, SRCCOPY);

	memDC.SelectObject(pOldBm);


	m_csDrawing.Unlock();
}

void CGraphDev::PreSubclassWindow()
{
	try
	{
		if(!GetSafeHwnd())	throw (DWORD)0;

		ModifyStyle(0, SS_NOTIFY | WS_CLIPCHILDREN | SS_SIMPLE | CS_DBLCLKS);

		CClientDC dc(this);
		CRect rcClient;
		GetClientRect(rcClient);

		//bmp Map
		m_memBm.CreateCompatibleBitmap(&dc, rcClient.Width(), rcClient.Height());
	}
	catch(DWORD err)
	{
		err;
	}


	CStatic::PreSubclassWindow();
}

BOOL CGraphDev::PreTranslateMessage(MSG * pMsg)
{
	// 화면 꺼짐 방지
	if(pMsg->message == WM_KEYDOWN)
	{
		if(pMsg->wParam == VK_RETURN)
			return TRUE;
		else if(pMsg->wParam == VK_ESCAPE)
			return TRUE;
	}
	return CStatic::PreTranslateMessage(pMsg);
}

void CGraphDev::OnSize(UINT nType, int cx, int cy)
{
	return CStatic::OnSize(nType,cx,cy);
}

void CGraphDev::OnInitialUpdate()
{
	InitializeThreadDisplayer(); // SetTimer 10ms
}

void CGraphDev::OnMouseMove(UINT nFlags, CPoint point)
{
	CStatic::OnMouseMove(nFlags, point);
}

BOOL CGraphDev::OnMouseWheel(UINT nFlags, short zDelta, CPoint pt)
{
	m_csDrawing.Lock();

	CPoint ptCenter;
	CRect rcClinet;
	this->GetClientRect(rcClinet);
	ptCenter = rcClinet.CenterPoint();

	double dPosOffset_X = pt.x - ptCenter.x;
	double dPosOffset_Y = pt.y - ptCenter.y;


// 	double dViewPos_X = m_dViewPos_X + (dPosOffset_X * m_dMMPerPt);
// 	double dViewPos_Y = m_dViewPos_Y + (dPosOffset_Y * m_dMMPerPt);

	if(zDelta < 0)
	{
		m_dZoomRatio -= ZOOM_CHANGE_UNIT;
	}
	else
	{
		m_dZoomRatio += ZOOM_CHANGE_UNIT;
	}

	if(m_dZoomRatio < ZOOM_MIN_VALUE)
	{
// 		if(m_FrameDesign)
// 		{
// 			m_dZoomRatio = 1.0;
// 			m_dViewPos_X = m_Graph->rcGraph.Width() / 2.0;
// 			m_dViewPos_Y = m_FrameDesign->dFrameHeight_mm / 2.0;
// 		}

		m_dZoomRatio = ZOOM_MIN_VALUE;
	}
	if(m_dZoomRatio > ZOOM_MAX_VALUE) m_dZoomRatio = ZOOM_MAX_VALUE;

	InitialrizeGraph();
	InitialrizeData();

	m_csDrawing.Unlock();

	return CStatic::OnMouseWheel(nFlags, zDelta, pt);
}

void CGraphDev::OnLButtonDown(UINT nFlags, CPoint point)
{
	CStatic::OnLButtonDown(nFlags, point);
}

void CGraphDev::OnLButtonUp(UINT nFlags, CPoint point)
{
	CStatic::OnLButtonUp(nFlags, point);
}

void CGraphDev::OnMButtonUp(UINT nFlags, CPoint point)
{
	CStatic::OnMButtonUp(nFlags, point);
}

void CGraphDev::OnMButtonDown(UINT nFlags, CPoint point)
{
	CStatic::OnMButtonDown(nFlags, point);
}

bool CGraphDev::SetGraph(int nIndex, int nType, COLORREF bkColor, int nXCount,  double dbXRange, int nYCount,double dbYRange)
{
	bool bResult = false;

	do 
	{
		if (m_Graph == nullptr)
			m_Graph = new GRAPH_TYPE;
		
		if ((int)GRAPH_TYPE::eGraphType::eType_Base > nType ||
			(int)GRAPH_TYPE::eGraphType::eType_Cnt < nType)
			nType = 1;
		


		if (nXCount < HORIZONTAL_COUNT)
			nXCount = HORIZONTAL_COUNT;

		m_Graph->nXCount = nXCount;
		m_Graph->dbXRange = dbXRange;

		if(nYCount < VERTICAL_COUNT)
			nYCount = VERTICAL_COUNT;
		
		m_Graph->nYCount = nYCount;
		m_Graph->dbYRange = dbYRange;
	

		m_Graph->nGraphIndex = nIndex;
		m_Graph->eType = (GRAPH_TYPE::eGraphType)nType;
		m_Graph->Gprph_Bkcolor = bkColor;
		

		
		double dbCheck  = dbXRange/nXCount;
		
		dbCheck  = dbYRange/nYCount;
		



		//Draw Calcurate
		InitialrizeGraph();



// 		for(auto& elem : m_Graph->queHorizontalData)
// 		{ 
// 			elem.bState = false;
// 			elem.nCount = nCount++; 
// 		}

		bResult = true;

	} while (false);
	
	return bResult;
}

bool CGraphDev::SetGridLine(int nDirection, bool bState)
{
	return false;
}

bool CGraphDev::SetTitle(CString strTitle)
{
	bool bResult = false;
	do 
	{
		if (m_Graph == nullptr)
			break;
		
		m_csDrawing.Lock();

		m_Graph->strTitle = strTitle;

		m_csDrawing.Unlock();

	} while (false);

	return bResult;
}

bool CGraphDev::GetTitle(CString &strTitle)
{
	m_csDrawing.Lock();
	strTitle.Format(_T("%s"),m_Graph->strTitle);
	m_csDrawing.Unlock();
	return true;
}

void CGraphDev::SetXAxisUnit(CString strUnit)
{
	m_csDrawing.Lock();
	m_Graph->strXUnit = strUnit;
	m_csDrawing.Unlock();
}

CString CGraphDev::GetXAxisUnit()
{
	
	return m_Graph->strXUnit;
	
}

void CGraphDev::SetYAxisUnit(CString strUnit)
{
	m_csDrawing.Lock();
	m_Graph->strYUnit = strUnit;
	m_csDrawing.Unlock();
}

CString CGraphDev::GetYAxisUnit()
{
	
	return m_Graph->strYUnit;
}

void CGraphDev::ClearGraphData()
{
	m_csDrawing.Lock();
	m_Graph->queHorizontalData.clear();
	m_csDrawing.Unlock();

	Invalidate();

}

void CGraphDev::SetGraphData(GRAPH_DATA GraphData)
{
	
	GRAPH_DATA eData(GraphData);

	//Size 
	if (m_Graph->queHorizontalData.size() > 9)
		m_Graph->queHorizontalData.pop_front();
	
	m_Graph->queHorizontalData.push_back(eData);

	InitialrizeData();
	
}

void CGraphDev::InitialrizeGraph()
{
	CString strLog;
// 	CPerformanceCounter pfc;
// 	pfc.Start();

	m_csDrawing.Lock();

	if(m_Graph == NULL)
	{
		m_bCalcFail = true;
		m_csDrawing.Unlock();
		return;
	}
	else
	{
		CRect rcClient;
		this->GetClientRect(rcClient);


		if(m_Graph->nXCount == 0 || rcClient.Width() == 0
		   || m_Graph->nYCount == 0 || rcClient.Height() == 0)
		{
			m_bCalcFail = true;
			m_csDrawing.Unlock();
			return;
		}
		else
			m_bCalcFail = false;

		//그래프를 그릴 위치를 먼저 잡는다....
		double dGraphSizeW = 0.0;
		double dGraphSizeH = 0.0;

		double dGraphOffset_X = 0.0;
		double dGraphOffset_Y = 0.0;


		//이건 그래프의 실제 값이 아닌 Client Rect 정보로 비율을 정한다. 
		if(rcClient.Width() > rcClient.Height())
		{
			dGraphSizeW = (double)rcClient.Width();
			dGraphOffset_X = (double)rcClient.Width() * 0.04;
			dGraphSizeW -= (dGraphOffset_X);


			dGraphSizeH = (double)rcClient.Height();
			dGraphOffset_Y = (double)rcClient.Height() * 0.09;
			dGraphSizeH -= (dGraphOffset_Y);

		}
		else
		{

			dGraphSizeW = (double)rcClient.Width();
			dGraphOffset_X = (double)rcClient.Width() * 0.04;
			dGraphSizeW -= (dGraphOffset_X );


			dGraphSizeH = (double)rcClient.Height();
			dGraphOffset_Y = (double)rcClient.Height() * 0.08;
			dGraphSizeH -= (dGraphOffset_Y );
		}

		


		m_Graph->rcGraph.left = rcClient.left + dGraphOffset_X;
		m_Graph->rcGraph.right = rcClient.right - dGraphOffset_X*0.5;
		m_Graph->rcGraph.top = rcClient.top + dGraphOffset_Y;
		m_Graph->rcGraph.bottom = rcClient.bottom - dGraphOffset_Y * 2;


		//맨 앞 0 Data...
		m_Graph->vecX_RectInfo.resize(m_Graph->nXCount + 1);
		m_Graph->vecY_RectInfo.resize(m_Graph->nYCount + 1);



		//X,Y 비율을 따로 가져가야 한다....그 기준마다 다르기 때문
		 

		CRect rcBaseGraph;
		rcBaseGraph = m_Graph->rcGraph;

		if (m_Graph->vecX_RectInfo.size() != 0 )
		{
			//비율 계산....

			m_dDPerPt_X = (double)m_Graph->rcGraph.Width() / (double)(m_Graph->nXCount+1);
			m_dPtPerD_X = (double)(m_Graph->nXCount + 1) / (double)m_Graph->rcGraph.Width();

			m_dDPerPt_X *= m_dZoomRatio;
			m_dPtPerD_X *= (1.0 / m_dZoomRatio);

			
			double dbIndex = 0;
			dbIndex = m_Graph->dbXRange / (double)(m_Graph->nXCount+1);
			 

			int nCount = 0;
			for (auto &item : m_Graph->vecX_RectInfo)
			{ 
				CRect rc;
				CString strName;

				//X Position Calcurate
				//Start....
				rc.left = rcBaseGraph.left + (m_dDPerPt_X * nCount);
				rc.top = rcBaseGraph.bottom;
				rc.right = rc.left + 13;
				rc.bottom = rc.top + 30;


				item.rcPosition = rc;
				strName.Format(_T("%d"),nCount++);
				item.strName = strName;
			}

		}

		if (m_Graph->vecY_RectInfo.size() != 0 )
		{
			m_dDPerPt_Y = (double)m_Graph->rcGraph.Height()  / (double)m_Graph->nYCount +1;		//<--Count 기준 비율
			m_dPtPerD_Y = (double)m_Graph->nYCount / (double)m_Graph->rcGraph.Height();

			m_dDPerPt_Y *= m_dZoomRatio;
			m_dPtPerD_Y *= (1.0 / m_dZoomRatio);


			m_dRealDPerPt_Y = (double)m_Graph->rcGraph.Height() / m_Graph->dbYRange;		//<--Range 기준 비율
			m_dPtPerRealD_Y = m_Graph->dbYRange / (double)m_Graph->rcGraph.Height();

			m_dRealDPerPt_Y *= m_dZoomRatio;
			m_dPtPerRealD_Y *= (1.0 / m_dZoomRatio);

			double dbIndex = 0;
			dbIndex = m_Graph->dbYRange / (double)m_Graph->nYCount;

			int nCount = 0;

			for(auto &item : m_Graph->vecY_RectInfo)
			{
				CRect rc;
				CString strName;

				//Y Position Calcurate
				rc.left = rcBaseGraph.left -30;
				rc.top = rcBaseGraph.bottom - (m_dDPerPt_Y * nCount) -4;
				rc.right = rcBaseGraph.left;
				rc.bottom = rc.top +15;
				
				

				  

				item.rcPosition = rc;
				strName.Format(_T("%.1lf"), dbIndex * nCount++);
				item.strName = strName;
			}
		}

		

	}
	m_csDrawing.Unlock();
	Invalidate(FALSE);
}

void CGraphDev::InitialrizeData()
{
	//1부터 들어간다...조심해야한다.
	m_csDrawing.Lock();

	int nCount = 1;
	for(auto &item : m_Graph->queHorizontalData)
	{
		//먼저 X위치....
	
		item.rcMax = m_Graph->vecX_RectInfo.at(nCount).rcPosition; 
 		item.rcAvr = m_Graph->vecX_RectInfo.at(nCount).rcPosition;
 		item.rcMin = m_Graph->vecX_RectInfo.at(nCount).rcPosition;


		item.rcMax.DeflateRect(-4, 10);
		item.rcAvr.DeflateRect(-4, 10);
		item.rcMin.DeflateRect(-4, 10);

		item.rcMax.MoveToY((int)(m_Graph->rcGraph.Height() - m_dRealDPerPt_Y * (item.dbMax))+8 );
		item.rcAvr.MoveToY((int)(m_Graph->rcGraph.Height() - m_dRealDPerPt_Y * (item.dbAvr))+8 );
		item.rcMin.MoveToY((int)(m_Graph->rcGraph.Height() - m_dRealDPerPt_Y * (item.dbMin))+8 );


		nCount++;
	}
	

	m_csDrawing.Unlock();
	Invalidate(FALSE);

	

}

void CGraphDev::OnMButtonDblClk(UINT nFlags, CPoint point)
{
	CStatic::OnMButtonDblClk(nFlags, point);
}


