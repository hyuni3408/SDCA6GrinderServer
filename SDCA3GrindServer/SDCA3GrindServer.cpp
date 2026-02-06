#include "stdafx.h"
#include "SDCA3GrindServer.h"
#include "FormViewMain.h"
#include "CFormViewGraph.h"
#include "FormViewTop.h"
#include "FormViewDefectReview.h"

#include "SequenceLong.h"
#include "SequenceShort.h"

//Graph
#include "GraphView.h"



#ifdef _DEBUG
#define new DEBUG_NEW
#endif

#define WM_ON_INIT_INSTANCED	(WM_USER + 9999)
#define WM_INIT_FAIL			(WM_USER + 9998)

BEGIN_MESSAGE_MAP(CSDCA3GrindServer, CWinAppEx)
	ON_COMMAND(ID_HELP, &CWinAppEx::OnHelp)
END_MESSAGE_MAP()

CSDCA3GrindServer::CSDCA3GrindServer()
{
}

CSDCA3GrindServer theApp;

BOOL CSDCA3GrindServer::InitInstance()
{
	CWinAppEx::InitInstance();

	CMFCVisualManager::SetDefaultManager(RUNTIME_CLASS(CMFCVisualManager));
	GdiplusStartupInput gdiplusStartInput;
	GdiplusStartup(&m_gdiplusToken, &gdiplusStartInput, NULL);


	timeBeginPeriod(1);

	SetRegistryKey(_T("SDC A6 E-I Server"));
	
	

	CUIManager::AddEasyConfigurationView(RUNTIME_CLASS(CFormViewMain));
	CUIManager::AddEasyConfigurationView(RUNTIME_CLASS(GraphView));
	CUIManager::AddEasyConfigurationView(RUNTIME_CLASS(CFormViewGraph));
	CUIManager::AddEasyConfigurationView(RUNTIME_CLASS(CFormViewTop));
	CUIManager::AddEasyConfigurationView(RUNTIME_CLASS(CFormViewDefectReview));
	
	CUIManager::SetRavidTitle(_T("SDC A6 E-I Server"), true);
	CUIManager::ShowUserName(false);

	bool bSettingMode = false;
	CFrameworkManager::Begin(_T("Settings"), bSettingMode);

	if(bSettingMode)
		return TRUE;

	CUtilCommFuncFile ucff;

	ucff.MakeDirectory(DF_PATH_INFO_LOG);
	ucff.MakeDirectory(DF_PATH_ERROR_LOG);
	CLogManager::SetRootPath(DF_PATH_INFO_LOG);

	// UtilLog 객체 생성
	CUtilLog::GetInstance();


 	CEventHandlerMain* pEvent = new CEventHandlerMain;
 	if(pEvent)
 		CEventHandlerManager::AddEventHandler(pEvent);


	CSocketHandler* pSocketServer = new CSocketHandler;
	CEventHandlerManager::AddEventHandler(pSocketServer);
	pSocketServer->Initialiaze();


	CSequenceLong* pSeqLong = new CSequenceLong;
	if(pSeqLong)
		CSequenceManager::RegisterSequence(pSeqLong);

	CSequenceShort* pSeqShort = new CSequenceShort;
	if(pSeqShort)
		CSequenceManager::RegisterSequence(pSeqShort);


	std::vector<CRavidChildFrameBase*> vctChildFrame;
	CUIManager::GetAllRavidChildFrame(&vctChildFrame);

	for(auto item : vctChildFrame)
		item->EnableToolBar(false);

	
 	pEvent->InitHandler();
	

 	CUIManager::RunUIConfiguration(eUI_GraphMain);

	AfxGetApp()->m_pMainWnd->ShowWindow(SW_MAXIMIZE);

	m_NewImgPathTime.SetTime(2024, 12, 18, 13, 00, 00);

	CModelManager::OpenModelInfo(1);

	CSequenceManager::Run();

// #ifdef _DEBUG
// 	DBGINIT(NULL);
// #endif

	return true;
}

int CSDCA3GrindServer::ExitInstance()
{
	CWinAppEx::ExitInstance();
// #ifdef _DEBUG
// 	DBGCLOSE();
// #endif
	timeEndPeriod(1);

	// UtilLog 객체 생성
	CUtilLog::DestroyInstance();


	CFrameworkManager::End();

	return TRUE;


}

word CSDCA3GrindServer::GetPcTemp()
{
	int nRand = 0;
	srand(100);
	nRand = rand();
	return (word)((double)270 + ((double)nRand));
}

CEventHandlerMain * CSDCA3GrindServer::GetEvtMain()
{
	CEventHandlerMain *pEvt = dynamic_cast<CEventHandlerMain*>(CEventHandlerManager::GetEventHandler(0));
	if (!pEvt)
		pEvt = new CEventHandlerMain;

	return pEvt;
}



BOOL CSDCA3GrindServer::PreTranslateMessage(MSG* pMsg)
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
	switch(pMsg->message)
	{
	case WM_KEYDOWN:
	{
		SHORT		shift, ctrl;

		shift = GetKeyState(VK_SHIFT);
		ctrl = GetKeyState(VK_CONTROL);

		if(!((shift < 0) && (ctrl < 0)))
		{
			break;
		}
		switch(pMsg->wParam)
		{
			// DBG Window Show - [CTRL][SHIFT]-[F3]
		case VK_F3:
		{
			DBGINIT(NULL);
			return TRUE;
			break;
		}
		// DBG Window Hide - [CTRL][SHIFT]-[F4]
		case VK_F4:
		{
			DBGCLOSE();
			return TRUE;
			break;
		}
		case VK_F7:
		{
			//theApp.GetEvtMain()->SendResultData(GLASS_DATA::eInspectType::INSPECT_ALL_RESULT);
			//CRavidImage	rImg;
			////rImg.Load(_T("D:\\AAAAA.bmp"));
			//CImageViewCustom* pImgView = dynamic_cast<CImageViewCustom*>(CUIManager::FindView(typeid(CImageViewCustom), (long)0));
			//GetEvtMain()->WriteInspImageData(EInpLineCam::LEFT_VISION, pImgView->GetImageInfo());
			SErrorInfo sErrorInfo;
			sErrorInfo.eErrorPart = EErrorPart_Hardware;
			sErrorInfo.eErrorNumber = EErrorHardwareNo_05;
			GetEvtMain()->SetDeviceNumFlag(true);
			InsertAlarm(sErrorInfo);
			break;
		}
		case VK_F5:
			theApp.GetEvtMain()->WriteMelsecVisionIO(EAreaWriteB::EAreaB_Short_Ok, false);
			break;
		case VK_F6:
		{
			double PulseWidth = 0.;
			double PulseDelay = 0.;
			int    ResetValue = 0;
			PulseWidth = theApp.GetEvtMain()->GetMVSol(1)->GetSettingPulseWidth();
			PulseDelay = theApp.GetEvtMain()->GetMVSol(1)->GetSettingPulseDelay();
			ResetValue = theApp.GetEvtMain()->GetMVSol(1)->GetSettingPulseDelay();

			DBGPRINT(_T("Pulse Width : %.3f, PulseDelay : %.3f, ResetValue : %d\r\n"),
				PulseWidth, PulseDelay, ResetValue);

			break;
		}
		}
	}
	}

	return CWinAppEx::PreTranslateMessage(pMsg);
}



