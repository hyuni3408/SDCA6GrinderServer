#include "stdafx.h"
#include "SequenceLong.h"
#include "FormViewMain.h"
#define DF_MELSEC_ON (1)
#define DF_TEST_SEQ (1)

CSequenceLong::CSequenceLong()
{
	SetStep(EStep_Idle);
}

CSequenceLong::~CSequenceLong()
{
}

void CSequenceLong::OnStop()
{
	CEventHandlerMain* pEvt = dynamic_cast<CEventHandlerMain*>((CRavidObject*)CEventHandlerManager::GetEventHandler(0));
	CFormViewMain* pFormMain = dynamic_cast<CFormViewMain*>(CUIManager::FindView(typeid(CFormViewMain)));
	if(!pFormMain)
		return;
	pFormMain->ClearLableColorTest2();
	pEvt->SetLongMelsec(false);

	pEvt->WriteMelsecVisionIO(EAreaWriteB::EAreaB_Long_Busy, false);
	pEvt->WriteMelsecVisionIO(EAreaWriteB::EAreaB_Long_Ready, false);
	pEvt->WriteMelsecVisionIO(EAreaWriteB::EAreaB_Long_Ok, false);
	pEvt->WriteMelsecVisionIO(EAreaWriteB::EAreaB_Long_Ng, false);


}

bool CSequenceLong::Work()
{

	
	CString strLog;

	do
	{
		CEventHandlerMain* pEvt = dynamic_cast<CEventHandlerMain*>((CRavidObject*)CEventHandlerManager::GetEventHandler(0));
		if(!pEvt)
			break;
		
		CFormViewMain* pFormMain = dynamic_cast<CFormViewMain*>(CUIManager::FindView(typeid(CFormViewMain)));
		if(!pFormMain)
			break;

		CSocketHandler* pSocketEvt = dynamic_cast<CSocketHandler*>(CEventHandlerManager::GetEventHandler((int)eHandler::eHandler_Socket));
		if(!pSocketEvt)
			break;

		//Server Connect Check Funtion

		//Client Connect Check Funtion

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
			pFormMain->SetLableColorTest2(0);

			pEvt->WriteMelsecVisionIO(EAreaWriteB::EAreaB_Long_Ok, false);
			pEvt->WriteMelsecVisionIO(EAreaWriteB::EAreaB_Long_Ng, false);
			pEvt->WriteMelsecVisionIO(EAreaWriteB::EAreaB_Long_Busy, false);

			pEvt->WriteMelsecVisionIO(EAreaWriteB::EAreaB_Long_Chipping_Alram_Left, false);
			pEvt->WriteMelsecVisionIO(EAreaWriteB::EAreaB_Long_Chipping_Alram_Right, false);
			pEvt->WriteMelsecVisionIO(EAreaWriteB::EAreaB_Long_Crack_Alram_Left, false);
			pEvt->WriteMelsecVisionIO(EAreaWriteB::EAreaB_Long_Crack_Alram_Right, false);
			pEvt->WriteMelsecVisionIO(EAreaWriteB::EAreaB_Long_SideChipping_Alram, false);
			pEvt->WriteMelsecVisionIO(EAreaWriteB::EAreaB_Long_TopChamfer_Alram, false);
			pEvt->WriteMelsecVisionIO(EAreaWriteB::EAreaB_Long_BottomChamfer_Alram, false);

			pEvt->WriteMelsecVisionIO(EAreaWriteB::EAreaB_Long_Ready, true);
			pEvt->SetLongMelsec(false);

			CLogManager::Write(0, _T("[Seq.][Long] =====  Seq Ready  ====="));
			
			SetStep(EStep_Wait);
		}
		break;

		case CSequenceLong::EStep_Wait:
		{
			if(pEvt->ReadMelsecPLCIO(EAreaReadB::EAreaB_PLC_To_Vision_LongStart) || pEvt->GetLongMelsec())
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

				CString		stMsg = _T("");
				stMsg.Format(_T("[CSequenceLong] Glass Info : FlowID [%s], StepID [%s], LotID [%s], GlassID [%s]"),
					strFlow, strStep, strLot, strGlass);
				CLogManager::Write(0, _T("%s"), stMsg);


				pSocketEvt->WriteInterface(EInterface::EInterface_Start, true, (int)EChannel_SOCKET::EChannel_Long,
					strFlow, strStep,
					strLot, strGlass,
					strKind, strPPID, (int)nThickness);

				//pSocketEvt->WriteInterface(EInterface::EInterface_Start, true, (int)EChannel_SOCKET::EChannel_Long);

				pFormMain->SetGlassData(1, strGlass, strFlow, strStep, strLot);
				//나중에 메세지로 수정해야함
				
				pFormMain->SetLableColorTest2(1);
				CLogManager::Write(0, _T("[Seq.][Long] == Melsec Sig : On"));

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

			if (0)
			{
				SetStep(EStep_MsgDataRefresh);
			}
		}
		break;
		case EStep::EStep_Start:
		{
			// Client Busy Check
			// Client가 Busy 상태이면
			if(pSocketEvt->ReadInterface(1, EInterface::EInterface_Start))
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

			pEvt->WriteMelsecVisionIO(EAreaWriteB::EAreaB_Long_Busy, true);

			pFormMain->SetLableColorTest2(3);
			
			CLogManager::Write(0, _T("[Seq.][Long] == Grab Start Sig : On"));
			SetStep(EStep_GrabEnd);
		}
			
		break;
		case CSequenceLong::EStep_GrabEnd:
		{
			if(pSocketEvt->ReadInterface(int(EChannel_SOCKET::EChannel_Long), EInterface::EInterface_GrabEnd))
			{
				pFormMain->SetLableColorTest2(4);

				CLogManager::Write(0, _T("[Seq.][Long] == Grab  End : On"));
				SetStep(EStep_InspectStart);
				break;
			}
		}
		break;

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
			GLASS_DATA nData;
			nData.Clear();
			nData = pSocketEvt->ReadInspectResultData(1);

			if (nData.eChannel == GLASS_DATA::ePacketClinetType::eClient_Long)
			{
				bool bTotalResultNg = false;

				if (nData.m_sCrack_Data[0].m_lChippingCnt != 0 || 
					nData.m_sCrack_Data[0].m_lCrackCnt != 0 ||
					nData.m_sCrack_Data[1].m_lChippingCnt != 0 ||
					nData.m_sCrack_Data[1].m_lCrackCnt != 0)
				{
					if (nData.m_sCrack_Data[0].m_lChippingCnt != 0)
					{
						pEvt->WriteMelsecVisionIO(EAreaWriteB::EAreaB_Long_Chipping_Alram_Left, true);
						CLogManager::Write(0, _T("[Seq.][Long] =====  EAreaB_Long_Chipping_Alram_Left : NG  ====="));
					}

					if (nData.m_sCrack_Data[0].m_lCrackCnt != 0)
					{
						pEvt->WriteMelsecVisionIO(EAreaWriteB::EAreaB_Long_Crack_Alram_Left, true);
						CLogManager::Write(0, _T("[Seq.][Long] =====  EAreaB_Long_Crack_Alram_Left : NG  ====="));
					}

					if (nData.m_sCrack_Data[1].m_lChippingCnt != 0)
					{
						pEvt->WriteMelsecVisionIO(EAreaWriteB::EAreaB_Long_Chipping_Alram_Right, true);
						CLogManager::Write(0, _T("[Seq.][Long] =====  EAreaB_Long_Chipping_Alram_Right : NG  ====="));
					}

					if (nData.m_sCrack_Data[1].m_lCrackCnt != 0)
					{
						pEvt->WriteMelsecVisionIO(EAreaWriteB::EAreaB_Long_Crack_Alram_Right, true);
						CLogManager::Write(0, _T("[Seq.][Long] =====  EAreaB_Long_Crack_Alram_Right : NG  ====="));
					}
					bTotalResultNg = true;

				}

				if(nData.m_sSide_Data.m_lSideChippingCnt != 0)
				{
					pEvt->WriteMelsecVisionIO(EAreaWriteB::EAreaB_Long_SideChipping_Alram, true);
					CLogManager::Write(0, _T("[Seq.][Long] =====  EAreaB_Long_SideChipping_Alram : NG  ====="));
					bTotalResultNg = true;
				}

				if (nData.m_sChamfer_Data[0].m_lGrindNgCnt != 0)
				{
					pEvt->WriteMelsecVisionIO(EAreaWriteB::EAreaB_Long_TopChamfer_Alram, true);
					CLogManager::Write(0, _T("[Seq.][Long] =====  EAreaB_Long_TopChamfer_Alram : NG  ====="));
					bTotalResultNg = true;
				}

				if (nData.m_sChamfer_Data[1].m_lGrindNgCnt != 0)
				{
					pEvt->WriteMelsecVisionIO(EAreaWriteB::EAreaB_Long_BottomChamfer_Alram, true);
					CLogManager::Write(0, _T("[Seq.][Long] =====  EAreaB_Long_BottomChamfer_Alram : NG  ====="));
					bTotalResultNg = true;
				}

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
				pEvt->WriteMelsecVisionIO(EAreaWriteB::EAreaB_Long_Ok, false);
				pEvt->WriteMelsecVisionIO(EAreaWriteB::EAreaB_Long_Ng, false);
				pEvt->WriteMelsecVisionIO(EAreaWriteB::EAreaB_Long_Busy, false);


				pEvt->WriteMelsecVisionIO(EAreaWriteB::EAreaB_Long_Chipping_Alram_Left, false);
				pEvt->WriteMelsecVisionIO(EAreaWriteB::EAreaB_Long_Chipping_Alram_Right, false);
				pEvt->WriteMelsecVisionIO(EAreaWriteB::EAreaB_Long_Crack_Alram_Left, false);
				pEvt->WriteMelsecVisionIO(EAreaWriteB::EAreaB_Long_Crack_Alram_Right, false);
				pEvt->WriteMelsecVisionIO(EAreaWriteB::EAreaB_Long_SideChipping_Alram, false);
				pEvt->WriteMelsecVisionIO(EAreaWriteB::EAreaB_Long_TopChamfer_Alram, false);
				pEvt->WriteMelsecVisionIO(EAreaWriteB::EAreaB_Long_BottomChamfer_Alram, false);


				pEvt->SetLongMelsec(false);

				CLogManager::Write(0, _T("[Seq.][Long] =====  Seq End  ====="));

				pFormMain->ClearLableColorTest2();
				
				pSocketEvt->Clear();
				
				SetStep(EStep_Ready);

			}
			
		}

		break;
		default:
			break;
		}

	} while (false);

	return true;


}
