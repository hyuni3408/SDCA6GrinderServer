#include "stdafx.h"
#include "SequenceShort.h"
#include "EventHandlerMain.h"

#include "FormViewMain.h"

CSequenceShort::CSequenceShort()
{
	m_nResetRetryCnt = 0;
	SetStep(EStep_Idle);

	m_strGlass = _T("");
	m_strLot = _T("");

}

CSequenceShort::~CSequenceShort()
{
}

void CSequenceShort::OnStop()
{
	m_bFlag = false;

	do
	{
		CEventHandlerMain* pEvt = dynamic_cast<CEventHandlerMain*>((CRavidObject*)CEventHandlerManager::GetEventHandler(0));
		CFormViewMain* pFormMain = dynamic_cast<CFormViewMain*>(CUIManager::FindView(typeid(CFormViewMain)));
		if((pEvt == nullptr) || (pFormMain == nullptr))
			break;

		m_strGlass = m_strLot = _T("");

		pFormMain->ClearLableColorTest();
		pEvt->WriteMelsecVisionIO(EAreaWriteB::EAreaB_Short_Ready, false);
		pEvt->ClearAlarmBit(GLASS_DATA::ePacketClinetType::eClient_Short);
		pEvt->SetShortMelsec(false);

	} while (false);

}


bool CSequenceShort::Work()
{
	CString strLog;
	static	GLASS_DATA nData;

	do
	{
		CEventHandlerMain* pEvt = dynamic_cast<CEventHandlerMain*>((CRavidObject*)CEventHandlerManager::GetEventHandler(0));
		CFormViewMain* pFormMain = dynamic_cast<CFormViewMain*>(CUIManager::FindView(typeid(CFormViewMain)));
		CSocketHandler* pSocketEvt = dynamic_cast<CSocketHandler*>(CEventHandlerManager::GetEventHandler((int)eHandler::eHandler_Socket));

		
		if((pEvt == nullptr) || (pFormMain == nullptr) || (pSocketEvt == nullptr))
			break;

		//Server Connect Check Funtion

		//Client Connect Check Funtion

		if (GetStep() != eTimeOut_Idle)
		{
			if (m_bReset == true)
			{
				m_bReset = false;
				CLogManager::Write(0, _T("[Seq.][Short] =====  None eTimeOut_Idle Step : m_bReset Clear;  ====="));
			}
		}

		switch(GetStep())
		{
		case CSequenceShort::EStep_Idle:
		{
			SetStep(EStep_Ready);
		}
		break;
		case CSequenceShort::EStep_Ready:
		{
			// Check Melsec 'On'
			nData.Clear();
			pFormMain->SetLableColorTest(0);
			pEvt->WriteMelsecVisionIO(EAreaWriteB::EAreaB_Short_Ready, true);
			pEvt->ClearAlarmBit(GLASS_DATA::ePacketClinetType::eClient_Short);
			pEvt->WriteMelsecVisionIO(EAreaWriteB::EAreaB_Short_Busy, false);
			CLogManager::Write(0, _T("[Seq.][Short] == EAreaB_Short_Busy Sig : Off"));

			pEvt->SetShortMelsec(false);

			CLogManager::Write(0, _T("[Seq.][Short] =====  Seq Ready  ====="));
			SetStep(EStep_Wait);
		}
		break;

		case CSequenceShort::EStep_Wait:
		{

			if(pEvt->ReadMelsecPLCIO(EAreaReadB::EAreaB_PLC_To_Vision_ShortStart) || pEvt->GetShortMelsec())
			{
				CString strGlass, strFlow, strStep, strLot, strKind, strPPID = _T("");
				short nThickness = 0;

				pEvt->ReadGlassID(eSlaveInfo::eSocketSlave_Short, &strGlass);
				pEvt->ReadFlowID(eSlaveInfo::eSocketSlave_Short, &strFlow);
				pEvt->ReadStepID(eSlaveInfo::eSocketSlave_Short, &strStep);
				pEvt->ReadLotID(eSlaveInfo::eSocketSlave_Short, &strLot);
				pEvt->ReadProductKind(eSlaveInfo::eSocketSlave_Short, &strKind);
				pEvt->ReadTickness(eSlaveInfo::eSocketSlave_Short, &nThickness);
				pEvt->ReadPPid(eSlaveInfo::eSocketSlave_Short, &strPPID);

				m_strGlass = strGlass;
				m_strLot = strLot;

				CString		stMsg = _T("");
				stMsg.Format(_T("[CSequenceShort] Glass Info : FlowID [%s], StepID [%s], LotID [%s], GlassID [%s]"),
					strFlow, strStep, strLot, strGlass);
				CLogManager::Write(0, _T("%s"), stMsg);

				pEvt->WriteMelsecVisionIO(EAreaWriteB::EAreaB_Short_Busy, true);
				CLogManager::Write(0, _T("[Seq.][Short] == EAreaB_Short_Busy Sig : On"));

				pSocketEvt->WriteInterface(EInterface::EInterface_Start, true, (int)EChannel_SOCKET::EChannel_Short,
					strFlow, strStep,
					strLot, strGlass,
					strKind, strPPID, (int)nThickness);

				pFormMain->SetGlassData((int)EChannel_SOCKET::EChannel_Short	, strGlass, strFlow, strStep, strLot);

				pFormMain->SetLableColorTest(1);
				CLogManager::Write(0, _T("[Seq.][Short] == Melsec Sig : On"));

				theApp.GetEvtMain()->SetLogDateTime((int)EChannel_SOCKET::EChannel_Short);

				//m_TimeOut.Start();
				SetStep(EStep_Start);
			
			}
			

			if (pSocketEvt->ReadInterface((int)EChannel_SOCKET::EChannel_Short, EInterface::EInterface_CurvedStart))
			{
				pSocketEvt->WriteInterface(EInterface::EInterface_Start, true, (int)EChannel_SOCKET::EChannel_Short);

				pEvt->SetShortMelsec(true);
				//나중에 메세지로 수정해야함

				pFormMain->SetLableColorTest(1);

				CLogManager::Write(0, _T("[Seq.][Short] == 수동 Sig : On"));
				CString strMsg;

				//m_TimeOut.Start();
				SetStep(EStep_Start);

			}

		}
		break;
		case EStep::EStep_Start:
		{

			if(pSocketEvt->ReadInterface(int(EChannel_SOCKET::EChannel_Short), EInterface::EInterface_Start))
			{
				//여기서 ReadOn
				//pEvt->WriteMelsecVisionIO(EAreaWriteB::EAreaB_Short_Busy, true);

				CLogManager::Write(0, _T("[Seq.][Short] == Start Sig : On"));

				//m_TimeOut.Start();

				SetStep(EStep_GrabStart);
				
				break;
			}


// 			if (m_TimeOut.GetElapsedTime() > 10000)
// 			{
// 				CLogManager::Write(0, _T("[Seq.][Short] == Start Sig  TimeOut"));
// 				pSocketEvt->Clear();
// 				pFormMain->ClearLableColorTest();
// 
// 				CUIManager::RunRavidNotification(_T("[Seq.][Short] == Start Sig Time Out!!!!!"), ERavidNotificationType_Error, ERavidModalType_Modeless);
// 
// 				SetStep(EStep_Ready);
// 
// 			}


		}
		break;
		case CSequenceShort::EStep_GrabStart:
		{
			if (pEvt->GetIO(EIN_IO::EIN_0) || pEvt->GetShortSensor())
			{
				//test....
				for (int i = 0; i < 2; i++)
				{
					CMVSolTrigger::EEncoderCh eEncoderCh = (CMVSolTrigger::EEncoderCh)0;
					pEvt->GetMVSol(0)->SetEncoder(i, CMVSolTrigger::EEncoderDir::EEncoderDir_Normal, CMVSolTrigger::EEncoderType_DIFF, eEncoderCh);
				}


				//test
				pEvt->SetShortSensor(false);

				pEvt->ClearMVSolTriggerBeforeGrab(0);

				pSocketEvt->WriteInterface(EInterface::EInterface_GrabStart, true, (int)EChannel_SOCKET::EChannel_Short);

				
				pFormMain->SetLableColorTest(2);
				pFormMain->SetLableColorTest(3);
				

				CLogManager::Write(0, _T("[Seq.][Short] == Grab Start Sig : On"));

				m_TimeOut.Start();

				SetStep(EStep_GrabEnd);

				break;
			}
			
// 			if (m_TimeOut.GetElapsedTime() > 20000)
// 			{
// 				CLogManager::Write(0, _T("[Seq.][Short] == Start Sig  TimeOut"));
// 				pSocketEvt->Clear();
// 				pFormMain->ClearLableColorTest();
// 
// 				CUIManager::RunRavidNotification(_T("[Seq.][Short] == Grab Start Sig Time Out!!!!!"), ERavidNotificationType_Error, ERavidModalType_Modeless);
// 				SetStep(EStep_Ready);
// 
// 			}
		}

		break;
		case CSequenceShort::EStep_GrabEnd:
		{
			if(pSocketEvt->ReadInterface(int(EChannel_SOCKET::EChannel_Short), EInterface::EInterface_GrabEnd))
			{
				pFormMain->SetLableColorTest(4);
				

				CLogManager::Write(0, _T("[Seq.][Short] == Grab End Sig : On"));

				SetStep(EStep_InspectStart);

			}
			else
			{
				if (m_TimeOut.GetElapsedTime() > DF_INTERVAL_15S)
				{
					SetStep(eTimeOut);
				}
			}

		}
		break;
		case eTimeOut:
		{
			SErrorInfo sErrorInfo;
			sErrorInfo.eErrorPart = EErrorPart_Sequence;
			sErrorInfo.eErrorNumber = EErrorSequenceNo_01;
			theApp.GetEvtMain()->SetDeviceNumFlag(true);
			InsertAlarm(sErrorInfo);
			CLogManager::Write(0, 2, _T("[Seq.] [Short] Sequence Time Over 10 Sec #########################################"));
			SetStep(eWrite_Alarm_On);
			break;
		}
		case eWrite_Alarm_On:
		{
			theApp.GetEvtMain()->WriteMelsecVisionIO(EAreaWriteB::EAreaB_Short_Alarm, true);
			CLogManager::Write(0, _T("[Seq.] [Short] Write Long Alarm On #########################################"));
			Sleep(DF_INTERVAL_100us);
			SetStep(eWrite_Alarm_Off);
			break;
		}
		case eWrite_Alarm_Off:
		{
			theApp.GetEvtMain()->WriteMelsecVisionIO(EAreaWriteB::EAreaB_Short_Alarm, false);
			CLogManager::Write(0, _T("[Seq.] [Short] Write Long Alarm Off #########################################"));
			SetStep(eTimeOut_Idle);
			break;
		}
		case eTimeOut_Idle:
		{
			if (m_bReset == true)
			{
				m_bReset = false;
				CLogManager::Write(0, _T("[Seq.] [Short] Sequence TimeOut 해제 #########################################"));
				SetStep(EStep_Ready);
			}
			break;
		}
		case CSequenceShort::EStep_InspectStart:
		{
			if (pSocketEvt->ReadInterface(int(EChannel_SOCKET::EChannel_Short), EInterface::EInterface_InspectStart))
			{

				CLogManager::Write(0, _T("[Seq.][Short] == Inspect Start Sig : On"));

				SetStep(EStep_InspectStartCheck);

			}

			break;
		}
		case CSequenceShort::EStep_InspectStartCheck:
		{
			pSocketEvt->WriteInterface(EInterface::EInterface_InspectStart, true, (int)EChannel_SOCKET::EChannel_Short);

			CLogManager::Write(0, _T("[Seq.][Short] == Inspect Start Check Sig : On"));

			SetStep(EStep_InspectEnd);
		
		}

		break;

		case CSequenceShort::EStep_InspectEnd:

			if(pSocketEvt->ReadInterface(int(EChannel_SOCKET::EChannel_Short), EInterface::EInterface_InspectEnd))
			{
				CLogManager::Write(0, _T("[Seq.][Short] == Inspect End Sig : On"));

				SetStep(EStep_InspectEndCehck);
			}

			break;

		case CSequenceShort::EStep_InspectEndCehck:
		{
			pSocketEvt->WriteInterface(EInterface::EInterface_InspectEnd, true, (int)EChannel_SOCKET::EChannel_Short);

			CLogManager::Write(0, _T("[Seq.][Short] == Inspect End Check Sig : On"));

			SetStep(EStep_MsgDataRefresh);
	
		}
		break;


		case CSequenceShort::EStep_MsgDataRefresh:
		{
			//여기서 NG,OK 판단
			nData.Clear();
			nData = pSocketEvt->ReadInspectResultData((int)GLASS_DATA::ePacketClinetType::eClient_Short);

			if (nData.eChannel == GLASS_DATA::ePacketClinetType::eClient_Short)
			{
				bool bTotalResultNg = false;

				bTotalResultNg = pEvt->CheckResultNg(GLASS_DATA::ePacketClinetType::eClient_Short, nData);
				if(bTotalResultNg == true)
				{
					pEvt->WriteMelsecVisionIO(EAreaWriteB::EAreaB_Short_Ng, true);
					CLogManager::Write(0, _T("[Seq.][Short] =====  검사 결과 : NG  ====="));
				}
				else
				{
					pEvt->WriteMelsecVisionIO(EAreaWriteB::EAreaB_Short_Ok, true);
					CLogManager::Write(0, _T("[Seq.][Short] =====  검사 결과 : OK  ====="));
				}

				pEvt->WriteMelsecShortData(nData);
				pEvt->WriteMelsecVisionIO(EAreaWriteB::EAreaB_Short_Busy, false);


				CLogManager::Write(0, _T("[Seq.][Short] =====  Seq_MsgData  ====="));
				//pFormMain->ClearLableColorTest2();
				Sleep(DF_END_INTERVAL);
				SetStep(EStep_End);
			}
			break;
		}
		case CSequenceShort::EStep_End:
		{
			if ((pEvt->ReadMelsecPLCIO(EAreaReadB::EAreaB_PLC_To_Vision_ShortEnd) && !pEvt->ReadMelsecPLCIO(EAreaReadB::EAreaB_PLC_To_Vision_ShortStart)) || pEvt->GetShortMelsec())
			{
				pEvt->ClearAlarmBit(GLASS_DATA::ePacketClinetType::eClient_Short);
				pEvt->WriteMelsecVisionIO(EAreaWriteB::EAreaB_Short_Busy, false);
				pEvt->SetShortMelsec(false);

				pFormMain->ClearLableColorTest();

				pSocketEvt->Clear(EChannel_SOCKET::EChannel_Short);
			
				CMVSolTrigger::EEncoderCh eEncoderCh = (CMVSolTrigger::EEncoderCh)0;
				pEvt->GetMVSol(0)->SetEncoder(0, CMVSolTrigger::EEncoderDir::EEncoderDir_Normal, CMVSolTrigger::EEncoderType_TTL, eEncoderCh);
				pEvt->GetMVSol(0)->SetEncoder(1, CMVSolTrigger::EEncoderDir::EEncoderDir_Normal, CMVSolTrigger::EEncoderType_TTL, eEncoderCh);


				CLogManager::Write(0, _T("[Seq.][Short] =====  Seq_End  ====="));
				SetStep(EStep_SaveReport);

			}
			break;
		}
		case EStep_SaveReport:
		{
			//CString strGlass = _T(""), strLot = _T(""), strComment = _T("");
			CString strComment = _T("");

			//pEvt->ReadGlassID(eSlaveInfo::eSocketSlave_Short, &strGlass);
			//pEvt->ReadLotID(eSlaveInfo::eSocketSlave_Short, &strLot);
			pEvt->ReadComment(eSlaveInfo::eSocketSlave_Short, &strComment);

			SaveReport(EChannel_SOCKET::EChannel_Short, m_strGlass, m_strLot, strComment, nData);
			m_strGlass = m_strLot = _T("");
			CLogManager::Write(0, _T("[Seq.][Short] =====  Save Report End  ====="));
			SetStep(EStep_Ready);
			break;
		}
		default:
			break;
		}

	}
	while(false);

	return true;
}

