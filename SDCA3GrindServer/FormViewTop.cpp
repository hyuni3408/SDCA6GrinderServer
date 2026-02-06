// FormViewTop.cpp: 구현 파일
//
#include "stdafx.h"
#include "resource.h"
#include "FormViewTop.h"


// CFormViewTop 대화 상자
IMPLEMENT_DYNCREATE(CFormViewTop, CRavidFormViewBase)

CFormViewTop::CFormViewTop()
	: CRavidFormViewBase(IDD_FORM_VIEW_TOP)
{

}

CFormViewTop::~CFormViewTop()
{
}

#ifdef _DEBUG
void CFormViewTop::AssertValid() const
{
	CRavidFormViewBase::AssertValid();
}

#ifndef _WIN32_WCE
void CFormViewTop::Dump(CDumpContext& dc) const
{
	CRavidFormViewBase::Dump(dc);
}
#endif
#endif //_DEBUG

void CFormViewTop::DoDataExchange(CDataExchange* pDX)
{
	CRavidFormViewBase::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_BTN_START, m_BtnStart);
	DDX_Control(pDX, IDC_BTN_STOP, m_BtnStop);
	DDX_Control(pDX, IDC_BTN_MODEL, m_BtnModel);
	DDX_Control(pDX, IDC_BTN_LOGIN, m_BtnLogin);
	DDX_Control(pDX, IDC_BTN_LOG, m_BtnLog);
	DDX_Control(pDX, IDC_BTN_DEVICE, m_BtnDevice);
	DDX_Control(pDX, IDC_BTN_DEFECT_REVIEW, m_BtnDefectReview);

	DDX_Control(pDX, IDC_STATIC_TITLE, m_St_Title);
	DDX_Control(pDX, IDC_STATIC_VERSION, m_St_Version);
	DDX_Control(pDX, IDC_GIF, m_gif);

	DDX_Control(pDX, IDC_PROG_CPU, m_ctrlProgress[eProgressPcStatus_CPU]);
	DDX_Control(pDX, IDC_PROG_RAM, m_ctrlProgress[eProgressPcStatus_RAM]);
	DDX_Control(pDX, IDC_PROG_C_DRIVE, m_ctrlProgress[eProgressPcStatus_C]);
	DDX_Control(pDX, IDC_PROG_D_DRIVE, m_ctrlProgress[eProgressPcStatus_D]);

}


BEGIN_MESSAGE_MAP(CFormViewTop, CRavidFormViewBase)
	ON_WM_DESTROY()
	ON_WM_CTLCOLOR()
	ON_WM_SIZE()
	ON_WM_ERASEBKGND()
	ON_BN_CLICKED(IDC_BTN_START, &CFormViewTop::OnBnClickedBtnStart)
	ON_BN_CLICKED(IDC_BTN_STOP, &CFormViewTop::OnBnClickedBtnStop)
	ON_BN_CLICKED(IDC_BTN_MODEL, &CFormViewTop::OnBnClickedBtnModel)
	ON_BN_CLICKED(IDC_BTN_LOGIN, &CFormViewTop::OnBnClickedBtnLongin)
	ON_BN_CLICKED(IDC_BTN_LOG, &CFormViewTop::OnBnClickedBtnLog)
	ON_BN_CLICKED(IDC_BTN_DEVICE, &CFormViewTop::OnBnClickedBtnDevice)
	ON_BN_CLICKED(IDC_BTN_DEFECT_REVIEW, &CFormViewTop::OnBnClickedBtnDefectReview)

	//ON_MESSAGE(UM_FORMVIEW_USER, &CFormViewTop::OnUmUser)

	ON_WM_TIMER()
END_MESSAGE_MAP()


// CFormViewTop 메시지 처리기


void CFormViewTop::OnInitialUpdate()
{
	CRavidFormViewBase::OnInitialUpdate();

#pragma region Create Font
	m_fontLabel.CreateFont(
		18,						// 글자높이
		9,						// 글자너비
		0,						// 출력각도
		0,						// 기준 선에서의각도
		FW_HEAVY,				// 글자굵기
		FALSE,					// Italic 적용여부
		FALSE,                  // 밑줄적용여부
		FALSE,					// 취소선적용여부
		DEFAULT_CHARSET,		// 문자셋종류
		OUT_DEFAULT_PRECIS,		// 출력정밀도
		CLIP_DEFAULT_PRECIS,	// 클리핑정밀도
		DEFAULT_QUALITY,		// 출력문자품질
		DEFAULT_PITCH,			// 글꼴Pitch
		_T("Century Gothic")		// 글꼴
	);

	m_fontValue.CreateFont(
		15,						// 글자높이
		7,						// 글자너비
		0,						// 출력각도
		0,						// 기준 선에서의각도
		FW_SEMIBOLD,				// 글자굵기
		FALSE,					// Italic 적용여부
		FALSE,                  // 밑줄적용여부
		FALSE,					// 취소선적용여부
		DEFAULT_CHARSET,		// 문자셋종류
		OUT_DEFAULT_PRECIS,		// 출력정밀도
		CLIP_DEFAULT_PRECIS,	// 클리핑정밀도
		DEFAULT_QUALITY,		// 출력문자품질
		DEFAULT_PITCH,			// 글꼴Pitch
		_T("Century Gothic")		// 글꼴
	);


	m_fontData.CreateFont(
		15,						// 글자높이
		7,						// 글자너비
		0,						// 출력각도
		0,						// 기준 선에서의각도
		FW_NORMAL,				// 글자굵기
		FALSE,					// Italic 적용여부
		FALSE,                  // 밑줄적용여부
		FALSE,					// 취소선적용여부
		DEFAULT_CHARSET,		// 문자셋종류
		OUT_DEFAULT_PRECIS,		// 출력정밀도
		CLIP_DEFAULT_PRECIS,	// 클리핑정밀도
		DEFAULT_QUALITY,		// 출력문자품질
		DEFAULT_PITCH,			// 글꼴Pitch
		_T("Century Gothic")		// 글꼴
	);
#pragma endregion


	InitBtn();
	InitText();

	SetTimer(eTimer_Seq_Status, 100, nullptr);
	SetTimer(eTimer_PC_Status, 500, nullptr);

	m_gif.Load(_T("res\\PROGRESS_3.gif"));
	m_gif.SetBkColor(WHITE);
	m_gif.Draw();

	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
}


void CFormViewTop::OnDestroy()
{
	CFormView::OnDestroy();

	KillTimer(0);

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
}


HBRUSH CFormViewTop::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CFormView::OnCtlColor(pDC, pWnd, nCtlColor);

	return hbr;
}


void CFormViewTop::OnSize(UINT nType, int cx, int cy)
{
	CFormView::OnSize(nType, cx, cy);

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
}


BOOL CFormViewTop::OnEraseBkgnd(CDC* pDC)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.

	CRect rect;
	GetClientRect(&rect);
	CBrush myBrush(RGB(255, 255, 255));

	CBrush* pOld = pDC->SelectObject(&myBrush);
	BOOL bRes = pDC->PatBlt(0, 0, rect.Width(), rect.Height(), PATCOPY);
	pDC->SelectObject(pOld);
	return bRes;
}


void CFormViewTop::OnBnClickedBtnStart()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CSequenceManager::Run();

	SetSequenceType(eSequenceType::eStart);

	CSocketHandler* pSocketEvt = dynamic_cast<CSocketHandler*>(CEventHandlerManager::GetEventHandler((int)eHandler::eHandler_Socket));
	if (!pSocketEvt)
		return;

	//pSocketEvt->WriteInterface(EInterface::EInterface_REQ_Start, true, (int)EChannel_SOCKET::EChannel_Short);
	//pSocketEvt->WriteInterface(EInterface::EInterface_REQ_Start, true, (int)EChannel_SOCKET::EChannel_Long);

	m_bGIFFlag = true;

}


void CFormViewTop::OnBnClickedBtnStop()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CSequenceManager::Stop();
	SetSequenceType(eSequenceType::eStop);

	CSocketHandler* pSocketEvt = dynamic_cast<CSocketHandler*>(CEventHandlerManager::GetEventHandler((int)eHandler::eHandler_Socket));
	if (!pSocketEvt)
		return;

	//pSocketEvt->WriteInterface(EInterface::EInterface_REQ_Stop, true, (int)EChannel_SOCKET::EChannel_Short);
	//pSocketEvt->WriteInterface(EInterface::EInterface_REQ_Stop, true, (int)EChannel_SOCKET::EChannel_Long);

	m_bGIFFlag = true;

}


void CFormViewTop::OnBnClickedBtnModel()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CRavidMainFrameToolBarHandler toolbar;

	toolbar.OpenModelManager();
}


void CFormViewTop::OnBnClickedBtnLongin()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CRavidMainFrameToolBarHandler* pRavidMainFrame = dynamic_cast<CRavidMainFrameToolBarHandler*>(AfxGetMainWnd());

	CAuthorityManager::GetCurrentUserType() == EUserType_NotLoggedOn ? pRavidMainFrame->LogIn() : pRavidMainFrame->LogOut();
}


void CFormViewTop::OnBnClickedBtnLog()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	//CUIManager::ShowMainFrameToolBar(false);
	CRavidMainFrame tool;
	CRavidMainFrameToolBarHandler toolbar;

	if (!tool.IsVisibleLogViewer())
		toolbar.OpenLogViewer();
	else
		toolbar.CloseLogViewer();
}


void CFormViewTop::OnBnClickedBtnDevice()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CRavidMainFrameToolBarHandler toolbar;
	toolbar.OpenDeviceManager();
}

void CFormViewTop::OnBnClickedBtnDefectReview()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	long lCurrNum = 0;

	lCurrNum = CUIManager::GetCurrentUIConfigurationNumber();

	if (lCurrNum == eUI_GraphMain)
	{
		CUIManager::RunUIConfiguration(eUI_DefectReview);
	}
	else
	{
		CUIManager::RunUIConfiguration(eUI_GraphMain);
	}


}



void CFormViewTop::OnBnClickedBtnIpt()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CRavidMainFrameToolBarHandler toolbar;
	toolbar.OpenImageProcessingTool();


}

LRESULT CFormViewTop::OnUmUser(WPARAM wParam, LPARAM lParam)
{
	UserCheck();
	return LRESULT();
}

void CFormViewTop::InitText()
{

	m_St_Title.SetFont(&m_fontLabel);
	m_St_Title.SetBkColor(WHITE);
	m_St_Title.SetTextColor(BLACK);
	m_St_Title.SetText(_T("SDC A6 E-I Server"));


	m_St_Version.SetFont(&m_fontData);
	m_St_Version.SetBkColor(WHITE);
	m_St_Version.SetTextColor(BLACK);
	m_St_Version.SetText(theApp.GetVerStr() /*_T("Ver : 1.0.0.1")*/);

}

void CFormViewTop::InitProgress()
{
	for (int i = 0; i < eProgressPcStatus_Count; i++)
	{
		m_ctrlProgress[i].SetRange(0, 100);
		m_ctrlProgress[i].SetBarColor(RGB(29, 219, 22));
		m_ctrlProgress[i].SetPos(0);
	}
}


void CFormViewTop::InitBtn()
{
	HICON hIcon;
	CString str;


	hIcon = AfxGetApp()->LoadIcon(IDI_ICON2);
	m_BtnStart.SetFont(&m_fontLabel);
	m_BtnStart.SetIcon(hIcon);
	m_BtnStart.SetColor(CCtrlButtonST::BTNST_COLOR_BK_OUT, WHITE, TRUE);
	m_BtnStart.SetColor(CCtrlButtonST::BTNST_COLOR_BK_IN, WHITE, TRUE);
	m_BtnStart.SetColor(CCtrlButtonST::BTNST_COLOR_FG_OUT, BLACK, TRUE);
	m_BtnStart.SetColor(CCtrlButtonST::BTNST_COLOR_FG_IN, BLACK, TRUE);

	hIcon = AfxGetApp()->LoadIcon(IDI_ICON1);
	m_BtnStop.SetFont(&m_fontLabel);
	m_BtnStop.SetIcon(hIcon);
	m_BtnStop.SetColor(CCtrlButtonST::BTNST_COLOR_BK_OUT, WHITE, TRUE);
	m_BtnStop.SetColor(CCtrlButtonST::BTNST_COLOR_BK_IN, WHITE, TRUE);
	m_BtnStop.SetColor(CCtrlButtonST::BTNST_COLOR_FG_OUT, BLACK, TRUE);
	m_BtnStop.SetColor(CCtrlButtonST::BTNST_COLOR_FG_IN, BLACK, TRUE);

	hIcon = AfxGetApp()->LoadIcon(IDI_ICON_RECIPY);
	m_BtnModel.SetFont(&m_fontLabel);
	m_BtnModel.SetIcon(hIcon);
	m_BtnModel.SetColor(CCtrlButtonST::BTNST_COLOR_BK_OUT, WHITE, TRUE);
	m_BtnModel.SetColor(CCtrlButtonST::BTNST_COLOR_BK_IN, WHITE, TRUE);
	m_BtnModel.SetColor(CCtrlButtonST::BTNST_COLOR_FG_OUT, BLACK, TRUE);
	m_BtnModel.SetColor(CCtrlButtonST::BTNST_COLOR_FG_IN, BLACK, TRUE);

	hIcon = AfxGetApp()->LoadIcon(IDI_ICON_LOGIN);
	m_BtnLogin.SetFont(&m_fontLabel);
	m_BtnLogin.SetIcon(hIcon);
	m_BtnLogin.SetColor(CCtrlButtonST::BTNST_COLOR_BK_OUT, WHITE, TRUE);
	m_BtnLogin.SetColor(CCtrlButtonST::BTNST_COLOR_BK_IN, WHITE, TRUE);
	m_BtnLogin.SetColor(CCtrlButtonST::BTNST_COLOR_FG_OUT, BLACK, TRUE);
	m_BtnLogin.SetColor(CCtrlButtonST::BTNST_COLOR_FG_IN, BLACK, TRUE);

	hIcon = AfxGetApp()->LoadIcon(IDI_ICON_MAGAZINE);
	m_BtnLog.SetFont(&m_fontLabel);
	m_BtnLog.SetIcon(hIcon);
	m_BtnLog.SetColor(CCtrlButtonST::BTNST_COLOR_BK_OUT, WHITE, TRUE);
	m_BtnLog.SetColor(CCtrlButtonST::BTNST_COLOR_BK_IN, WHITE, TRUE);
	m_BtnLog.SetColor(CCtrlButtonST::BTNST_COLOR_FG_OUT, BLACK, TRUE);
	m_BtnLog.SetColor(CCtrlButtonST::BTNST_COLOR_FG_IN, BLACK, TRUE);

	hIcon = AfxGetApp()->LoadIcon(IDI_ICON_SETTING);
	m_BtnDevice.SetFont(&m_fontLabel);
	m_BtnDevice.SetIcon(hIcon);
	m_BtnDevice.SetColor(CCtrlButtonST::BTNST_COLOR_BK_OUT, WHITE, TRUE);
	m_BtnDevice.SetColor(CCtrlButtonST::BTNST_COLOR_BK_IN, WHITE, TRUE);
	m_BtnDevice.SetColor(CCtrlButtonST::BTNST_COLOR_FG_OUT, BLACK, TRUE);
	m_BtnDevice.SetColor(CCtrlButtonST::BTNST_COLOR_FG_IN, BLACK, TRUE);

	hIcon = AfxGetApp()->LoadIcon(IDI_ICON_MAGAZINE);
	m_BtnDefectReview.SetFont(&m_fontLabel);
	m_BtnDefectReview.SetIcon(hIcon);
	m_BtnDefectReview.SetColor(CCtrlButtonST::BTNST_COLOR_BK_OUT, WHITE, TRUE);
	m_BtnDefectReview.SetColor(CCtrlButtonST::BTNST_COLOR_BK_IN, WHITE, TRUE);
	m_BtnDefectReview.SetColor(CCtrlButtonST::BTNST_COLOR_FG_OUT, BLACK, TRUE);
	m_BtnDefectReview.SetColor(CCtrlButtonST::BTNST_COLOR_FG_IN, BLACK, TRUE);


	hIcon = AfxGetApp()->LoadIcon(IDI_ICON_LOGIN);
}

void CFormViewTop::UserCheck()
{
	HICON hIcon;
	EUserType UserType = CAuthorityManager::GetCurrentUserType();
	switch (UserType)
	{
	case Ravid::Framework::EUserType_NotLoggedOn:
		hIcon = AfxGetApp()->LoadIcon(IDI_ICON_LOGIN);
		m_BtnLogin.SetIcon(hIcon);
		
		

		break;
	case Ravid::Framework::EUserType_Normal:
		hIcon = AfxGetApp()->LoadIcon(IDI_ICON_LOGIN);
		m_BtnLogin.SetIcon(hIcon);
		
		break;
	case Ravid::Framework::EUserType_PowerUser:
		hIcon = AfxGetApp()->LoadIcon(IDI_ICON_LOGIN_OP);
		m_BtnLogin.SetIcon(hIcon);
		

		break;
	case Ravid::Framework::EUserType_Administrator:
		hIcon = AfxGetApp()->LoadIcon(IDI_ICON_LOGIN_ENG);
		m_BtnLogin.SetIcon(hIcon);
		

		break;

	case Ravid::Framework::EUserType_Developer:
	case Ravid::Framework::EUserType_Root:
		hIcon = AfxGetApp()->LoadIcon(IDI_ICON_LOGIN_DEV);
		m_BtnLogin.SetIcon(hIcon);
		break;

	default:
		break;
	}
}

void CFormViewTop::SequenceCheck()
{
	CUIManager::ShowMainFrameToolBar(CUIManager::IsVisibleImageProcessingTool());
	if (m_bGIFFlag)
	{
		HICON hIcon;

		if (CSequenceManager::IsRunning())
		{
			hIcon = AfxGetApp()->LoadIcon(IDI_ICON_START);
			m_BtnStart.SetIcon(hIcon);

			hIcon = AfxGetApp()->LoadIcon(IDI_ICON1);
			m_BtnStop.SetIcon(hIcon);

			m_gif.Load(_T("res\\PROGRESS_2.gif"));
			m_gif.SetBkColor(WHITE);
			m_gif.Draw();

			m_BtnStop.SetColor(CCtrlButtonST::BTNST_COLOR_BK_OUT, WHITE, TRUE);
			m_BtnStop.SetColor(CCtrlButtonST::BTNST_COLOR_BK_IN, WHITE, TRUE);
			m_BtnStop.SetColor(CCtrlButtonST::BTNST_COLOR_FG_OUT, BLACK, TRUE);
			m_BtnStop.SetColor(CCtrlButtonST::BTNST_COLOR_FG_IN, BLACK, TRUE);

			m_BtnStart.SetColor(CCtrlButtonST::BTNST_COLOR_BK_OUT, LIME, TRUE);
			m_BtnStart.SetColor(CCtrlButtonST::BTNST_COLOR_BK_IN, LIME, TRUE);
			m_BtnStart.SetColor(CCtrlButtonST::BTNST_COLOR_FG_OUT, BLACK, TRUE);
			m_BtnStart.SetColor(CCtrlButtonST::BTNST_COLOR_FG_IN, BLACK, TRUE);

		}
		else
		{

			hIcon = AfxGetApp()->LoadIcon(IDI_ICON2);
			m_BtnStart.SetIcon(hIcon);

			hIcon = AfxGetApp()->LoadIcon(IDI_ICON_STOP);
			m_BtnStop.SetIcon(hIcon);

			m_gif.Load(_T("res\\PROGRESS_3.gif"));
			m_gif.SetBkColor(WHITE);
			m_gif.Draw();

			m_BtnStart.SetColor(CCtrlButtonST::BTNST_COLOR_BK_OUT, WHITE, TRUE);
			m_BtnStart.SetColor(CCtrlButtonST::BTNST_COLOR_BK_IN, WHITE, TRUE);
			m_BtnStart.SetColor(CCtrlButtonST::BTNST_COLOR_FG_OUT, BLACK, TRUE);
			m_BtnStart.SetColor(CCtrlButtonST::BTNST_COLOR_FG_IN, BLACK, TRUE);

			m_BtnStop.SetColor(CCtrlButtonST::BTNST_COLOR_BK_OUT, LIGHTRED, TRUE);
			m_BtnStop.SetColor(CCtrlButtonST::BTNST_COLOR_BK_IN, LIGHTRED, TRUE);
			m_BtnStop.SetColor(CCtrlButtonST::BTNST_COLOR_FG_OUT, WHITE, TRUE);
			m_BtnStop.SetColor(CCtrlButtonST::BTNST_COLOR_FG_IN, WHITE, TRUE);

		}
		m_bGIFFlag = false;
	}
}


void CFormViewTop::OnTimer(UINT_PTR nIDEvent)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.

	switch (nIDEvent)
	{
	case eTimer_Seq_Status:
		SequenceCheck();
		break;
	case eTimer_PC_Status:
		UpdatePcStatus();
		break;
	default:
		break;
	}
	CFormView::OnTimer(nIDEvent);

}


void CFormViewTop::GetProgressColor(double dblUsage, COLORREF& ForeColour, COLORREF& BkColour, COLORREF& TextForeColour, COLORREF& TextBkColour)
{
	if (dblUsage > 80)
	{
		ForeColour = RGB(255, 0, 0);
		BkColour = RGB(255, 255, 255);
		TextBkColour = RGB(255, 255, 255);
		TextForeColour = RGB(0, 0, 0);
	}
	else
	{
		ForeColour = RGB(0, 255, 0);
		BkColour = RGB(255, 255, 255);
		TextBkColour = RGB(0, 0, 0);
		TextForeColour = RGB(0, 0, 0);
	}
}

void CFormViewTop::UpdateProgress(int nID, double dblUsage, CString strHeader)
{
	CString strUsage = _T("");
	COLORREF ForeColour;
	COLORREF BkColour;
	COLORREF TextForeColour;
	COLORREF TextBkColour;

	GetProgressColor(dblUsage, ForeColour, BkColour, TextForeColour, TextBkColour);
	strUsage.Format(_T("%s : %02.1f%%"), strHeader, dblUsage);

	m_ctrlProgress[nID].SetForeColour(ForeColour);
	m_ctrlProgress[nID].SetBkColour(BkColour);
	m_ctrlProgress[nID].SetTextForeColour(TextForeColour);
	m_ctrlProgress[nID].SetTextBkColour(TextBkColour);
	m_ctrlProgress[nID].SetPos(dblUsage);
	m_ctrlProgress[nID].SetText(strUsage);
	m_ctrlProgress[nID].Invalidate();
}

void CFormViewTop::UpdatePcStatus()
{
	//MakeViewThreadDisplayer(pDisp)
	{
		double dblUsage = 0.;

		dblUsage = m_pcStats.GetCPUUsage();
		UpdateProgress(eProgressPcStatus_CPU, dblUsage, _T("CPU"));

		dblUsage = m_pcStats.GetMemoryUsage();
		UpdateProgress(eProgressPcStatus_RAM, dblUsage, _T("RAM"));

		dblUsage = m_pcStats.GetDriveUsage(_T("C:"));
		UpdateProgress(eProgressPcStatus_C, dblUsage, _T("C"));

		dblUsage = m_pcStats.GetDriveUsage(_T("D:"));
		UpdateProgress(eProgressPcStatus_D, dblUsage, _T("D"));
	};
	//AddThreadDisplayer(pDisp);
}