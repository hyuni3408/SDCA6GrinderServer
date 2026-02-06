#include "stdafx.h"
#include "resource.h"
#include "FormViewMain.h"
#include "EventHandlerMain.h"
#include "CFormViewGraph.h"
#include "SequenceShort.h"
#include "SequenceLong.h"

IMPLEMENT_DYNCREATE(CFormViewMain, CRavidFormViewBase)

CFormViewMain::CFormViewMain()
	: CRavidFormViewBase(IDD_FORM_VIEW_MAIN)
{
	ZeroMemory(m_bClientState,sizeof(m_bClientState));

	ri.CreateImageBuffer(5120,5120,255);
	riTest.CreateImageBuffer(5120, 5120, 0);

}

CFormViewMain::~CFormViewMain()
{
	int nChekc = 0;
}

void CFormViewMain::DoDataExchange(CDataExchange* pDX)
{

	CRavidFormViewBase::DoDataExchange(pDX);
	
// 	//Control ExChange
 	DDX_Control(pDX, IDC_ST_TITLE_MODEL_INFO, m_stName[eName_Model]);
 	DDX_Control(pDX, IDC_ST_GROUP_CLIENT, m_stName[eName_NetWork_Group]);
 	DDX_Control(pDX, IDC_ST_NAME_CLIENT1_INFO, m_stName[eName_Short_Client]);
 	DDX_Control(pDX, IDC_ST_NAME_CLIENT2_INFO, m_stName[eName_Long_Client]);
 	DDX_Control(pDX, IDC_ST_GROUP_SHORT, m_stName[eName_Short_Group]);
 	DDX_Control(pDX, IDC_ST_TITLE_SHORT_GLASS_INFO, m_stName[eName_Short_GlassID]);
 	DDX_Control(pDX, IDC_ST_TITLE_SHORT_FLOW_INFO, m_stName[eName_Short_FlowID]);
 	DDX_Control(pDX, IDC_ST_TITLE_SHORT_STEP_INFO, m_stName[eName_Short_StepID]);
 	DDX_Control(pDX, IDC_ST_TITLE_SHORT_LOT_INFO, m_stName[eName_Short_LotID]);
 	DDX_Control(pDX, IDC_ST_SHORT_IO_READY, m_stName[eName_Short_Step_Read]);
 	DDX_Control(pDX, IDC_ST_SHORT_IO_MELSEC_ON, m_stName[eName_Short_Step_MelsecOn]);
 	DDX_Control(pDX, IDC_ST_SHORT_IO_SENSOR_ON, m_stName[eName_Short_Step_SenSorOn]);
 	DDX_Control(pDX, IDC_ST_SHORT_IO_GRAB_START, m_stName[eName_Short_Step_GrabStart]);
 	DDX_Control(pDX, IDC_ST_SHORT_IO_GRAB_END, m_stName[eName_Short_Step_GrabEnd]);
 	DDX_Control(pDX, IDC_ST_SHORT_IO_INSPECT_END, m_stName[eName_Short_Step_InspectEnd]);
 	DDX_Control(pDX, IDC_ST_SHORT_IO_RESULT, m_stName[eName_Short_Step_Result]);
 	DDX_Control(pDX, IDC_ST_SHORT_IO_DATA_SEND, m_stName[eName_Short_Step_SendData]);
 	DDX_Control(pDX, IDC_ST_SHORT_IO_END, m_stName[eName_Short_Step_Finish]);
 
 	DDX_Control(pDX, IDC_ST_GROUP_LONG, m_stName[eName_Long_Group]);
 	DDX_Control(pDX, IDC_ST_TITLE_LONG_GLASS_INFO, m_stName[eName_Long_GlassID]);
 	DDX_Control(pDX, IDC_ST_TITLE_LONG_FLOW_INFO, m_stName[eName_Long_FlowID]);
 	DDX_Control(pDX, IDC_ST_TITLE_LONG_STEP_INFO, m_stName[eName_Long_StepID]);
 	DDX_Control(pDX, IDC_ST_TITLE_LONG_LOT_INFO, m_stName[eName_Long_LotID]);
 	DDX_Control(pDX, IDC_ST_LONG_IO_READY, m_stName[eName_Long_Step_Read]);
 	DDX_Control(pDX, IDC_ST_LONG_IO_MELSEC_ON, m_stName[eName_Long_Step_MelsecOn]);
 	DDX_Control(pDX, IDC_ST_LONG_IO_SENSOR_ON, m_stName[eName_Long_Step_SenSorOn]);
 	DDX_Control(pDX, IDC_ST_LONG_IO_GRAB_START, m_stName[eName_Long_Step_GrabStart]);
 	DDX_Control(pDX, IDC_ST_LONG_IO_GRAB_END, m_stName[eName_Long_Step_GrabEnd]);
 	DDX_Control(pDX, IDC_ST_LONG_IO_INSPECT_END, m_stName[eName_Long_Step_InspectEnd]);
 	DDX_Control(pDX, IDC_ST_LONG_IO_RESULT, m_stName[eName_Long_Step_Result]);
 	DDX_Control(pDX, IDC_ST_LONG_IO_DATA_SEND, m_stName[eName_Long_Step_SendData]);
 	DDX_Control(pDX, IDC_ST_LONG_IO_END, m_stName[eName_Long_Step_Finish]);
 
 	DDX_Control(pDX, IDC_ST_NAME_MODEL_INFO, m_stLable[eTitle_Model]);
 	DDX_Control(pDX, IDC_ST_NAME_SHORT_GLASS_INFO, m_stLable[eTitle_Short_GlassID]);
 	DDX_Control(pDX, IDC_ST_NAME_SHORT_FLOW_INFO, m_stLable[eTitle_Short_FlowID]);
 	DDX_Control(pDX, IDC_ST_NAME_SHORT_STEP_INFO, m_stLable[eTitle_Short_StepID]);
 	DDX_Control(pDX, IDC_ST_NAME_SHORT_LOT_INFO, m_stLable[eTitle_Short_LotID]);
 	DDX_Control(pDX, IDC_ST_NAME_LONG_GLASS_INFO, m_stLable[eTitle_Long_GlassID]);
 	DDX_Control(pDX, IDC_ST_NAME_LONG_FLOW_INFO, m_stLable[eTitle_Long_FlowID]);
 	DDX_Control(pDX, IDC_ST_NAME_LONG_STEP_INFO, m_stLable[eTitle_Long_StepID]);
 	DDX_Control(pDX, IDC_ST_NAME_LONG_LOT_INFO, m_stLable[eTitle_Long_LotID]);

	//m_Btn
 	DDX_Control(pDX, IDC_BT_SHORT_LIGHT_OFF, m_Btn[eBtn_ShortLight]);
 	DDX_Control(pDX, IDC_BT_LONG_LIGHT_OFF, m_Btn[eBtn_LongLight]);
	

}

BEGIN_MESSAGE_MAP(CFormViewMain, CRavidFormViewBase)
	ON_WM_SIZE()
	ON_WM_TIMER()
	ON_WM_DESTROY()
	ON_BN_CLICKED(IDC_BT_SHORT_LIGHT_OFF, &CFormViewMain::OnBnClickedBtShortLightOff)
	ON_BN_CLICKED(IDC_BT_LONG_LIGHT_OFF2, &CFormViewMain::OnBnClickedBtLongLightOff2)
	ON_BN_CLICKED(IDC_BT_LONG_LIGHT_OFF3, &CFormViewMain::OnBnClickedBtLongLightOff3)
	ON_BN_CLICKED(IDC_BT_LONG_LIGHT_OFF5, &CFormViewMain::OnBnClickedBtLongLightOff5)
	ON_BN_CLICKED(IDC_BT_LONG_LIGHT_OFF4, &CFormViewMain::OnBnClickedBtLongLightOff4)
	ON_BN_CLICKED(IDC_BT_LONG_LIGHT_OFF8, &CFormViewMain::OnBnClickedBtLongLightOff8)
	ON_BN_CLICKED(IDC_BT_LONG_LIGHT_OFF11, &CFormViewMain::OnBnClickedBtLongLightOff11)
	ON_BN_CLICKED(IDC_BT_LONG_LIGHT_OFF9, &CFormViewMain::OnBnClickedBtLongLightOff9)
	ON_BN_CLICKED(IDC_BT_LONG_LIGHT_OFF10, &CFormViewMain::OnBnClickedBtLongLightOff10)
	ON_BN_CLICKED(IDC_BT_LONG_LIGHT_OFF12, &CFormViewMain::OnBnClickedBtLongLightOff12)
	ON_BN_CLICKED(IDC_BT_LONG_LIGHT_OFF13, &CFormViewMain::OnBnClickedBtLongLightOff13)
	ON_BN_CLICKED(IDC_BT_LONG_LIGHT_OFF7, &CFormViewMain::OnBnClickedBtLongLightOff7)
	ON_BN_CLICKED(IDC_BT_SHORT_MELSECON_TEST, &CFormViewMain::OnBnClickedBtShortMelseconTest)
	ON_BN_CLICKED(IDC_BT_SHORT_SENSORON_TEST, &CFormViewMain::OnBnClickedBtShortSensoronTest)
	ON_BN_CLICKED(IDC_BT_LONG_MELSECON_TEST, &CFormViewMain::OnBnClickedBtLongMelseconTest)
	ON_BN_CLICKED(IDC_BT_P_TEST, &CFormViewMain::OnBnClickedBtPTest)
END_MESSAGE_MAP()

#ifdef _DEBUG
void CFormViewMain::AssertValid() const
{
	CRavidFormViewBase::AssertValid();
}

#ifndef _WIN32_WCE
void CFormViewMain::Dump(CDumpContext& dc) const
{
	CRavidFormViewBase::Dump(dc);
}
#endif
#endif //_DEBUG


void CFormViewMain::OnSize(UINT nType, int cx, int cy)
{
	CFormView::OnSize(nType, cx, cy);

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
}


void CFormViewMain::OnInitialUpdate()
{

	CRavidFormViewBase::OnInitialUpdate();


	this->SetControlColor(ERavidControlColorType_Background, WHITE);

#pragma region Name

	m_stName[eName_Model].ModifyStyleEx(WS_BORDER | WS_EX_CLIENTEDGE, 0, SWP_NOSIZE | SWP_FRAMECHANGED);
	m_stName[eName_Model].SetColor(WHITE, WHITE, BLACK);
	m_stName[eName_Model].SetFont(_T("Century Gothic"), 22, FW_BOLD, CGradientStaticEx::ALIGN_LEFT);


	m_stName[eName_NetWork_Group].ModifyStyleEx(WS_BORDER | WS_EX_CLIENTEDGE, 0, SWP_NOSIZE | SWP_FRAMECHANGED);
	m_stName[eName_NetWork_Group].SetColor(WHITE, WHITE, BLACK);
	m_stName[eName_NetWork_Group].SetFont(_T("Century Gothic"), 22, FW_BOLD, CGradientStaticEx::ALIGN_LEFT);

	m_stName[eName_Short_Client].ModifyStyleEx(WS_BORDER /*| WS_EX_CLIENTEDGE*/, 0, SWP_NOSIZE | SWP_FRAMECHANGED);
	m_stName[eName_Short_Client].SetColor(WHITE, WHITE, BLACK);
	m_stName[eName_Short_Client].SetFont(_T("Century Gothic"), 17, FW_BOLD, CGradientStaticEx::ALIGN_CENTER);

	m_stName[eName_Long_Client].ModifyStyleEx(WS_BORDER /*| WS_EX_CLIENTEDGE*/, 0, SWP_NOSIZE | SWP_FRAMECHANGED);
	m_stName[eName_Long_Client].SetColor(WHITE, WHITE, BLACK);
	m_stName[eName_Long_Client].SetFont(_T("Century Gothic"), 17, FW_BOLD, CGradientStaticEx::ALIGN_CENTER);


	m_stName[eName_Short_Group].ModifyStyleEx(WS_BORDER | WS_EX_CLIENTEDGE, 0, SWP_NOSIZE | SWP_FRAMECHANGED);
	m_stName[eName_Short_Group].SetColor(WHITE, WHITE, BLACK);
	m_stName[eName_Short_Group].SetFont(_T("Century Gothic"), 22, FW_BOLD, CGradientStaticEx::ALIGN_LEFT);

	m_stName[eName_Short_GlassID].ModifyStyleEx(WS_BORDER | WS_EX_CLIENTEDGE, 0, SWP_NOSIZE | SWP_FRAMECHANGED);
	m_stName[eName_Short_GlassID].SetColor(WHITE, WHITE, BLACK);
	m_stName[eName_Short_GlassID].SetFont(_T("Century Gothic"), 17, FW_BOLD, CGradientStaticEx::ALIGN_CENTER);

	m_stName[eName_Short_FlowID].ModifyStyleEx(WS_BORDER | WS_EX_CLIENTEDGE, 0, SWP_NOSIZE | SWP_FRAMECHANGED);
	m_stName[eName_Short_FlowID].SetColor(WHITE, WHITE, BLACK);
	m_stName[eName_Short_FlowID].SetFont(_T("Century Gothic"), 17, FW_BOLD, CGradientStaticEx::ALIGN_CENTER);

	m_stName[eName_Short_StepID].ModifyStyleEx(WS_BORDER | WS_EX_CLIENTEDGE, 0, SWP_NOSIZE | SWP_FRAMECHANGED);
	m_stName[eName_Short_StepID].SetColor(WHITE, WHITE, BLACK);
	m_stName[eName_Short_StepID].SetFont(_T("Century Gothic"), 17, FW_BOLD, CGradientStaticEx::ALIGN_CENTER);

	m_stName[eName_Short_LotID].ModifyStyleEx(WS_BORDER | WS_EX_CLIENTEDGE, 0, SWP_NOSIZE | SWP_FRAMECHANGED);
	m_stName[eName_Short_LotID].SetColor(WHITE, WHITE, BLACK);
	m_stName[eName_Short_LotID].SetFont(_T("Century Gothic"), 17, FW_BOLD, CGradientStaticEx::ALIGN_CENTER);



	m_stName[eName_Short_Step_Read].ModifyStyleEx(WS_BORDER | WS_EX_CLIENTEDGE, 0, SWP_NOSIZE | SWP_FRAMECHANGED);
	m_stName[eName_Short_Step_Read].SetColor(LIGHTGRAY, LIGHTGRAY, BLACK);
	m_stName[eName_Short_Step_Read].SetFont(_T("Century Gothic"), 17, FW_BOLD, CGradientStaticEx::ALIGN_CENTER);

	m_stName[eName_Short_Step_MelsecOn].ModifyStyleEx(WS_BORDER | WS_EX_CLIENTEDGE, 0, SWP_NOSIZE | SWP_FRAMECHANGED);
	m_stName[eName_Short_Step_MelsecOn].SetColor(LIGHTGRAY, LIGHTGRAY, BLACK);
	m_stName[eName_Short_Step_MelsecOn].SetFont(_T("Century Gothic"), 17, FW_BOLD, CGradientStaticEx::ALIGN_CENTER);

	m_stName[eName_Short_Step_SenSorOn].ModifyStyleEx(WS_BORDER | WS_EX_CLIENTEDGE, 0, SWP_NOSIZE | SWP_FRAMECHANGED);
	m_stName[eName_Short_Step_SenSorOn].SetColor(LIGHTGRAY, LIGHTGRAY, BLACK);
	m_stName[eName_Short_Step_SenSorOn].SetFont(_T("Century Gothic"), 17, FW_BOLD, CGradientStaticEx::ALIGN_CENTER);

	m_stName[eName_Short_Step_GrabStart].ModifyStyleEx(WS_BORDER | WS_EX_CLIENTEDGE, 0, SWP_NOSIZE | SWP_FRAMECHANGED);
	m_stName[eName_Short_Step_GrabStart].SetColor(LIGHTGRAY, LIGHTGRAY, BLACK);
	m_stName[eName_Short_Step_GrabStart].SetFont(_T("Century Gothic"), 17, FW_BOLD, CGradientStaticEx::ALIGN_CENTER);

	m_stName[eName_Short_Step_GrabEnd].ModifyStyleEx(WS_BORDER | WS_EX_CLIENTEDGE, 0, SWP_NOSIZE | SWP_FRAMECHANGED);
	m_stName[eName_Short_Step_GrabEnd].SetColor(LIGHTGRAY, LIGHTGRAY, BLACK);
	m_stName[eName_Short_Step_GrabEnd].SetFont(_T("Century Gothic"), 17, FW_BOLD, CGradientStaticEx::ALIGN_CENTER);

	m_stName[eName_Short_Step_InspectEnd].ModifyStyleEx(WS_BORDER | WS_EX_CLIENTEDGE, 0, SWP_NOSIZE | SWP_FRAMECHANGED);
	m_stName[eName_Short_Step_InspectEnd].SetColor(LIGHTGRAY, LIGHTGRAY, BLACK);
	m_stName[eName_Short_Step_InspectEnd].SetFont(_T("Century Gothic"), 17, FW_BOLD, CGradientStaticEx::ALIGN_CENTER);

	m_stName[eName_Short_Step_Result].ModifyStyleEx(WS_BORDER | WS_EX_CLIENTEDGE, 0, SWP_NOSIZE | SWP_FRAMECHANGED);
	m_stName[eName_Short_Step_Result].SetColor(LIGHTGRAY, LIGHTGRAY, BLACK);
	m_stName[eName_Short_Step_Result].SetFont(_T("Century Gothic"), 17, FW_BOLD, CGradientStaticEx::ALIGN_CENTER);

	m_stName[eName_Short_Step_SendData].ModifyStyleEx(WS_BORDER | WS_EX_CLIENTEDGE, 0, SWP_NOSIZE | SWP_FRAMECHANGED);
	m_stName[eName_Short_Step_SendData].SetColor(LIGHTGRAY, LIGHTGRAY, BLACK);
	m_stName[eName_Short_Step_SendData].SetFont(_T("Century Gothic"), 17, FW_BOLD, CGradientStaticEx::ALIGN_CENTER);

	m_stName[eName_Short_Step_Finish].ModifyStyleEx(WS_BORDER | WS_EX_CLIENTEDGE, 0, SWP_NOSIZE | SWP_FRAMECHANGED);
	m_stName[eName_Short_Step_Finish].SetColor(LIGHTGRAY, LIGHTGRAY, BLACK);
	m_stName[eName_Short_Step_Finish].SetFont(_T("Century Gothic"), 17, FW_BOLD, CGradientStaticEx::ALIGN_CENTER);


	//////////////////////////////////////////////////////////////////////////



	m_stName[eName_Long_Group].ModifyStyleEx(WS_BORDER | WS_EX_CLIENTEDGE, 0, SWP_NOSIZE | SWP_FRAMECHANGED);
	m_stName[eName_Long_Group].SetColor(WHITE, WHITE, BLACK);
	m_stName[eName_Long_Group].SetFont(_T("Century Gothic"), 22, FW_BOLD, CGradientStaticEx::ALIGN_LEFT);

	m_stName[eName_Long_GlassID].ModifyStyleEx(WS_BORDER | WS_EX_CLIENTEDGE, 0, SWP_NOSIZE | SWP_FRAMECHANGED);
	m_stName[eName_Long_GlassID].SetColor(WHITE, WHITE, BLACK);
	m_stName[eName_Long_GlassID].SetFont(_T("Century Gothic"), 17, FW_BOLD, CGradientStaticEx::ALIGN_CENTER);

	m_stName[eName_Long_FlowID].ModifyStyleEx(WS_BORDER | WS_EX_CLIENTEDGE, 0, SWP_NOSIZE | SWP_FRAMECHANGED);
	m_stName[eName_Long_FlowID].SetColor(WHITE, WHITE, BLACK);
	m_stName[eName_Long_FlowID].SetFont(_T("Century Gothic"), 17, FW_BOLD, CGradientStaticEx::ALIGN_CENTER);

	m_stName[eName_Long_StepID].ModifyStyleEx(WS_BORDER | WS_EX_CLIENTEDGE, 0, SWP_NOSIZE | SWP_FRAMECHANGED);
	m_stName[eName_Long_StepID].SetColor(WHITE, WHITE, BLACK);
	m_stName[eName_Long_StepID].SetFont(_T("Century Gothic"), 17, FW_BOLD, CGradientStaticEx::ALIGN_CENTER);

	m_stName[eName_Long_LotID].ModifyStyleEx(WS_BORDER | WS_EX_CLIENTEDGE, 0, SWP_NOSIZE | SWP_FRAMECHANGED);
	m_stName[eName_Long_LotID].SetColor(WHITE, WHITE, BLACK);
	m_stName[eName_Long_LotID].SetFont(_T("Century Gothic"), 17, FW_BOLD, CGradientStaticEx::ALIGN_CENTER);




	m_stName[eName_Long_Step_Read].ModifyStyleEx(WS_BORDER | WS_EX_CLIENTEDGE, 0, SWP_NOSIZE | SWP_FRAMECHANGED);
	m_stName[eName_Long_Step_Read].SetColor(LIGHTGRAY, LIGHTGRAY, BLACK);
	m_stName[eName_Long_Step_Read].SetFont(_T("Century Gothic"), 17, FW_BOLD, CGradientStaticEx::ALIGN_CENTER);

	m_stName[eName_Long_Step_MelsecOn].ModifyStyleEx(WS_BORDER | WS_EX_CLIENTEDGE, 0, SWP_NOSIZE | SWP_FRAMECHANGED);
	m_stName[eName_Long_Step_MelsecOn].SetColor(LIGHTGRAY, LIGHTGRAY, BLACK);
	m_stName[eName_Long_Step_MelsecOn].SetFont(_T("Century Gothic"), 17, FW_BOLD, CGradientStaticEx::ALIGN_CENTER);

	m_stName[eName_Long_Step_SenSorOn].ModifyStyleEx(WS_BORDER | WS_EX_CLIENTEDGE, 0, SWP_NOSIZE | SWP_FRAMECHANGED);
	m_stName[eName_Long_Step_SenSorOn].SetColor(LIGHTGRAY, LIGHTGRAY, BLACK);
	m_stName[eName_Long_Step_SenSorOn].SetFont(_T("Century Gothic"), 17, FW_BOLD, CGradientStaticEx::ALIGN_CENTER);

	m_stName[eName_Long_Step_GrabStart].ModifyStyleEx(WS_BORDER | WS_EX_CLIENTEDGE, 0, SWP_NOSIZE | SWP_FRAMECHANGED);
	m_stName[eName_Long_Step_GrabStart].SetColor(LIGHTGRAY, LIGHTGRAY, BLACK);
	m_stName[eName_Long_Step_GrabStart].SetFont(_T("Century Gothic"), 17, FW_BOLD, CGradientStaticEx::ALIGN_CENTER);

	m_stName[eName_Long_Step_GrabEnd].ModifyStyleEx(WS_BORDER | WS_EX_CLIENTEDGE, 0, SWP_NOSIZE | SWP_FRAMECHANGED);
	m_stName[eName_Long_Step_GrabEnd].SetColor(LIGHTGRAY, LIGHTGRAY, BLACK);
	m_stName[eName_Long_Step_GrabEnd].SetFont(_T("Century Gothic"), 17, FW_BOLD, CGradientStaticEx::ALIGN_CENTER);

	m_stName[eName_Long_Step_InspectEnd].ModifyStyleEx(WS_BORDER | WS_EX_CLIENTEDGE, 0, SWP_NOSIZE | SWP_FRAMECHANGED);
	m_stName[eName_Long_Step_InspectEnd].SetColor(LIGHTGRAY, LIGHTGRAY, BLACK);
	m_stName[eName_Long_Step_InspectEnd].SetFont(_T("Century Gothic"), 17, FW_BOLD, CGradientStaticEx::ALIGN_CENTER);

	m_stName[eName_Long_Step_Result].ModifyStyleEx(WS_BORDER | WS_EX_CLIENTEDGE, 0, SWP_NOSIZE | SWP_FRAMECHANGED);
	m_stName[eName_Long_Step_Result].SetColor(LIGHTGRAY, LIGHTGRAY, BLACK);
	m_stName[eName_Long_Step_Result].SetFont(_T("Century Gothic"), 17, FW_BOLD, CGradientStaticEx::ALIGN_CENTER);

	m_stName[eName_Long_Step_SendData].ModifyStyleEx(WS_BORDER | WS_EX_CLIENTEDGE, 0, SWP_NOSIZE | SWP_FRAMECHANGED);
	m_stName[eName_Long_Step_SendData].SetColor(LIGHTGRAY, LIGHTGRAY, BLACK);
	m_stName[eName_Long_Step_SendData].SetFont(_T("Century Gothic"), 17, FW_BOLD, CGradientStaticEx::ALIGN_CENTER);

	m_stName[eName_Long_Step_Finish].ModifyStyleEx(WS_BORDER | WS_EX_CLIENTEDGE, 0, SWP_NOSIZE | SWP_FRAMECHANGED);
	m_stName[eName_Long_Step_Finish].SetColor(LIGHTGRAY, LIGHTGRAY, BLACK);
	m_stName[eName_Long_Step_Finish].SetFont(_T("Century Gothic"), 17, FW_BOLD, CGradientStaticEx::ALIGN_CENTER);
#pragma endregion

#pragma region Title

	m_stLable[eTitle_Model].ModifyStyleEx(WS_BORDER , 0, SWP_NOSIZE | SWP_FRAMECHANGED);
	m_stLable[eTitle_Model].SetColor(WHITE, WHITE, BLACK);
	m_stLable[eTitle_Model].SetFont(_T("Century Gothic"), 14, FW_BOLD, CGradientStaticEx::ALIGN_CENTER);


	m_stLable[eTitle_Short_GlassID].ModifyStyleEx(WS_BORDER, 0, SWP_NOSIZE | SWP_FRAMECHANGED);
	m_stLable[eTitle_Short_GlassID].SetColor(WHITE, WHITE, BLACK);
	m_stLable[eTitle_Short_GlassID].SetFont(_T("Century Gothic"), 13, FW_BOLD, CGradientStaticEx::ALIGN_CENTER);

	m_stLable[eTitle_Short_FlowID].ModifyStyleEx(WS_BORDER, 0, SWP_NOSIZE | SWP_FRAMECHANGED);
	m_stLable[eTitle_Short_FlowID].SetColor(WHITE, WHITE, BLACK);
	m_stLable[eTitle_Short_FlowID].SetFont(_T("Century Gothic"), 13, FW_BOLD, CGradientStaticEx::ALIGN_CENTER);

	m_stLable[eTitle_Short_StepID].ModifyStyleEx(WS_BORDER, 0, SWP_NOSIZE | SWP_FRAMECHANGED);
	m_stLable[eTitle_Short_StepID].SetColor(WHITE, WHITE, BLACK);
	m_stLable[eTitle_Short_StepID].SetFont(_T("Century Gothic"), 13, FW_BOLD, CGradientStaticEx::ALIGN_CENTER);

	m_stLable[eTitle_Short_LotID].ModifyStyleEx(WS_BORDER, 0, SWP_NOSIZE | SWP_FRAMECHANGED);
	m_stLable[eTitle_Short_LotID].SetColor(WHITE, WHITE, BLACK);
	m_stLable[eTitle_Short_LotID].SetFont(_T("Century Gothic"), 13, FW_BOLD, CGradientStaticEx::ALIGN_CENTER);


	m_stLable[eTitle_Long_GlassID].ModifyStyleEx(WS_BORDER, 0, SWP_NOSIZE | SWP_FRAMECHANGED);
	m_stLable[eTitle_Long_GlassID].SetColor(WHITE, WHITE, BLACK);
	m_stLable[eTitle_Long_GlassID].SetFont(_T("Century Gothic"), 13, FW_BOLD, CGradientStaticEx::ALIGN_CENTER);

	m_stLable[eTitle_Long_FlowID].ModifyStyleEx(WS_BORDER, 0, SWP_NOSIZE | SWP_FRAMECHANGED);
	m_stLable[eTitle_Long_FlowID].SetColor(WHITE, WHITE, BLACK);
	m_stLable[eTitle_Long_FlowID].SetFont(_T("Century Gothic"), 13, FW_BOLD, CGradientStaticEx::ALIGN_CENTER);

	m_stLable[eTitle_Long_StepID].ModifyStyleEx(WS_BORDER, 0, SWP_NOSIZE | SWP_FRAMECHANGED);
	m_stLable[eTitle_Long_StepID].SetColor(WHITE, WHITE, BLACK);
	m_stLable[eTitle_Long_StepID].SetFont(_T("Century Gothic"), 13, FW_BOLD, CGradientStaticEx::ALIGN_CENTER);

	m_stLable[eTitle_Long_LotID].ModifyStyleEx(WS_BORDER, 0, SWP_NOSIZE | SWP_FRAMECHANGED);
	m_stLable[eTitle_Long_LotID].SetColor(WHITE, WHITE, BLACK);
	m_stLable[eTitle_Long_LotID].SetFont(_T("Century Gothic"), 13, FW_BOLD, CGradientStaticEx::ALIGN_CENTER);

#pragma  endregion

#pragma  region Btn

	m_Btn[eBtn_ShortLight].SetFlat(TRUE, FALSE);
	m_Btn[eBtn_ShortLight].SetFont(_T("Century Gothic"), 18, FW_BOLD);
	m_Btn[eBtn_ShortLight].SetTextAlign(DT_CENTER);
	m_Btn[eBtn_ShortLight].SetFgColor(WHITE, WHITE, WHITE);
 	m_Btn[eBtn_ShortLight].SetBkColor(Pink, RED, LIGHTRED);
 	m_Btn[eBtn_ShortLight].SetFlatBorderColor(LIGHTGRAY, BLACK, LIGHTGRAY);


	m_Btn[eBtn_LongLight].SetFlat(TRUE, FALSE);
	m_Btn[eBtn_LongLight].SetFont(_T("Century Gothic"), 18, FW_BOLD);
	m_Btn[eBtn_LongLight].SetTextAlign(DT_CENTER);
	m_Btn[eBtn_LongLight].SetFgColor(WHITE, WHITE, WHITE);
	m_Btn[eBtn_LongLight].SetBkColor(Pink, RED, LIGHTRED);
 	m_Btn[eBtn_LongLight].SetFlatBorderColor(LIGHTGRAY, BLACK, LIGHTGRAY);
	
#pragma  endregion


	SetTimer(0,1000,nullptr);


	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
}


void CFormViewMain::OnTimer(UINT_PTR nIDEvent)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	switch(nIDEvent)
	{
	case 0:
		SetNetWorkState();
		SetState();
		break;
	default:
		break;
	}
}


void CFormViewMain::OnDestroy()
{
	CRavidFormViewBase::OnDestroy();
	KillTimer(0);
	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
}

void CFormViewMain::SetNetWorkState()
{
	CEventHandlerMain* pEvt = dynamic_cast<CEventHandlerMain*>((CRavidObject*)CEventHandlerManager::GetEventHandler(0));

	if (!pEvt)
		return;


	for (int i = 0; i < (int)eSlaveInfo::eSocketSlaveCount; ++i)
	{
		m_csClientState.Lock();

		COLORREF crLT = pEvt->GetSocketState(i) ? LIME : LIGHTRED;
		COLORREF crRT = pEvt->GetSocketState(i) ? LIME : LIGHTRED;
		m_stName[eName_Short_Client + i].SetColor(crLT,crRT,BLACK);
		m_stName[eName_Short_Client + i].Invalidate();

		m_csClientState.Unlock();
	}
}

void CFormViewMain::SetState()
{

// 	m_csClientSeqState.Lock();
// 	for(int i = 0; i < (int)eSlaveInfo::eSocketSlaveCount; ++i)
// 	{
// 		eSeqStep eState = GetClientSeqState(i);
// 		
// 		switch(eState)
// 		{
// 		case eSeqStep::eSeqStep_UnKnown:
// 			m_stName[i == (int)eSlaveInfo::eSocketSlave_Short ? eName_Short_Step_Read : eName_Long_Step_Read].SetColor(LIGHTGRAY, LIGHTGRAY, BLACK);
// 			m_stName[i == (int)eSlaveInfo::eSocketSlave_Short ? eName_Short_Step_MelsecOn : eName_Long_Step_MelsecOn].SetColor(LIGHTGRAY, LIGHTGRAY, BLACK);
// 			m_stName[i == (int)eSlaveInfo::eSocketSlave_Short ? eName_Short_Step_SenSorOn : eName_Long_Step_SenSorOn].SetColor(LIGHTGRAY, LIGHTGRAY, BLACK);
// 			m_stName[i == (int)eSlaveInfo::eSocketSlave_Short ? eName_Short_Step_GrabStart : eName_Long_Step_GrabStart].SetColor(LIGHTGRAY, LIGHTGRAY, BLACK);
// 			m_stName[i == (int)eSlaveInfo::eSocketSlave_Short ? eName_Short_Step_GrabEnd : eName_Long_Step_GrabEnd].SetColor(LIGHTGRAY, LIGHTGRAY, BLACK);
// 			m_stName[i == (int)eSlaveInfo::eSocketSlave_Short ? eName_Short_Step_InspectEnd : eName_Long_Step_InspectEnd].SetColor(LIGHTGRAY, LIGHTGRAY, BLACK);
// 			m_stName[i == (int)eSlaveInfo::eSocketSlave_Short ? eName_Short_Step_Result : eName_Long_Step_Result].SetColor(LIGHTGRAY, LIGHTGRAY, BLACK);
// 			m_stName[i == (int)eSlaveInfo::eSocketSlave_Short ? eName_Short_Step_SendData : eName_Long_Step_SendData].SetColor(LIGHTGRAY, LIGHTGRAY, BLACK);
// 			m_stName[i == (int)eSlaveInfo::eSocketSlave_Short ? eName_Short_Step_Finish : eName_Long_Step_Finish].SetColor(LIGHTGRAY, LIGHTGRAY, BLACK);
// 			//Invalidate(FALSE);
// 			break;
// 		case eSeqStep::eSeqStep_Ready:
// 			m_stName[i == (int)eSlaveInfo::eSocketSlave_Short ? eName_Short_Step_Read : eName_Long_Step_Read].SetColor(LIGHTGRAY, LIGHTGRAY, BLACK);
// 			m_stName[i == (int)eSlaveInfo::eSocketSlave_Short ? eName_Short_Step_Read : eName_Long_Step_Read].Invalidate();
// 			break;
// 
// 		case eSeqStep::eSeqStep_MelSecOn:
// 			m_stName[i == (int)eSlaveInfo::eSocketSlave_Short ? eName_Short_Step_MelsecOn : eName_Long_Step_MelsecOn].SetColor(LIME, LIME, BLACK);
// 			m_stName[i == (int)eSlaveInfo::eSocketSlave_Short ? eName_Short_Step_MelsecOn : eName_Long_Step_MelsecOn].Invalidate();
// 			break;
// 
// 		case eSeqStep::eSeqStep_SensorOn:
// 			m_stName[i == (int)eSlaveInfo::eSocketSlave_Short ? eName_Short_Step_SenSorOn : eName_Long_Step_SenSorOn].SetColor(LIME, LIME, BLACK);
// 			m_stName[i == (int)eSlaveInfo::eSocketSlave_Short ? eName_Short_Step_SenSorOn : eName_Long_Step_SenSorOn].Invalidate();
// 			break;
// 
// 		case eSeqStep::eSeqStep_GrabStart:
// 			m_stName[i == (int)eSlaveInfo::eSocketSlave_Short ? eName_Short_Step_GrabStart : eName_Long_Step_GrabStart].SetColor(LIME, LIME, BLACK);
// 			m_stName[i == (int)eSlaveInfo::eSocketSlave_Short ? eName_Short_Step_GrabStart : eName_Long_Step_GrabStart].Invalidate();
// 			break;
// 
// 		case eSeqStep::eSeqStep_GrabEnd:
// 			m_stName[i == (int)eSlaveInfo::eSocketSlave_Short ? eName_Short_Step_GrabEnd : eName_Long_Step_GrabEnd].SetColor(LIME, LIME, BLACK);
// 			m_stName[i == (int)eSlaveInfo::eSocketSlave_Short ? eName_Short_Step_GrabEnd : eName_Long_Step_GrabEnd].Invalidate();
// 			break;
// 
// 		case eSeqStep::eSeqStep_InspectEnd:
// 			m_stName[i == (int)eSlaveInfo::eSocketSlave_Short ? eName_Short_Step_InspectEnd : eName_Long_Step_InspectEnd].SetColor(LIME, LIME, BLACK);
// 			m_stName[i == (int)eSlaveInfo::eSocketSlave_Short ? eName_Short_Step_InspectEnd : eName_Long_Step_InspectEnd].Invalidate();
// 			break;
// 
// 		case eSeqStep::eSeqStep_Result:
// 			m_stName[i == (int)eSlaveInfo::eSocketSlave_Short ? eName_Short_Step_Result : eName_Long_Step_Result].SetColor(LIME, LIME, BLACK);
// 			m_stName[i == (int)eSlaveInfo::eSocketSlave_Short ? eName_Short_Step_Result : eName_Long_Step_Result].Invalidate();
// 			break;
// 
// 		case eSeqStep::eSeqStep_SendData:
// 			m_stName[i == (int)eSlaveInfo::eSocketSlave_Short ? eName_Short_Step_SendData : eName_Long_Step_SendData].SetColor(LIME, LIME, BLACK);
// 			m_stName[i == (int)eSlaveInfo::eSocketSlave_Short ? eName_Short_Step_SendData : eName_Long_Step_SendData].Invalidate();
// 			break;
// 
// 		case eSeqStep::eSeqStep_End:
// 			m_stName[i == (int)eSlaveInfo::eSocketSlave_Short ? eName_Short_Step_Finish : eName_Long_Step_Finish].SetColor(LIME, LIME, BLACK);
// 			m_stName[i == (int)eSlaveInfo::eSocketSlave_Short ? eName_Short_Step_Finish : eName_Long_Step_Finish].Invalidate();
// 			break;
// 		
// 		default:
// 			break;
// 		}
// 		
// 	}
// 	m_csClientSeqState.Unlock();
}


void CFormViewMain::OnBnClickedBtShortLightOff()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다
	
}


void CFormViewMain::OnBnClickedBtLongLightOff2()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	

	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다
// 	CSocketHandler* pHandler = dynamic_cast<CSocketHandler*>(CEventHandlerManager::GetEventHandler(1));
// 	if(!pHandler)
// 		return;
// 
// 	sPacketData *pRet;
// 	//pRet = pHandler->PopPacketData(sPacketData::ePacketDataHeadType::eImage_Type);
// 
// 	if(pRet)
// 	{
// 		if(pRet->eHeadType == sPacketData::ePacketDataHeadType::eImage_Type)
// 		{
// 				
// 			CRavidImage ri;
// 			ri.CreateImageBuffer(pRet->ImgData.nSizeX, pRet->ImgData.nSizeY, 0);
// 			memcpy(ri.GetBuffer(), pRet->ImgData.pBuffer, pRet->ImgData.nSizeX * pRet->ImgData.nSizeY);
// 			ri.Save(_T("F:\\popPacket.bmp"));
// 
// 
// 			delete pRet->ImgData.pBuffer;
// 			pRet->ImgData.pBuffer = nullptr;
// 
// 		}
// 
// 	}

	CEventHandlerMain* pEvt = dynamic_cast<CEventHandlerMain*>((CRavidObject*)CEventHandlerManager::GetEventHandler(0));

	if(!pEvt)
		return;

	CSocketHandler* pSocketEvt = dynamic_cast<CSocketHandler*>(CEventHandlerManager::GetEventHandler((int)eHandler::eHandler_Socket));
	if (!pSocketEvt)
		return;


	GLASS_DATA nData;
	nData.Clear();
	nData = pSocketEvt->ReadInspectResultData(1);
	//jelee
	// 
// 
	//pEvt->GetSocketMgr()->WriteInterface(EInterface::EInterface_Start,true,0);
	if (nData.eChannel == (GLASS_DATA::ePacketClinetType::eClient_Long))
		theApp.GetEvtMain()->WriteMelsecLongData(nData);
}


void CFormViewMain::OnBnClickedBtLongLightOff3()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	
	CEventHandlerMain* pEvt = dynamic_cast<CEventHandlerMain*>((CRavidObject*)CEventHandlerManager::GetEventHandler(0));

	if(!pEvt)
		return;


	CSocketHandler* pSocketEvt = dynamic_cast<CSocketHandler*>(CEventHandlerManager::GetEventHandler((int)eHandler::eHandler_Socket));
	if (!pSocketEvt)
		return;


	GLASS_DATA nData;
	nData.Clear();
	nData = pSocketEvt->ReadInspectResultData(0);
//
	//pEvt->GetSocketMgr()->WriteInterface(EInterface::EInterface_GrabStart, true,0);
}


void CFormViewMain::OnBnClickedBtLongLightOff5() // Step
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.

	CEventHandlerMain* pEvt = dynamic_cast<CEventHandlerMain*>((CRavidObject*)CEventHandlerManager::GetEventHandler(0));

	if(!pEvt)
		return;

	CSocketHandler* pSocketEvt = dynamic_cast<CSocketHandler*>(CEventHandlerManager::GetEventHandler((int)eHandler::eHandler_Socket));
	if (!pSocketEvt)
		return;


	CString strGlass, strFlow, strStep, strLot, strKind,strPPID = _T("");
	short nThickness = 0;
	pEvt->ReadGlassID(eSlaveInfo::eSocketSlave_Long, &strGlass);

	pEvt->ReadFlowID(eSlaveInfo::eSocketSlave_Long, &strFlow);

	pEvt->ReadStepID(eSlaveInfo::eSocketSlave_Long, &strStep);

	pEvt->ReadLotID(eSlaveInfo::eSocketSlave_Long, &strLot);

	pEvt->ReadProductKind(eSlaveInfo::eSocketSlave_Long, &strKind);

	pEvt->ReadTickness(eSlaveInfo::eSocketSlave_Long, &nThickness);

	pEvt->ReadPPid(eSlaveInfo::eSocketSlave_Long, &strPPID);


	pSocketEvt->WriteInterface(EInterface::EInterface_Start, true, (int)EChannel_SOCKET::EChannel_Long,
		strFlow, strStep, 
		strLot, strGlass, 
		strKind, strPPID, (int)nThickness);

// 	if (pEvt->pSocketServer)
// 	{
// 		sPacketData *pRet;
// 		pRet = new sPacketData;
// 		pRet->eHeadType = sPacketData::ePacketDataHeadType::eSequence_Type;
// 		pRet->eStepType = sPacketData::ePacketDataSequenceType::eSubData;
// 
// 		if(pRet)
// 			pEvt->pSocketServer->SendPacketData(eSlaveInfo::eSocketSlave_Short, pRet);
// 
// 		delete pRet;
// 		pRet = nullptr;
// 	}

	
}


void CFormViewMain::OnBnClickedBtLongLightOff4()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.

	
//	sPacketData *pRet;
// 	pRet = pHandler->PopPacketData(sPacketData::ePacketDataHeadType::eResult_Type);
// 
// 	if(pRet)
// 	{
// 		if(pRet->eHeadType == sPacketData::ePacketDataHeadType::eResult_Type)
// 		{
// 			int nCehck = 0;
// 
// 		}
// 
// 	}

	CSocketHandler* pSocketEvt = dynamic_cast<CSocketHandler*>(CEventHandlerManager::GetEventHandler((int)eHandler::eHandler_Socket));
	if (!pSocketEvt)
		return;


	GLASS_DATA nData;
	nData.Clear();

	nData = pSocketEvt->ReadInspectResultData(0);

	if(nData.eChannel == (GLASS_DATA::ePacketClinetType::eClient_Short))
		theApp.GetEvtMain()->WriteMelsecShortData(nData);
}


void CFormViewMain::OnBnClickedBtLongLightOff8()		//open Mvsol
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.

	CEventHandlerMain* pEvt = dynamic_cast<CEventHandlerMain*>((CRavidObject*)CEventHandlerManager::GetEventHandler(0));

	for(int nTrigger = 0; nTrigger < (int)TRIGGER::TRIGGER_COUNT; ++nTrigger)
	{
		std::string strData;
		switch(nTrigger)
		{
		case (int)TRIGGER::TRIGGER_LONG:
			strData = "COM2";

			break;
		case (int)TRIGGER::TRIGGER_SHORT:
			strData = "COM1";

			break;
		default:
			break;
		}
		pEvt->MVSolOpen(nTrigger, strData);
	}

// 	CString strFlowID = _T("");
// 	CString strStepID = _T("");
// 	CString strLotID = _T("");
// 	CString strGlassID = _T("");
// 	CString strProduct = _T("");
// 	CString strPPID = _T("");
// 	CSocketHandler* pSocketEvt = dynamic_cast<CSocketHandler*>(CEventHandlerManager::GetEventHandler((int)eHandler::eHandler_Socket));
// 	if (!pSocketEvt)
// 		return;
// 
// 
// 	
// 	
// 	pEvt->ReadFlowID(eSlaveInfo::eSocketSlave_Long, &strFlowID);
// 
//  	pEvt->ReadStepID(eSlaveInfo::eSocketSlave_Long, &strStepID);
//  
//  	pEvt->ReadLotID(eSlaveInfo::eSocketSlave_Long, &strLotID);
//  
//  	pEvt->ReadGlassID(eSlaveInfo::eSocketSlave_Long, &strGlassID);
//  
//  	pEvt->ReadProductKind(eSlaveInfo::eSocketSlave_Long, &strProduct);
// 
// 	short nData = 0;
// 	
// 	pEvt->ReadTickness(eSlaveInfo::eSocketSlave_Long, &nData);
// 
// 	pEvt->ReadPPid(eSlaveInfo::eSocketSlave_Long, &strPPID);
// 
// 
// 	pSocketEvt->WriteInterface(EInterface::EInterface_Start, true, (int)EChannel_SOCKET::EChannel_Long, strFlowID,
// 		strStepID, strLotID,
// 		strGlassID, strProduct,
// 		strPPID, 0);
// 
// 	int nChekc = 0;

}

void CFormViewMain::OnBnClickedBtLongLightOff9()//Terminate Mvsol
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CEventHandlerMain* pEvt = dynamic_cast<CEventHandlerMain*>((CRavidObject*)CEventHandlerManager::GetEventHandler(0));
	pEvt->MVSolTerminate(0);
	pEvt->MVSolTerminate(1);

}

void CFormViewMain::OnBnClickedBtLongLightOff10()//SetEncoder Mvsol
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CEventHandlerMain* pEvt = dynamic_cast<CEventHandlerMain*>((CRavidObject*)CEventHandlerManager::GetEventHandler(0));

	pEvt->SetMVSolTrigger(0, 0, EPacketDir_Send_Foward);
	pEvt->SetMVSolTrigger(1, 0, EPacketDir_Send_Foward);
}


void CFormViewMain::OnBnClickedBtLongLightOff11()	//Dirction Reverse
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.

	CEventHandlerMain* pEvt = dynamic_cast<CEventHandlerMain*>((CRavidObject*)CEventHandlerManager::GetEventHandler(0));

	
	pEvt->SetMVSolTrigger(0, 0, EPacketDir_Send_Foward_Ack);
	pEvt->SetMVSolTrigger(1, 0, EPacketDir_Send_Foward_Ack);


}






void CFormViewMain::OnBnClickedBtLongLightOff12()//Dirction Normal
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CEventHandlerMain* pEvt = dynamic_cast<CEventHandlerMain*>((CRavidObject*)CEventHandlerManager::GetEventHandler(0));


	//pEvt->GetSocketMgr()->WriteInterface(EInterface::EInterface_Start,true,1);
	//pEvt->GetSocket(0)->WriteInterface(EInterface::EInterface_Start, true, 1);

}

void CFormViewMain::OnBnClickedBtLongLightOff13()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CEventHandlerMain* pEvt = dynamic_cast<CEventHandlerMain*>((CRavidObject*)CEventHandlerManager::GetEventHandler(0));


	//pEvt->GetSocketMgr()->WriteInterface(EInterface::EInterface_GrabStart,true,0);
}


void CFormViewMain::OnBnClickedBtLongLightOff7()  //Melsec
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.

	//CEventHandlerMain* pEvt = dynamic_cast<CEventHandlerMain*>((CRavidObject*)CEventHandlerManager::GetEventHandler(0));

	//pEvt->WriteMelsecVisionIO(EAreaB_PLC_Data8, true);

	//pEvt->WriteMelsecVisionData(EAreaW_PLC_Data8, 1);



	//STARTUPINFO start;
	//memset(&start, 0, sizeof(STARTUPINFO));
	//start.cb = sizeof(start);
	//start.wShowWindow = SW_SHOWNORMAL;


	//if (CreateProcess(_T("C:\Windows\\system32\\mstsc.exe"), NULL, NULL, NULL, false, 0, NULL, NULL, &start, &pinfo))
	//{
	//	int n = 0;
	//}
	//else
	//{
	//	int nData = 0;
	//}
	
// 

// 	CEventHandlerMain* pEvt = dynamic_cast<CEventHandlerMain*>((CRavidObject*)CEventHandlerManager::GetEventHandler(0));
// 
// 	if(!pEvt)
// 		return;
// 
// 	CSocketHandler* pSocketEvt = dynamic_cast<CSocketHandler*>(CEventHandlerManager::GetEventHandler((int)eHandler::eHandler_Socket));
// 	if (!pSocketEvt)
// 		return;
// 
// 	GLASS_DATA eGalssData;
// 	eGalssData.Clear();
// 	eGalssData = pSocketEvt->ReadInspectResultData(1);
// 
// 	if (eGalssData.eChannel == GLASS_DATA::ePacketClinetType::eClient_Long)
// 	{
// 		short dblCcutLengthLX = 0.f;
// 		short dblCcutLengthLY = 0.f;
// 		short dblCcutLengthRX = 0.f;
// 		short dblCcutLengthRY = 0.f;
// 
// 		dblCcutLengthLX = (short)(eGalssData.m_sCrack_Data[0].m_dblCcutLengthLX * 1000);
// 		dblCcutLengthLY = (short)(eGalssData.m_sCrack_Data[0].m_dblCcutLengthLY * 1000);
// 		dblCcutLengthRX = (short)(eGalssData.m_sCrack_Data[1].m_dblCcutLengthRX * 1000);
// 		dblCcutLengthRY = (short)(eGalssData.m_sCrack_Data[1].m_dblCcutLengthRY * 1000);
// 
// 		pEvt->WriteResultData(EAreaWriteW::EAreaW_Long_CCutLenght_Left_X, &dblCcutLengthLX, 1);
// 		pEvt->WriteResultData(EAreaWriteW::EAreaW_Long_CCutLenght_Left_Y,  &dblCcutLengthLY, 1);
// 		pEvt->WriteResultData(EAreaWriteW::EAreaW_Long_CCutLenght_Right_X, &dblCcutLengthRX , 1);
// 		pEvt->WriteResultData(EAreaWriteW::EAreaW_Long_CCutLenght_Right_Y, &dblCcutLengthRY , 1);
// 	}
// 	int nCehck = 0;
	//CSocketHandler* mm = pEvt->GetSocketMgr();
	//pEvt->GetSocketMgr()->WriteInterface(EInterface::EInterface_Start, true, (int)EChannel_SOCKET::EChannel_Long);
	//pEvt->GetSocketMgr()->WriteInterface(EInterface::EInterface_Start,true,(int)EChannel_SOCKET::EChannel_Short);

	//pEvt->GetSocketMgr()->WriteInterface(EInterface::EInterface_Start, true, 1);

// 	if (pEvt->GetSocket())
// 	{
// 		sPacketData *pRet;
// 		pRet = new sPacketData;
// 		pRet->eChannel = sPacketData::ePacketClinetType::eClient_Short;
// 		pRet->eHeadType = sPacketData::ePacketDataHeadType::eSequence_Type;
// 		pRet->eStepType = sPacketData::ePacketDataSequenceType::eSubNgImage;
// 
// 		if(pRet)
// 			pEvt->GetSocket()->SendPacketData(eSlaveInfo::eSocketSlave_Short, pRet);
// 
// 		delete pRet;
// 		pRet = nullptr;
// 	}

	//pEvt->AllClearMVSolTrigger();
	
	
}

void CFormViewMain::SetLableColorTest(int nIndex)
{

	COLORREF testColor = YELLOW;//bFlag ? YELLOW : GRAY;

	m_stName[eName_Short_Step_Read + nIndex].SetColor(testColor,testColor,BLACK);
	m_stName[eName_Short_Step_Read + nIndex].Invalidate();	



// 	DDX_Control(pDX, IDC_ST_LONG_IO_READY, m_stName[eName_Long_Step_Read]);
// 	DDX_Control(pDX, IDC_ST_LONG_IO_MELSEC_ON, m_stName[eName_Long_Step_MelsecOn]);
// 	DDX_Control(pDX, IDC_ST_LONG_IO_SENSOR_ON, m_stName[eName_Long_Step_SenSorOn]);
// 	DDX_Control(pDX, IDC_ST_LONG_IO_GRAB_START, m_stName[eName_Long_Step_GrabStart]);
// 	DDX_Control(pDX, IDC_ST_LONG_IO_GRAB_END, m_stName[eName_Long_Step_GrabEnd]);
// 	DDX_Control(pDX, IDC_ST_LONG_IO_INSPECT_END, m_stName[eName_Long_Step_InspectEnd]);
// 	DDX_Control(pDX, IDC_ST_LONG_IO_RESULT, m_stName[eName_Long_Step_Result]);
// 	DDX_Control(pDX, IDC_ST_LONG_IO_DATA_SEND, m_stName[eName_Long_Step_SendData]);
// 	DDX_Control(pDX, IDC_ST_LONG_IO_END, m_stName[eName_Long_Step_Finish]);


}

void CFormViewMain::SetLableColorTest2(int nIndex)
{
	COLORREF testColor = YELLOW;//bFlag ? YELLOW : GRAY;

	m_stName[eName_Long_Step_Read + nIndex].SetColor(testColor, testColor, BLACK);
	m_stName[eName_Long_Step_Read + nIndex].Invalidate();

}

void CFormViewMain::ClearLableColorTest()
{

	m_stName[eName_Short_Step_Read].SetColor(GRAY, GRAY, BLACK);
	m_stName[eName_Short_Step_Read].Invalidate();

	m_stName[eName_Short_Step_MelsecOn].SetColor(GRAY, GRAY, BLACK);;
	m_stName[eName_Short_Step_MelsecOn].Invalidate();

	m_stName[eName_Short_Step_SenSorOn].SetColor(GRAY, GRAY, BLACK);;
	m_stName[eName_Short_Step_SenSorOn].Invalidate();

	m_stName[eName_Short_Step_GrabStart].SetColor(GRAY, GRAY, BLACK);;
	m_stName[eName_Short_Step_GrabStart].Invalidate();

	m_stName[eName_Short_Step_GrabEnd].SetColor(GRAY, GRAY, BLACK);;
	m_stName[eName_Short_Step_GrabEnd].Invalidate();

	m_stName[eName_Short_Step_InspectEnd].SetColor(GRAY, GRAY, BLACK);;
	m_stName[eName_Short_Step_InspectEnd].Invalidate();

	m_stName[eName_Short_Step_Result].SetColor(GRAY, GRAY, BLACK);;
	m_stName[eName_Short_Step_Result].Invalidate();

	m_stName[eName_Short_Step_SendData].SetColor(GRAY, GRAY, BLACK);;
	m_stName[eName_Short_Step_SendData].Invalidate();

	m_stName[eName_Short_Step_Finish].SetColor(GRAY, GRAY, BLACK);;
	m_stName[eName_Short_Step_Finish].Invalidate();
}

void CFormViewMain::ClearLableColorTest2()
{
	m_stName[eName_Long_Step_Read].SetColor(GRAY, GRAY, BLACK);
	m_stName[eName_Long_Step_Read].Invalidate();
	m_stName[eName_Long_Step_MelsecOn].SetColor(GRAY, GRAY, BLACK);;
	m_stName[eName_Long_Step_MelsecOn].Invalidate();
	m_stName[eName_Long_Step_SenSorOn].SetColor(GRAY, GRAY, BLACK);;
	m_stName[eName_Long_Step_SenSorOn].Invalidate();
	m_stName[eName_Long_Step_GrabStart].SetColor(GRAY, GRAY, BLACK);;
	m_stName[eName_Long_Step_GrabStart].Invalidate();
	m_stName[eName_Long_Step_GrabEnd].SetColor(GRAY, GRAY, BLACK);;
	m_stName[eName_Long_Step_GrabEnd].Invalidate();
	m_stName[eName_Long_Step_InspectEnd].SetColor(GRAY, GRAY, BLACK);;
	m_stName[eName_Long_Step_InspectEnd].Invalidate();
	m_stName[eName_Long_Step_Result].SetColor(GRAY, GRAY, BLACK);;
	m_stName[eName_Long_Step_Result].Invalidate();
	m_stName[eName_Long_Step_SendData].SetColor(GRAY, GRAY, BLACK);;
	m_stName[eName_Long_Step_SendData].Invalidate();
	m_stName[eName_Long_Step_Finish].SetColor(GRAY, GRAY, BLACK);;
	m_stName[eName_Long_Step_Finish].Invalidate();
}


void CFormViewMain::OnBnClickedBtShortMelseconTest()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CEventHandlerMain* pEvt = dynamic_cast<CEventHandlerMain*>((CRavidObject*)CEventHandlerManager::GetEventHandler(0));

	if(!pEvt)
		return;

	pEvt->SetShortMelsec(true);
}


void CFormViewMain::OnBnClickedBtShortSensoronTest()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CEventHandlerMain* pEvt = dynamic_cast<CEventHandlerMain*>((CRavidObject*)CEventHandlerManager::GetEventHandler(0));

	if(!pEvt)
		return;
	pEvt->SetShortSensor(true);
}


void CFormViewMain::OnBnClickedBtLongMelseconTest()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CEventHandlerMain* pEvt = dynamic_cast<CEventHandlerMain*>((CRavidObject*)CEventHandlerManager::GetEventHandler(0));

// 	if(!pEvt)
// 		return;
// 	pEvt->SetLongMelsec(true);


	CString strGlass, strFlow, strStep, strLot = _T("");
	pEvt->ReadGlassID(eSlaveInfo::eSocketSlave_Long, &strGlass);

	return;
	HANDLE hSerial = CreateFile(_T("COM3"), GENERIC_READ | GENERIC_WRITE, 0, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);

	if(hSerial == INVALID_HANDLE_VALUE)
	{
		std::cerr << "Failed to open serial port." << std::endl;
		return;
	}

	// 시리얼 포트 설정
	DCB dcbSerialParams = { 0 };
	dcbSerialParams.DCBlength = sizeof(dcbSerialParams);

	if(!GetCommState(hSerial, &dcbSerialParams))
	{
		std::cerr << "Error in GetCommState." << std::endl;
		CloseHandle(hSerial);
		return;
	}

	// RTS와 DTR 제어 (예: RTS와 DTR을 설정)
	dcbSerialParams.fRtsControl = RTS_CONTROL_ENABLE; // RTS 설정
	dcbSerialParams.fDtrControl = DTR_CONTROL_ENABLE; // DTR 설정

	if(!SetCommState(hSerial, &dcbSerialParams))
	{
		std::cerr << "Error in SetCommState." << std::endl;
		CloseHandle(hSerial);
		return;
	}



	const char* dataToSend = "0x03";
	DWORD bytesWritten;

	if(!WriteFile(hSerial, dataToSend, strlen(dataToSend), &bytesWritten, NULL))
	{
		std::cerr << "Error in WriteFile." << std::endl;
	}
	else
	{
		std::cout << "Successfully sent " << bytesWritten << " bytes." << std::endl;
	}

	// 포트 닫기

	const int bufferSize = 100;
	char buffer[bufferSize];
	DWORD bytesRead;

	if(ReadFile(hSerial, buffer, bufferSize - 1, &bytesRead, NULL))
	{
		buffer[bytesRead] = '\0'; // Null-terminate the received data
		std::cout << "Received data: " << buffer << std::endl;
	}
	else
	{
		std::cerr << "Error in ReadFile." << std::endl;
	}

	// 포트 닫기
	CloseHandle(hSerial);

	return ;



}

void CFormViewMain::SetGlassData(int nIndex, CString strGlassID, CString strFlowID, CString strStepID, CString strLotID)
{

	switch (nIndex)
	{
	case 0:
		m_stLable[eTitle_Short_GlassID].SetWindowText(strGlassID);
		m_stLable[eTitle_Short_GlassID].Invalidate();
		m_stLable[eTitle_Short_FlowID].SetWindowText(strFlowID);
		m_stLable[eTitle_Short_FlowID].Invalidate();
		m_stLable[eTitle_Short_StepID].SetWindowText(strStepID);
		m_stLable[eTitle_Short_StepID].Invalidate();
		m_stLable[eTitle_Short_LotID].SetWindowText(strLotID);
		m_stLable[eTitle_Short_LotID].Invalidate();
		break;
	case 1:

		m_stLable[eTitle_Long_GlassID].SetWindowText(strGlassID);
		m_stLable[eTitle_Long_GlassID].Invalidate();
		m_stLable[eTitle_Long_FlowID].SetWindowText(strFlowID);
		m_stLable[eTitle_Long_FlowID].Invalidate();
		m_stLable[eTitle_Long_StepID].SetWindowText(strStepID);
		m_stLable[eTitle_Long_StepID].Invalidate();
		m_stLable[eTitle_Long_LotID].SetWindowText(strLotID);
		m_stLable[eTitle_Long_LotID].Invalidate();
		break;

	default:
		break;
	}
}


void CFormViewMain::OnBnClickedBtPTest()
{
	CSocketHandler* pSocketEvt = dynamic_cast<CSocketHandler*>(CEventHandlerManager::GetEventHandler((int)eHandler::eHandler_Socket));
	if (!pSocketEvt)
		return;


	GLASS_DATA nData;
	nData.Clear();

	nData = pSocketEvt->ReadInspectResultData(0);
	//theApp.GetEvtMain()->WriteMelsecShortData(nData);

	nData.Clear();
	nData = pSocketEvt->ReadInspectResultData(1);
	//theApp.GetEvtMain()->WriteMelsecLongData(nData);



	//CSocketHandler* pSocketEvt = dynamic_cast<CSocketHandler*>(CEventHandlerManager::GetEventHandler((int)eHandler::eHandler_Socket));
	//GLASS_DATA nData;

	//do
	//{
	//	if (!pSocketEvt)
	//		break;

	//	nData.Clear();
	//	nData = pSocketEvt->ReadInspectResultData(0);

	//	theApp.GetEvtMain()->WriteMelsecShortData(nData);

	//	nData.Clear();
	//	nData = pSocketEvt->ReadInspectResultData(1);

	//	theApp.GetEvtMain()->WriteMelsecLongData(nData);
	//} while (false);
}


BOOL CFormViewMain::OnCommand(WPARAM wParam, LPARAM lParam)
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
	DWORD		cmdID, notiMsg;
	int nStartHour = 0;
	int nEndHour = 0;

	cmdID = LOWORD(wParam);
	notiMsg = HIWORD(wParam);

	if (notiMsg == BN_CLICKED)
	{
		switch (cmdID)
		{
		case BTN_S_RESET:
		{
			CSequenceShort* pSeq = dynamic_cast<CSequenceShort*>(CSequenceManager::GetSequence(eSequence_Short));
			if (pSeq == nullptr)
				break;
			pSeq->m_bReset = true;
			CLogManager::Write(0, _T("[FormViewMain][Short] =====  m_bReset = true  ====="));

			break;
		}
		case BTN_L_RESET:
		{
			CSequenceLong* pSeq = dynamic_cast<CSequenceLong*>(CSequenceManager::GetSequence(eSequence_Long));
			if (pSeq == nullptr)
				break;
			pSeq->m_bReset = true;
			CLogManager::Write(0, _T("[FormViewMain][Long] =====  m_bReset = true  ====="));
			break;
		}
		}
	}
	return CRavidFormViewBase::OnCommand(wParam, lParam);
}
