#include "stdafx.h"
#include "SequenceLong.h"
#include "FormViewMain.h"
#define DF_MELSEC_ON (1)
#define DF_TEST_SEQ (1)

CSequenceLong::CSequenceLong()
{
	SetStep(EStep_Idle);
	m_strGlass = m_strLot = _T("");
}

CSequenceLong::~CSequenceLong()
{
}

void CSequenceLong::OnStop()
{
	m_bFlag = false;

	do
	{
		CEventHandlerMain* pEvt = dynamic_cast<CEventHandlerMain*>((CRavidObject*)CEventHandlerManager::GetEventHandler(0));
		CFormViewMain* pFormMain = dynamic_cast<CFormViewMain*>(CUIManager::FindView(typeid(CFormViewMain)));
		if ((pEvt == nullptr) || (pFormMain == nullptr))
			break;

		m_strGlass = m_strLot = _T("");
		pFormMain->ClearLableColorTest2();
		pEvt->WriteMelsecVisionIO(EAreaWriteB::EAreaB_Long_Ready, false);
		pEvt->ClearAlarmBit(GLASS_DATA::ePacketClinetType::eClient_Long);
		pEvt->SetLongMelsec(false);

	} while (false);

}

bool CSequenceLong::Work()
{
	CString strLog;
	static GLASS_DATA nData;


	do
	{
		CEventHandlerMain* pEvt = dynamic_cast<CEventHandlerMain*>((CRavidObject*)CEventHandlerManager::GetEventHandler(0));
		CFormViewMain* pFormMain = dynamic_cast<CFormViewMain*>(CUIManager::FindView(typeid(CFormViewMain)));
		CSocketHandler* pSocketEvt = dynamic_cast<CSocketHandler*>(CEventHandlerManager::GetEventHandler((int)eHandler::eHandler_Socket));
	
		if ((pEvt == nullptr) || (pFormMain == nullptr) || (pSocketEvt == nullptr))
			break;

		//Server Connect Check Funtion

		//Client Connect Check Funtion

		if (GetStep() != eTimeOut_Idle)
		{
			if (m_bReset == true)
			{
				m_bReset = false;
				CLogManager::Write(0, _T("[Seq.][Long] =====  None eTimeOut_Idle Step : m_bReset Clear;  ====="));
			}
		}

		switch (GetStep())
		{
		case CSequenceLong::EStep_Idle:
		{
			SetStep(EStep_Ready);
		}
		break;
		case CSequenceLong::EStep_Ready:
		{
			// Check Melsec 'On'
			nData.Clear();
			pFormMain->SetLableColorTest2(0);
			pEvt->WriteMelsecVisionIO(EAreaWriteB::EAreaB_Long_Ready, true);
			pEvt->ClearAlarmBit(GLASS_DATA::ePacketClinetType::eClient_Long);
			pEvt->WriteMelsecVisionIO(EAreaWriteB::EAreaB_Long_Busy, false);
			CLogManager::Write(0, _T("[Seq.][Long] == EAreaB_Long_Busy Sig : Off"));
			pEvt->SetLongMelsec(false);

			CLogManager::Write(0, _T("[Seq.][Long] =====  Seq Ready  ====="));

			SetStep(EStep_Wait);
		}
		break;

		case CSequenceLong::EStep_Wait:
		{
			if (pEvt->ReadMelsecPLCIO(EAreaReadB::EAreaB_PLC_To_Vision_LongStart) || pEvt->GetLongMelsec())
			{
				CString strGlass, strFlow, strStep, strLot, strKind, strPPID = _T("");
				short nThickness = 0;

				pEvt->ReadGlassID(eSlaveInfo::eSocketSlave_Long, &strGlass);
				pEvt->ReadFlowID(eSlaveInfo::eSocketSlave_Long, &strFlow);
				pEvt->ReadStepID(eSlaveInfo::eSocketSlave_Long, &strStep);
				pEvt->ReadLotID(eSlaveInfo::eSocketSlave_Long, &strLot);
				pEvt->ReadProductKind(eSlaveInfo::eSocketSlave_Long, &strKind);
				pEvt->ReadTickness(eSlaveInfo::eSocketSlave_Long, &nThickness);
				pEvt->ReadPPid(eSlaveInfo::eSocketSlave_Long, &strPPID);

				m_strGlass = strGlass;
				m_strLot = strLot;

				CString		stMsg = _T("");
				stMsg.Format(_T("[CSequenceLong] Glass Info : FlowID [%s], StepID [%s], LotID [%s], GlassID [%s]"),
					strFlow, strStep, strLot, strGlass);
				CLogManager::Write(0, _T("%s"), stMsg);

				pEvt->WriteMelsecVisionIO(EAreaWriteB::EAreaB_Long_Busy, true);
				CLogManager::Write(0, _T("[Seq.][Long] == EAreaB_Long_Busy Sig : On"));

				pSocketEvt->WriteInterface(EInterface::EInterface_Start, true, (int)EChannel_SOCKET::EChannel_Long,
					strFlow, strStep,
					strLot, strGlass,
					strKind, strPPID, (int)nThickness);

				pFormMain->SetGlassData((int)EChannel_SOCKET::EChannel_Long, strGlass, strFlow, strStep, strLot);
				//나중에 메세지로 수정해야함

				pFormMain->SetLableColorTest2(1);
				CLogManager::Write(0, _T("[Seq.][Long] == Melsec Sig : On"));

				theApp.GetEvtMain()->SetLogDateTime((int)EChannel_SOCKET::EChannel_Long);
				SetStep(EStep_Start);
			}

			if (pSocketEvt->ReadInterface(1, EInterface::EInterface_CurvedStart))
			{
				pSocketEvt->WriteInterface(EInterface::EInterface_Start, true, (int)EChannel_SOCKET::EChannel_Long);

				pEvt->SetLongMelsec(true);
				//나중에 메세지로 수정해야함

				pFormMain->SetLableColorTest2(1);

				CLogManager::Write(0, _T("[Seq.][Long] == 수동 Sig : On"));
				CString strMsg;

				SetStep(EStep_Start);
			}

			//if (0)
			//{
			//	SetStep(EStep_MsgDataRefresh);
			//}
		}
		break;
		case EStep::EStep_Start:
		{
			// Client Busy Check
			// Client가 Busy 상태이면
			if (pSocketEvt->ReadInterface((int)EChannel_SOCKET::EChannel_Long, EInterface::EInterface_Start))
			{
				pEvt->ClearMVSolTriggerBeforeGrab(1);
				//여기서 ReadOn
				pFormMain->SetLableColorTest2(2);

				CLogManager::Write(0, _T("[Seq.][Long] == Start Sig : On"));

				SetStep(EStep_GrabStart);
				break;
			}
		}
		break;

		case CSequenceLong::EStep_GrabStart:
		{
			pSocketEvt->WriteInterface(EInterface::EInterface_GrabStart, true, (int)EChannel_SOCKET::EChannel_Long);


			pFormMain->SetLableColorTest2(3);

			CLogManager::Write(0, _T("[Seq.][Long] == Grab Start Sig : On"));
			m_TimeOut.Start();
			SetStep(EStep_GrabEnd);
		}

		break;
		case CSequenceLong::EStep_GrabEnd:
		{
			if (pSocketEvt->ReadInterface(int(EChannel_SOCKET::EChannel_Long), EInterface::EInterface_GrabEnd))
			{
				pFormMain->SetLableColorTest2(4);

				CLogManager::Write(0, _T("[Seq.][Long] == Grab  End : On"));
				SetStep(EStep_InspectStart);
				break;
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
			sErrorInfo.eErrorNumber = EErrorSequenceNo_02;
			theApp.GetEvtMain()->SetDeviceNumFlag(true);
			InsertAlarm(sErrorInfo);
			CLogManager::Write(0, 2, _T("[Seq.] [Long] Sequence Time Over 10 Sec #########################################"));
			SetStep(eWrite_Alarm_On);
			break;
		}
		case eWrite_Alarm_On:
		{
			theApp.GetEvtMain()->WriteMelsecVisionIO(EAreaWriteB::EAreaB_Long_Alarm, true);
			CLogManager::Write(0, _T("[Seq.] [Long] Write Long Alarm On #########################################"));
			Sleep(DF_INTERVAL_100us);
			SetStep(eWrite_Alarm_Off);
			break;
		}
		case eWrite_Alarm_Off:
		{
			theApp.GetEvtMain()->WriteMelsecVisionIO(EAreaWriteB::EAreaB_Long_Alarm, false);
			CLogManager::Write(0, _T("[Seq.] [Long] Write Long Alarm Off #########################################"));
			SetStep(eTimeOut_Idle);
			break;
		}	
		case eTimeOut_Idle:
		{
			if (m_bReset == true)
			{
				m_bReset = false;
				CLogManager::Write(0, _T("[Seq.] [Long] Sequence TimeOut 해제 #########################################"));
				SetStep(EStep_Ready);
			}
			break;
		}
		case CSequenceLong::EStep_InspectStart:
		{
			if(pSocketEvt->ReadInterface(int(EChannel_SOCKET::EChannel_Long), EInterface::EInterface_InspectStart))
			{

				CLogManager::Write(0, _T("[Seq.][Long] == Inspect Start Sig : On"));

				SetStep(EStep_InspectStartCheck);
			}
		}
		break;

		case CSequenceLong::EStep_InspectStartCheck:
		{
			pSocketEvt->WriteInterface(EInterface::EInterface_InspectStart, true, (int)EChannel_SOCKET::EChannel_Long);

			CLogManager::Write(0, _T("[Seq.][Long] == Inspect Start Check Sig : On"));

			SetStep(EStep_InspectEnd);
		}
		break;

		case CSequenceLong::EStep_InspectEnd:
		{
			if (pSocketEvt->ReadInterface(int(EChannel_SOCKET::EChannel_Long), EInterface::EInterface_InspectEnd))
			{
				CLogManager::Write(0, _T("[Seq.][Long] == Inspect End : On"));
				SetStep(EStep_InspectEndCehck);
			}
		}
		break;

		case CSequenceLong::EStep_InspectEndCehck:
		{
			pSocketEvt->WriteInterface(EInterface::EInterface_InspectEnd, true, (int)EChannel_SOCKET::EChannel_Long);
			CLogManager::Write(0, _T("[Seq.][Long] == Inspect End Check Sig : On"));
			SetStep(EStep_MsgDataRefresh);
		}
		break;

		case CSequenceLong::EStep_MsgDataRefresh:
		{
			nData.Clear();
			nData = pSocketEvt->ReadInspectResultData((int)GLASS_DATA::ePacketClinetType::eClient_Long);

			if (nData.eChannel == GLASS_DATA::ePacketClinetType::eClient_Long)
			{
				bool bTotalResultNg = false;

				bTotalResultNg = pEvt->CheckResultNg(GLASS_DATA::ePacketClinetType::eClient_Long, nData);
				if (bTotalResultNg)
				{
					pEvt->WriteMelsecVisionIO(EAreaWriteB::EAreaB_Long_Ng, true);
					CLogManager::Write(0, _T("[Seq.][Long] =====  검사 결과 : NG  ====="));
				}
				else
				{
					pEvt->WriteMelsecVisionIO(EAreaWriteB::EAreaB_Long_Ok, true);
					CLogManager::Write(0, _T("[Seq.][Long] =====  검사 결과 : OK  ====="));
				}

				pEvt->WriteMelsecLongData(nData);
				pEvt->WriteMelsecVisionIO(EAreaWriteB::EAreaB_Long_Busy, false);

				CLogManager::Write(0, _T("[Seq.][Long] =====  Seq_MsgData  ====="));
				pFormMain->ClearLableColorTest2();
				Sleep(DF_END_INTERVAL);
				SetStep(EStep_End);
			}
			break;
		}
		case CSequenceLong::EStep_End:

		{
			if((pEvt->ReadMelsecPLCIO(EAreaReadB::EAreaB_PLC_To_Vision_LongEnd) && !pEvt->ReadMelsecPLCIO(EAreaReadB::EAreaB_PLC_To_Vision_LongStart))|| pEvt->GetLongMelsec())
			{
				pEvt->ClearAlarmBit(GLASS_DATA::ePacketClinetType::eClient_Long);
				pEvt->WriteMelsecVisionIO(EAreaWriteB::EAreaB_Long_Busy, false);
				pEvt->SetLongMelsec(false);

				pFormMain->ClearLableColorTest2();
				
				pSocketEvt->Clear(EChannel_SOCKET::EChannel_Long);
				
				CLogManager::Write(0, _T("[Seq.][Long] =====  Seq End  ====="));
				SetStep(EStep_SaveReport);
			}
			break;
		}
		case EStep_SaveReport:
		{
			CString strComment = _T("");
			
			//pEvt->ReadGlassID(eSlaveInfo::eSocketSlave_Long, &strGlass);
			//pEvt->ReadLotID(eSlaveInfo::eSocketSlave_Long, &strLot);
			pEvt->ReadComment(eSlaveInfo::eSocketSlave_Long, &strComment);

			SaveReport(EChannel_SOCKET::EChannel_Long, m_strGlass, m_strLot, strComment, nData);
			CLogManager::Write(0, _T("[Seq.][Long] =====  Save Report End  ====="));
			SetStep(EStep_Ready);
			break;
		}
		default:
			break;
		}

	} while (false);

	return true;


}
