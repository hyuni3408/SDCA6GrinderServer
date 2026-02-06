#pragma once
class GraphView : public CRavidGraphView
{
	DECLARE_DYNCREATE(GraphView)
	DECLARE_MESSAGE_MAP()

protected:
	GraphView();
	GraphView(const GraphView& rImageViewTriple) { }
	virtual ~GraphView();

	CRavidDoc* GetDocument() const;
	virtual void OnInitialUpdate(); // called first time after construct

	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);


public:
#ifdef _DEBUG
	virtual void AssertValid() const;
#ifndef _WIN32_WCE
	virtual void Dump(CDumpContext& dc) const;
#endif
#endif

public:
	//virtual void OnDraw(CDC* pDC);  // 이 뷰를 그리기 위해 재정의되었습니다.

public:
	bool InitTitleName();

};

