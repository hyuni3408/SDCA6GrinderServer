#pragma once
#include <afxwin.h>
#include "vector"

class CGraphDev :
	public CStatic
{
public:





	typedef struct DrawGraph_HeadItem
	{
		CRect rcPosition;
		CString strName;

		DrawGraph_HeadItem()
		{
			Clear();

		}

		void Clear()
		{
			rcPosition.SetRect(0,0,0,0);
			strName = _T("");

		}

		DrawGraph_HeadItem &operator=(const DrawGraph_HeadItem &src)
		{
			this->rcPosition = src.rcPosition;

			this->strName = src.strName;


			return *this;
		}
	}EDrawGraph_HeadItem, *LPEDrawGraph_HeadItem;


	typedef struct GRAPH_DATA
	{

		//Real Data
		bool bState;

		int nCount;		
		
		CString strGlassID;
		CString strFlowID;
		CString strStepID;
		CString strLotID;

		double dbMin;
		double dbMax;
		double dbAvr;


		//Draw Data
		CRect rcMin;
		CRect rcMax;
		CRect rcAvr;

		COLORREF Min_Color;
		COLORREF Max_Color;
		COLORREF Avr_Color;


		

		GRAPH_DATA()
		{
			Clear();
		}

		void Clear()
		{
			bState = false;
			nCount = 0;

			strGlassID = _T("");
			strFlowID = _T("");
			strStepID = _T("");
			strLotID = _T("");


			dbMax = 0.f;
			
			dbMin = 0.f;
			
			dbAvr = 0.f;
			
			rcMin.SetRect(0, 0, 0, 0);
			rcMax.SetRect(0, 0, 0, 0);
			rcAvr.SetRect(0, 0, 0, 0);

			Min_Color = RGB(0, 255, 0);
			Max_Color = RGB(255, 0, 0);
			Avr_Color = RGB(255, 255, 0);
		}

		GRAPH_DATA &operator=(const GRAPH_DATA &src)
		{
			this->bState = src.bState;

			this->nCount = src.nCount;

			this->strGlassID = src.strGlassID;
			this->strFlowID = src.strFlowID;
			this->strStepID = src.strStepID;
			this->strLotID = src.strLotID;


			this->dbMax = src.dbMax;
			this->dbMin = src.dbMin;
			this->dbAvr = src.dbAvr;


			this->rcMin = src.rcMin;
			this->rcMax = src.rcMax;
			this->rcAvr = src.rcAvr;

			this->Min_Color = src.Min_Color;
			this->Max_Color = src.Max_Color;
			this->Avr_Color = src.Avr_Color;


			return *this;
		}

	}EGRAPH_DATA, *LPEGRAPH_DATA;

protected:
	typedef struct GRAPH_TYPE
	{
		enum class eGraphType
		{
			eType_None = -1,
			eType_Base,
			eType_Dispersion,  //분산형....나중에 추가..

			eType_Cnt,

		};
		//Index
		int nGraphIndex;

		//Type
		eGraphType eType;

		CString strTitle;

		//Color
		COLORREF Gprph_Bkcolor;
		
		//Graph Line Color
		CString strXUnit;
		int nXCount;
		double dbXRange;

		COLORREF Color_HorizontalLine;
		bool bHorizontal_ShowLine;
		bool bHorizontal_Grid;

		
		CString strYUnit;

		int nYCount;
		double dbYRange;

		COLORREF Color_VerticalLine;
		bool bVertical_ShowLine;
		bool bVertical_Grid;



		//Graph Draw Data
		CRect rcFrame;							//한번만 계산하고 Zoom으로 계산
		CRect rcGraph;							//한번만계산하고 Zoom으로 계산
		
		CRect rcXUnit;							//한번만계산하고 Zoom으로 계산
		CRect rcYUnit;							//한번만계산하고 Zoom으로 계산


		
		std::vector<DrawGraph_HeadItem>vecX_RectInfo;		//변하지 않는다....
		std::vector<DrawGraph_HeadItem>vecY_RectInfo;		//변하지 않는다....



		//Data in Graph Que
		std::deque<GRAPH_DATA>queHorizontalData;		//실제 Data...
		

		GRAPH_TYPE()
		{
			Clear();
		}

		void Clear()
		{
			strTitle = _T("");
			nGraphIndex = 0;

			eType  = eGraphType::eType_Dispersion;
			Gprph_Bkcolor = RGB( 220, 220, 220 );

			strXUnit = _T("");
			queHorizontalData.clear();

			nXCount = 0;
			dbXRange = 0;

			Color_HorizontalLine = RGB( 128, 128, 128 );
			bHorizontal_ShowLine = false;
			bHorizontal_Grid = false;

			strYUnit = _T("");
		
			nYCount = 0;
			dbYRange = 0;

			Color_VerticalLine = RGB(128, 128, 128);
			bVertical_ShowLine = false;
			bVertical_Grid = false;


			//Draw Item
			rcFrame.SetRect(0 ,0 ,0 ,0);
			rcGraph.SetRect(0, 0, 0, 0);
			vecX_RectInfo.clear();
			vecY_RectInfo.clear();
		}

		GRAPH_TYPE &operator=(const GRAPH_TYPE &src)
		{
			this->strTitle = src.strTitle;

			this->nGraphIndex = src.nGraphIndex;

			this->eType = src.eType;
			this->Gprph_Bkcolor = src.Gprph_Bkcolor;


			this->strXUnit = src.strXUnit;
			this->queHorizontalData = src.queHorizontalData;
			this->Color_HorizontalLine = src.Color_HorizontalLine;
			this->bHorizontal_ShowLine = src.bHorizontal_ShowLine;
			this->bHorizontal_Grid = src.bHorizontal_Grid;

			this->strYUnit = src.strYUnit;
			this->Color_VerticalLine = src.Color_VerticalLine;
			this->bVertical_ShowLine = src.bVertical_ShowLine;
			this->bVertical_Grid = src.bVertical_Grid;
			

			//Draw Item
			this->rcFrame = src.rcFrame;
			this->rcGraph = src.rcGraph;
			this->vecX_RectInfo = src.vecX_RectInfo;
			this->vecY_RectInfo = src.vecY_RectInfo;

		

			return *this;
		}

	}EGRAPH_TYPE, *LPEGRAPH_TYPE;






public:
	CGraphDev();
	virtual ~CGraphDev();


	//GDI+
	ULONG_PTR m_gdiplusToken;


protected:

	


private:
	GRAPH_TYPE *m_Graph;

	CBitmap m_memBm;

	bool m_bCalcFail = false;

	double m_dZoomRatio;
	double m_dPtPerD_X;
	double m_dDPerPt_X;

	double m_dPtPerD_Y;
	double m_dDPerPt_Y;

	double m_dPtPerRealD_Y;
	double m_dRealDPerPt_Y;


	CCriticalSection m_csDrawing;

	

//Msg
public:
	DECLARE_MESSAGE_MAP()
	virtual BOOL Create(LPCTSTR lpszText, DWORD dwStyle, const RECT& rect, CWnd* pParentWnd, UINT nID = 0xffff);
	afx_msg void OnPaint();
	virtual void PreSubclassWindow();
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	virtual void OnInitialUpdate();
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg BOOL OnMouseWheel(UINT nFlags, short zDelta, CPoint pt);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnMButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnMButtonDblClk(UINT nFlags, CPoint point);
	afx_msg void OnMButtonDown(UINT nFlags, CPoint point);

//funtion
public:

	bool SetGraph(int nIndex, int nType, COLORREF bkColor, int dbXCount,  double dbXRange, int dbYCount,double dbYRange);


	bool SetGridLine(int nDirection,bool bState);
	
	bool SetTitle(CString strTitle);
	bool GetTitle(CString &strTitle);



	void SetXAxisUnit(_In_ CString strUnit);
	CString GetXAxisUnit();

	void SetYAxisUnit(_In_ CString strUnit);
	CString GetYAxisUnit();

	void	ClearGraphData();
	void	SetGraphData(GRAPH_DATA GraphData1);


	void	InitialrizeGraph();
	void	InitialrizeData();


};

