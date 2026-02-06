#pragma once
#include "Util/TextProgressCtrl.h"
#include "Util/UtilPCState.h"

// CFormViewTop 대화 상자

class CFormViewTop : public CRavidFormViewBase
{
	DECLARE_DYNCREATE(CFormViewTop)

public:
	CFormViewTop();   // 표준 생성자입니다.
	virtual ~CFormViewTop();

	// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_FORM_VIEW_TOP };
#endif
#ifdef _DEBUG
	virtual void AssertValid() const;
#ifndef _WIN32_WCE
	virtual void Dump(CDumpContext& dc) const;
#endif
#endif
protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()


private:
	//Bitmap
	//Btn Add

	CFont      m_fontLabel;
	CFont      m_fontData;
	CFont      m_fontValue;
	enum class eSequenceType
	{
		eStart = 0,
		eStop,


	};

	enum eTimer
	{
		eTimer_PC_Status = 100,
		eTimer_Btn_Status = 200,
		eTimer_Seq_Status = 300,
	};

	enum eProgressPcStatus
	{
		eProgressPcStatus_CPU = 0,
		eProgressPcStatus_RAM,
		eProgressPcStatus_C,
		eProgressPcStatus_D,

		eProgressPcStatus_Count,
	};

	eSequenceType m_eType = eSequenceType::eStop;

	bool m_bGIFFlag = true;
public:
	virtual void OnInitialUpdate();
	afx_msg void OnDestroy();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);

	void SetSequenceType(eSequenceType eType) { m_eType = eType; }
	eSequenceType GetSequenceType() { return m_eType; }
	//
	afx_msg void OnBnClickedBtnStart();
	afx_msg void OnBnClickedBtnStop();
	afx_msg void OnBnClickedBtnModel();
	afx_msg void OnBnClickedBtnLongin();
	afx_msg void OnBnClickedBtnLog();
	afx_msg void OnBnClickedBtnDevice();
	afx_msg void OnBnClickedBtnDefectReview();
	afx_msg void OnBnClickedBtnIpt();
	afx_msg LRESULT				OnUmUser(WPARAM wParam, LPARAM lParam);
	void	InitText();
	void	InitBtn();
	void	InitProgress();
	void	UserCheck();
	void	SequenceCheck();
	void	UpdatePcStatus();

	CCtrlButtonST m_BtnStart;
	CCtrlButtonST m_BtnStop;
	CCtrlButtonST m_BtnModel;
	CCtrlButtonST m_BtnLogin;
	CCtrlButtonST m_BtnLog;
	CCtrlButtonST m_BtnDevice;
	CCtrlButtonST m_BtnDefectReview;


	CCtrlLabel m_St_Title;
	CCtrlLabel m_St_Version;
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	CPictureEx m_gif;
	CUtilPCState	m_pcStats;

	CTextProgressCtrl m_ctrlProgress[eProgressPcStatus_Count];

	void GetProgressColor(double dblUsage, COLORREF& ForeColour, COLORREF& BkColour, COLORREF& TextForeColour, COLORREF& TextBkColour);
	void UpdateProgress(int nID, double dblUsage, CString strHeader);


};
