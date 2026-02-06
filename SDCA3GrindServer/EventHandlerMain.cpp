#include "stdafx.h"
#include "EventHandlerMain.h"

#include "GraphView.h"

CEventHandlerMain::CEventHandlerMain()
{

	//Device Check Flag
	ZeroMemory(m_bDeviceInit,sizeof(m_bDeviceInit));

	m_wPreTemplature = 0;
	m_strPreVersion = _T("");

}


CEventHandlerMain::~CEventHandlerMain()
{
	
		
}

void CEventHandlerMain::OnReceivingPacket(CPacket * pPacket, Device::CDeviceBase * pDevice)
{
	


}

void CEventHandlerMain::OnSequenceStart()
{
}

void CEventHandlerMain::OnSequencePause()
{
}

void CEventHandlerMain::OnSequenceStop()
{
}

void CEventHandlerMain::OnOpenModel(CModelInfo * pModelInfo)
{
	int nChec= 0; 

	pModelInfo->GetData(&m_modelParam, sizeof(m_modelParam));

	const int nModelNo = pModelInfo->GetModelNumber();

	GetModelCtrl().SaveLastModel();

	CUtilLog::SaveOriginalParamData(pModelInfo);


	/*전체 설정 확인하기.*/
// 	GetMVSol((int)TRIGGER::TRIGGER_SHORT)->SetUsedEncoderChannel(0, 0);
// 	Sleep(5);
// 	GetMVSol((int)TRIGGER::TRIGGER_SHORT)->SetUsedEncoderChannel(1, 0);
// 	Sleep(5);
// 	GetMVSol((int)TRIGGER::TRIGGER_LONG)->SetUsedEncoderChannel(0, 0);
// 	Sleep(5);
// 	GetMVSol((int)TRIGGER::TRIGGER_LONG)->SetUsedEncoderChannel(1, 0);
// 	Sleep(5);
// 	GetMVSol((int)TRIGGER::TRIGGER_LONG)->SetUsedEncoderChannel(2, 0);
// 	Sleep(5);
// 	GetMVSol((int)TRIGGER::TRIGGER_LONG)->SetUsedEncoderChannel(3, 0);
// 	Sleep(5);
// 
// 
// 	GetMVSol((int)TRIGGER::TRIGGER_SHORT)->SetStartPosition(0,0);
// 	Sleep(5);
// 	GetMVSol((int)TRIGGER::TRIGGER_SHORT)->SetStartPosition(0, 0);
// 	Sleep(5);
// 	GetMVSol((int)TRIGGER::TRIGGER_LONG)->SetStartPosition(0, 0);
// 	Sleep(5);
// 	GetMVSol((int)TRIGGER::TRIGGER_LONG)->SetStartPosition(0, 0);
// 	Sleep(5);
// 	GetMVSol((int)TRIGGER::TRIGGER_LONG)->SetStartPosition(0, 0);
// 	Sleep(5);
// 	GetMVSol((int)TRIGGER::TRIGGER_LONG)->SetStartPosition(0, 0);
// 	Sleep(5);
// 
// 
// 	GetMVSol((int)TRIGGER::TRIGGER_SHORT)->SetEndPosition(0, 0);
// 	Sleep(5);
// 	GetMVSol((int)TRIGGER::TRIGGER_SHORT)->SetEndPosition(0, 0);
// 	Sleep(5);
// 	GetMVSol((int)TRIGGER::TRIGGER_LONG)->SetEndPosition(0, 0);
// 	Sleep(5);
// 	GetMVSol((int)TRIGGER::TRIGGER_LONG)->SetEndPosition(0, 0);
// 	Sleep(5);
// 	GetMVSol((int)TRIGGER::TRIGGER_LONG)->SetEndPosition(0, 0);
// 	Sleep(5);
// 	GetMVSol((int)TRIGGER::TRIGGER_LONG)->SetEndPosition(0, 0);
// 	Sleep(5);
// 
// 
// 	GetMVSol((int)TRIGGER::TRIGGER_SHORT)->SetCycle(0, 0);
// 	Sleep(5);
// 	GetMVSol((int)TRIGGER::TRIGGER_SHORT)->SetCycle(0, 0);
// 	Sleep(5);
// 
// 	GetMVSol((int)TRIGGER::TRIGGER_LONG)->SetCycle(0, 0);
// 	Sleep(5);
// 	GetMVSol((int)TRIGGER::TRIGGER_LONG)->SetCycle(0, 0);
// 	Sleep(5);
// 	GetMVSol((int)TRIGGER::TRIGGER_LONG)->SetCycle(0, 0);
// 	Sleep(5);
// 	GetMVSol((int)TRIGGER::TRIGGER_LONG)->SetCycle(0, 0);
// 	Sleep(5);
// 
// 	GetMVSol((int)TRIGGER::TRIGGER_SHORT)->SetEncoderResolution(0.);
// 	Sleep(5);
// 	GetMVSol((int)TRIGGER::TRIGGER_SHORT)->SetEncoderResolution(0.);
// 	Sleep(5);
// 	GetMVSol((int)TRIGGER::TRIGGER_LONG)->SetEncoderResolution(0.);
// 	Sleep(5);
// 	GetMVSol((int)TRIGGER::TRIGGER_LONG)->SetEncoderResolution(0.);
// 	Sleep(5);
// 	GetMVSol((int)TRIGGER::TRIGGER_LONG)->SetEncoderResolution(0.);
// 	Sleep(5);
// 	GetMVSol((int)TRIGGER::TRIGGER_LONG)->SetEncoderResolution(0.);
	


	

}

void CEventHandlerMain::OnCloseModel(CModelInfo * pModelInfo)
{
}

void CEventHandlerMain::OnNewModel(Ravid::Framework::CModelInfo * pModelInfo)
{
}

void CEventHandlerMain::OnCopyModel(Ravid::Framework::CModelInfo * pModelInfo)
{
}

void CEventHandlerMain::OnDeleteModel(int nModelNumber)
{
}

void CEventHandlerMain::OnModelParameterSaveChanged()
{
	GetModelCtrl().GetModelParam(m_modelParam);

	CModelInfo* pModelInfo = GetModelCtrl().GetOpenedModelInfo();

	CUtilLog::SaveChangeParamData(pModelInfo);
}
void CEventHandlerMain::OnCloseModelManager()
{
	GetModelCtrl().GetModelParam(m_modelParam);
	GetModelCtrl().SaveModelParam(m_modelParam);
}


void CEventHandlerMain::OnModelTableSaveChanged(ERavidTableEventModelManager eEvent, CModelInfo * pModelInfo, CString strPreValue)
{
}

bool CEventHandlerMain::InitHandler()
{
	bool bResult = false;
	do 
	{
		for (int i = 0 ; i < (int)eGraphView::eGraphViewCount; ++i)
		{
			GraphView* pGraphView = dynamic_cast<GraphView*>(CUIManager::FindView(typeid(GraphView), i));
			if (!pGraphView)
				continue;
			
			pGraphView->InitTitleName();
		}
		
		//InitDeviceCheck();
		//Server
		

		//MVSol
		for (int nTrigger = 0 ; nTrigger < (int)TRIGGER::TRIGGER_COUNT; ++nTrigger)
		{
			std::string strData;
			switch(nTrigger)
			{
			case (int)TRIGGER::TRIGGER_SHORT:
				strData = "COM1";
			
				break;
			case (int)TRIGGER::TRIGGER_LONG:
				strData = "COM2";

				break;
			default:
				break;
			}
			MVSolOpen(nTrigger,strData);
		}
		
		//setting Mvsol

		for (int i = 0 ; i < 2 ; i++)
		{
			SetMVSolTrigger(i,0,EPacketDir::EPacketDir_Send_Foward);
		}
		



		//CCLink
		CString strLog;
		CDeviceSocketMNETG* pMNETG = dynamic_cast<CDeviceSocketMNETG*>(CDeviceManager::GetDeviceByIndex(typeid(CDeviceSocketMNETG), 0));

		if(pMNETG != NULL)
		{
			if(pMNETG->Initialize() == EDeviceInitializeResult_OK)
			{
				strLog.Format(_T("[Initialize] pSocketMNETG Initialize Success"));
				CLogManager::Write(0, strLog);
				//SetConnectPLC(true);
			}
			else
			{
				bResult &= false;
				strLog.Format(_T("[Initialize] pSocketMNETG Initialize Failed"));
				CLogManager::Write(0, strLog);
				//SetConnectPLC(false);
			}
		}
		else
		{
			//strLog.Format(_T("[Initialize] pSocketMNETG Initialize Failed"));
			//CLogManager::Write(0, strLog);
			//SetConnectPLC(false);
		}

		//모든 Device 연결 후 Thread 생성

		CRavidThumbnailView* pThum = DYNAMICCAST_FINDVIEW(CRavidThumbnailView, EViewType_FormView_DefectThumbnail);

		if (pThum != nullptr)
		{
			pThum->SetThumbnailDirection(CRavidThumbnailView::EThumbnailDirection_TopToBottom);
			pThum->SetThumbnailDrawing(CRavidThumbnailView::EThumbnailDrawing_Ratio);

			pThum->SetHoverFrameColor(RGB(0, 0, 0));
			pThum->SetSelectFrameColor(RGB(0, 0, 0));
			pThum->SetNormalFrameColor(RGB(0, 0, 0));

		}

		
			
		CDeviceAxlDio* pDio = dynamic_cast<CDeviceAxlDio*>(CDeviceManager::GetDeviceByIndex(typeid(CDeviceAxlDio), (int)eIOInfo::eIOInfo_IO));
		pDio->Initialize();

		InitThread();


		
		bResult  = true;

	} while (false);

	return bResult;
}

bool CEventHandlerMain::InitThread()
{
	bool bResult  = false;
	do 
	{

		StartMelsecThread();
		StartAliveThread();
		StartThreadPcState();

		bResult = true;
	} while (false);
	return false;
}

bool CEventHandlerMain::TerminateThread()
{
	bool bResult = false;
	do 
	{
		StopMelsecThread();
		StopAliveThread();
		StopThreadPcState();
		bResult = true;

	} while (false);
	return false;
}

void CEventHandlerMain::MVSolOpen(int nTrigger,std::string strPortNumber)
{
	//MVSol Initialize
	if(!GetMVSol(nTrigger)->IsInitialized())
		GetMVSol(nTrigger)->Initialize();


	if(!GetMVSol(nTrigger)->OpenSerialPort(strPortNumber.c_str()))
	{
		CLogManager::Write(0, _T("Failed To Initialize MVSol!!!,  Do not PortOpen"));
	}
	else
	{
		CLogManager::Write(0, _T("Succed To Initialize MVSol!!!"));
	}

}

void CEventHandlerMain::MVSolTerminate(int nTrigger)
{

	GetMVSol(nTrigger)->Terminate();
	CLogManager::Write(0, _T("MVSol Terminate Channel == %d"),nTrigger);
	
}

bool CEventHandlerMain::SetMVSolTrigger(int nTrigger,int nTriggerCH, EPacketDir eDir)
{
	bool bResult = false;

	do
	{
		CMVSolTrigger::EEncoderDir eEncoderdir;

		switch(eDir)
		{
		case EPacketDir_Send_Foward_Ack:
		{
			eEncoderdir = CMVSolTrigger::EEncoderDir_Reverse;
		}
		break;

		case EPacketDir_Send_Foward:
		{
			eEncoderdir = CMVSolTrigger::EEncoderDir_Normal;
		}
		break;

		}


		for(int i = 0; i < CMVSolTrigger::EEncoderCh_Count; i++)
		{
			CMVSolTrigger::EEncoderCh eEncoderCh = (CMVSolTrigger::EEncoderCh)0;

			GetMVSol(nTrigger)->SetEncoder(i, eEncoderdir, CMVSolTrigger::EEncoderType_DIFF, eEncoderCh);



			

		}


		if (nTrigger == 0)
		{
			for (int i = 0 ; i < CMVSolTrigger::EEncoderCh_Count; ++i)
			{
				CMVSolTrigger::EEncoderCh eEncoderCh = (CMVSolTrigger::EEncoderCh)0;
				GetMVSol(nTrigger)->SetEncoder(i, eEncoderdir, CMVSolTrigger::EEncoderType_TTL, eEncoderCh);
			
			}

		}
		Sleep(10);
	}
	while(false);

	return bResult;
}

void CEventHandlerMain::AllClearMVSolTrigger()
{
	UINT nErr = 0;

	for (int nTrigger = 0 ; nTrigger < (int)TRIGGER::TRIGGER_COUNT; ++nTrigger)
	{
		nErr = GetMVSol(nTrigger)->AllClearErrorCount();
		CLogManager::Write(0, _T("AllClearErrorCount: %d"), nErr);
		Sleep(5);
		if(nErr != 0)
		{
			nErr = GetMVSol(nTrigger)->AllClearErrorCount();
			CLogManager::Write(0, _T("AllClearErrorCount: %d"), nErr);
		}

		nErr = GetMVSol(nTrigger)->AllClearDiCount();
		Sleep(5);
		if(nErr != 0)
		{
			nErr = GetMVSol(nTrigger)->AllClearDiCount();
			CLogManager::Write(0, _T("AllClearDiCount: %d"), nErr);
		}

		nErr = GetMVSol(nTrigger)->AllClearEncoderCount();
		CLogManager::Write(0, _T("AllClearEncoderCount: %d"), nErr);
		Sleep(5);
		if(nErr != 0)
		{
			nErr = GetMVSol(nTrigger)->AllClearEncoderCount();
			CLogManager::Write(0, _T("AllClearEncoderCount: %d"), nErr);
		}

		nErr = GetMVSol(nTrigger)->AllClearPositionCount();
		CLogManager::Write(0, _T("AllClearPositionCount: %d"), nErr);
		Sleep(5);
		if(nErr != 0)
		{
			nErr = GetMVSol(nTrigger)->AllClearPositionCount();
			CLogManager::Write(0, _T("AllClearPositionCount: %d"), nErr);
		}

		nErr = GetMVSol(nTrigger)->AllClearTriggerCount();
		CLogManager::Write(0, _T("AllClearTriggerCount: %d"), nErr);
		Sleep(5);
		if(nErr != 0)
		{
			nErr = GetMVSol(nTrigger)->AllClearTriggerCount();
			CLogManager::Write(0, _T("AllClearTriggerCount: %d"), nErr);
		}

		CLogManager::Write(0, _T("MVSol Trigger All Clear!!!"));
	}
	
}

void CEventHandlerMain::ClearMVSolTriggerBeforeGrab(int nTrigger)
{
	UINT nErr = 0;

	nErr = GetMVSol(nTrigger)->AllClearEncoderCount();
	CLogManager::Write(0, _T("AllClearEncoderCount: %d"), nErr);
	Sleep(5);
	if(nErr != 0)
	{
		nErr = GetMVSol(nTrigger)->AllClearEncoderCount();
		CLogManager::Write(0, _T("AllClearEncoderCount: %d"), nErr);
	}

	nErr = GetMVSol(nTrigger)->AllClearTriggerCount();
	CLogManager::Write(0, _T("AllClearTriggerCount: %d"), nErr);
	Sleep(5);
	if(nErr != 0)
	{
		nErr = GetMVSol(nTrigger)->AllClearTriggerCount();
		CLogManager::Write(0, _T("AllClearTriggerCount: %d"), nErr);
	}
}

bool CEventHandlerMain::OutIOAlive(int nUnit, bool bOn)
{
	return false;
}

bool CEventHandlerMain::IsInSensor(int nUnit)
{
	return false;
}



CRavidGraphView * CEventHandlerMain::GetImageGraphView(eGraphView eIndex)
{
	CRavidGraphView* pImageView = dynamic_cast<CRavidGraphView*>(CUIManager::FindView(typeid(CRavidGraphView), (int)eIndex));
	if(!pImageView)
		return nullptr;

	return pImageView;

}

void CEventHandlerMain::TestFuntion()
{
	
}



bool CEventHandlerMain::ReadMelsecPLCIO(EAreaReadB eAddress)
{
	bool bReturn = false;
	do
	{
		int nAddess = (int)eAddress;

		int nIndex = nAddess / 16;
		if(nIndex >= ((int)EAreaWriteB::EAreaB_Count / 16 + 1))
			break;
		int nShift = nAddess % 16;

		bReturn = (((m_nRead_B_Area[nIndex] >> (int)nShift) & 0x01) == 1 ? true : false);
	}
	while(false);

	return bReturn;
}

bool CEventHandlerMain::ReadMelsecWord(EAreaReadW eAddress, short * nData,int nSize)
{
	bool bReturn = false;

	do
	{
		memcpy(nData, &m_nRead_W_Area[(int)eAddress], sizeof(*nData) * nSize);
		bReturn = true;
	}
	while(false);

	return bReturn;
}

bool CEventHandlerMain::ReadMelsecWord(EAreaReadW eAddress,long* nData,int nSize)
{
	bool bReturn = false;

	do
	{
		memcpy(nData, (long*)&m_nRead_W_Area[(int)eAddress], sizeof(*nData) * nSize);
		bReturn = true;
	}
	while(false);

	return bReturn;
}

bool CEventHandlerMain::WriteMelsecVisionIO(EAreaWriteB eAddress, bool bSignal)
{
	bool bReturn = false;
	do
	{
		CString strMsg;

		CDeviceSocketMNETG* pMNETG = dynamic_cast<CDeviceSocketMNETG*>(CDeviceManager::GetDeviceByIndex(typeid(CDeviceSocketMNETG), 0));
		if(!pMNETG)
			break;


		if(!pMNETG->IsInitialized())
			break;

		int nAddress = (int)eAddress;

		int nIndex = nAddress / 16;
		if(nIndex >= ((int)EAreaWriteB::EAreaB_Count / 16 + 1))
			break;

		int nShift = nAddress % 16;

		short nAdd = MELSEC_ADDRESS_START_AEAR_B + nAddress - nShift;
		short nTemp = (1 << (int)nShift);


		if(bSignal)
			m_nWrite_B_Area[nIndex] |= nTemp;
		else
			m_nWrite_B_Area[nIndex] &= ~nTemp;

		m_cWritesMelsec.Lock();
		if(!pMNETG->SendData((short)Dev_B, nAdd, 1, (short*)&m_nWrite_B_Area[nIndex]))
			CLogManager::Write(0, _T("[Melsec] Send Fail "));
		m_cWritesMelsec.Unlock();


		bReturn = true;

	}
	while(false);

	return bReturn;
}

bool CEventHandlerMain::ClearVisionIO(int nBlock)
{
	return false;
}

bool CEventHandlerMain::WriteMelsecVisionAliveIO(EAreaWriteB eAddress, long nData)
{
	return false;
}

bool CEventHandlerMain::WriteMelsecVisionData(EAreaWriteW eAddress, long nData)
{
	bool bReturn = false;
	do
	{
		CDeviceSocketMNETG* pMNETG = dynamic_cast<CDeviceSocketMNETG*>(CDeviceManager::GetDeviceByIndex(typeid(CDeviceSocketMNETG), 0));
		if(!pMNETG)
			break;

		if(!pMNETG->IsInitialized())
			break;

		short nAdd = MELSEC_ADDRESS_START_AEAR_W + (int)eAddress ;

		m_cWritesMelsec.Lock();

		if(!pMNETG->SendData((short)Dev_W, nAdd, 3, &nData))
		{
			m_cWritesMelsec.Unlock();

			break;
		}

		m_cWritesMelsec.Unlock();

		bReturn = true;
	}
	while(false);

	return bReturn;
}

short CEventHandlerMain::ConversionPLCDATA(const double& dVal)
{
	return (short)((dVal * DF_PLC_DECIMAL) + 0.5);
}

bool CEventHandlerMain::FillMelsecShortData(short* sData, int& nLen, const GLASS_DATA& nData)
{
	bool bReturn = false;

	do
	{
		sData[eTop] = ConversionPLCDATA(nData.sCrack_Data[eTop].dblCurveValue);
		sData[eBtm] = ConversionPLCDATA(nData.sCrack_Data[eBtm].dblCurveValue);

		nLen = 2;
		bReturn = true;
	} while (false);

	return bReturn;
}

bool CEventHandlerMain::WriteMelsecShortData(GLASS_DATA& nData)
{
	bool bReturn = false;

	short	sCurveData[eTopBtm_Count] = { 0, };
	int		nLen = 0;

	do
	{
		FillMelsecShortData(sCurveData, nLen, nData);
		bReturn = WriteResultData(EAreaWriteW::EAreaW_Short_Curve_Left, sCurveData, nLen);
	} while (false);

	return bReturn;
}

bool CEventHandlerMain::FillMelsecLongData(short* sData, int& nLen, const GLASS_DATA& nData)
{
	bool bReturn = false;

	int nBaseIdx = (int)EAreaWriteW::EAreaW_Long_Curve_Left;
	int nLoopIdx = 0;
	int nInterval = 2;

	do
	{
		sData[(int)EAreaWriteW::EAreaW_Long_Curve_Left - nBaseIdx] = ConversionPLCDATA(nData.sCrack_Data[eTop].dblCurveValue);
		sData[(int)EAreaWriteW::EAreaW_Long_Curve_Right - nBaseIdx] = ConversionPLCDATA(nData.sCrack_Data[eBtm].dblCurveValue);
		sData[(int)EAreaWriteW::EAreaW_Long_Curve_Side - nBaseIdx] = ConversionPLCDATA(nData.sSide_Data.dCurved_Side);
		sData[(int)EAreaWriteW::EAreaW_Long_ChippingCount - nBaseIdx] =
			(short)(nData.sCrack_Data[eTop].lChippingCnt + nData.sCrack_Data[eBtm].lChippingCnt);
		sData[(int)EAreaWriteW::EAreaW_Long_CCutLenght_Left_X - nBaseIdx] = ConversionPLCDATA(nData.sCrack_Data[eTop].dblCcutLengthLX[(int)ECrackCamPos::ECrackCamPos_Top]);
		sData[(int)EAreaWriteW::EAreaW_Long_CCutLenght_Left_Y - nBaseIdx] = ConversionPLCDATA(nData.sCrack_Data[eTop].dblCcutLengthLY[(int)ECrackCamPos::ECrackCamPos_Top]);
		sData[(int)EAreaWriteW::EAreaW_Long_CCutLenght_Right_X - nBaseIdx] = ConversionPLCDATA(nData.sCrack_Data[eBtm].dblCcutLengthLX[(int)ECrackCamPos::ECrackCamPos_Top]);
		sData[(int)EAreaWriteW::EAreaW_Long_CCutLenght_Right_Y - nBaseIdx] = ConversionPLCDATA(nData.sCrack_Data[eBtm].dblCcutLengthLY[(int)ECrackCamPos::ECrackCamPos_Top]);

		double dSum = 0.;
		double	dMin = 0., dMax = 0., dAvr = 0.;
		dMin = nData.sChamfer_Data[eTop].dblGrindData[nInterval];
		dMax = nData.sChamfer_Data[eTop].dblGrindData[nInterval];
		dAvr = nData.sChamfer_Data[eTop].dblGrindData[nInterval];

		for (int i = 0; i < DF_GRIND_DATA_COUNT; i++)
		{
			if (RANGE_IN(i, nInterval, (DF_GRIND_DATA_COUNT - (nInterval + 1))) == true)
			{
				dMin = min(dMin, nData.sChamfer_Data[eTop].dblGrindData[i]);
				dMax = max(dMax, nData.sChamfer_Data[eTop].dblGrindData[i]);
				dSum += nData.sChamfer_Data[eTop].dblGrindData[i];
			}

			sData[(int)EAreaWriteW::EAreaW_Long_GrindData_Top - nBaseIdx + i] =
				ConversionPLCDATA(nData.sChamfer_Data[eTop].dblGrindData[i]);
		}
		dAvr = dSum / (double)(DF_GRIND_DATA_COUNT - (nInterval * 2));

		sData[(int)EAreaWriteW::EAreaW_Long_GrindData_Min_Top - nBaseIdx] = ConversionPLCDATA(dMin);
		sData[(int)EAreaWriteW::EAreaW_Long_GrindData_Max_Top - nBaseIdx] = ConversionPLCDATA(dMax);
		sData[(int)EAreaWriteW::EAreaW_Long_GrindData_Avg_Top - nBaseIdx] = ConversionPLCDATA(dAvr);

		dSum = 0.;
		dMin = nData.sChamfer_Data[eBtm].dblGrindData[nInterval];
		dMax = nData.sChamfer_Data[eBtm].dblGrindData[nInterval];
		dAvr = nData.sChamfer_Data[eBtm].dblGrindData[nInterval];

		for (int i = 0; i < DF_GRIND_DATA_COUNT; i++)
		{
			if (RANGE_IN(i, nInterval, (DF_GRIND_DATA_COUNT - (nInterval + 1))) == true)
			{
				dMin = min(dMin, nData.sChamfer_Data[eBtm].dblGrindData[i]);
				dMax = max(dMax, nData.sChamfer_Data[eBtm].dblGrindData[i]);
				dSum += nData.sChamfer_Data[eBtm].dblGrindData[i];
			}

			sData[(int)EAreaWriteW::EAreaW_Long_GrindData_Bottom - nBaseIdx + i] =
				ConversionPLCDATA(nData.sChamfer_Data[eBtm].dblGrindData[i]);
		}
		dAvr = dSum / (double)(DF_GRIND_DATA_COUNT - (nInterval * 2));

		sData[(int)EAreaWriteW::EAreaW_Long_GrindData_Min_Bottom - nBaseIdx] = ConversionPLCDATA(dMin);
		sData[(int)EAreaWriteW::EAreaW_Long_GrindData_Max_Bottom - nBaseIdx] = ConversionPLCDATA(dMax);
		sData[(int)EAreaWriteW::EAreaW_Long_GrindData_Avg_Bottom - nBaseIdx] = ConversionPLCDATA(dAvr);

		for (int i = 0; i < DF_SIDE_DATA_COUNT; i++)
		{
			sData[(int)EAreaWriteW::EAreaW_Long_GrindData_SideTop - nBaseIdx + i] =
				ConversionPLCDATA(nData.sSide_Data.dblSideTopData[i]);
		}

		for (int i = 0; i < DF_SIDE_DATA_COUNT; i++)
		{
			sData[(int)EAreaWriteW::EAreaW_Long_GrindData_SideGap - nBaseIdx + i] =
				ConversionPLCDATA(nData.sSide_Data.dblSideGapData[i]);
		}

		for (int i = 0; i < DF_SIDE_DATA_COUNT; i++)
		{
			sData[(int)EAreaWriteW::EAreaW_Long_GrindData_SideBtm - nBaseIdx + i] =
				ConversionPLCDATA(nData.sSide_Data.dblSideBtmData[i]);
		}

		nLen = ((int)EAreaWriteW::EAreaW_Long_GrindData_SideBtm + DF_SIDE_DATA_COUNT) - (int)EAreaWriteW::EAreaW_Long_Curve_Left;
		bReturn = true;
	} while (false);

	return bReturn;
}


bool CEventHandlerMain::WriteMelsecLongData(GLASS_DATA& nData)
{
	bool bReturn = false;
	int 	nLen = ((int)EAreaWriteW::EAreaW_Long_GrindData_SideBtm + DF_SIDE_DATA_COUNT) - 
		(int)EAreaWriteW::EAreaW_Long_Curve_Left;
	int		nLen1 = 0;


	do
	{
		short*	sData = new short[nLen];
		ZeroMemory(sData, sizeof(short) * nLen);

		FillMelsecLongData(sData, nLen1, nData);
		bReturn = WriteResultData(EAreaWriteW::EAreaW_Long_Curve_Left, sData, nLen1);
	} while (false);

	return bReturn;

}


bool CEventHandlerMain::MakePLCWord(long nValue, long & nFirst, long & nSecond)
{
	return false;
}

bool CEventHandlerMain::WriteResultData(EAreaWriteW eAddress, short* pData, long nSize)
{
	bool bReturn = false;

	do
	{
		if(eAddress < EAreaWriteW::EAreaW_Short_Curve_Left || eAddress >= EAreaWriteW::EAreaW_Count)
			break;

		CDeviceSocketMNETG* pMNETG = dynamic_cast<CDeviceSocketMNETG*>(CDeviceManager::GetDeviceByIndex(typeid(CDeviceSocketMNETG), 0));
		if(!pMNETG)
			break;

		if(!pMNETG->IsInitialized())
			break;

		short nAdd = MELSEC_ADDRESS_START_AEAR_W + (int)eAddress;

		if(!pMNETG->SendData((short)MNETG_DEVTYPE_W, nAdd, nSize, pData))
			break;
		bReturn = true;
	}
	while(false);

	return bReturn;
}

bool CEventHandlerMain::WritePcStateData(EAreaWriteW eAddress, short* pData, long nSize)
{
	bool bReturn = false;

	do
	{
		if (eAddress < EAreaWriteW::EAreaW_Short_Curve_Left || eAddress >= EAreaWriteW::EAreaW_Count)
			break;

		CDeviceSocketMNETG* pMNETG = dynamic_cast<CDeviceSocketMNETG*>(CDeviceManager::GetDeviceByIndex(typeid(CDeviceSocketMNETG), 0));
		if (!pMNETG)
			break;

		if (!pMNETG->IsInitialized())
			break;

		short nAdd = MELSEC_ADDRESS_START_AEAR_W + (int)eAddress;

		if (!pMNETG->SendData((short)MNETG_DEVTYPE_W, nAdd, nSize, pData))
			break;
		bReturn = true;
	} while (false);

	return bReturn;
}

bool CEventHandlerMain::ReadFlowID(eSlaveInfo sIndex,CString *strData)
{
	if(!m_nRead_W_Area)
		return _T("");




	unsigned char cTemp = ' ';
	strData->Format(_T(""));
	for (int i = 0; i < 16; i++)
	{
		unsigned short nTemp = sIndex == eSlaveInfo::eSocketSlave_Short ?
			m_nRead_W_Area[(int)EAreaReadW::EAreaW_PLC_To_Vision_ShortFlowID + i] :
			m_nRead_W_Area[(int)EAreaReadW::EAreaW_PLC_To_Vision_LongFlowID + i];

		//unsigned short nTemp = m_nRead_W_Area[(int)EAreaReadW::EAreaW_PLC_To_Vision_LongFlowID + i];
		for (int j = 0; j < 2; j++)
		{
			if (j == 0)
				cTemp = LOBYTE(nTemp);
			else
				cTemp = HIBYTE(nTemp);

			switch (cTemp)
			{
			case 'Q':
			case 'W':
			case 'E':
			case 'R':
			case 'T':
			case 'Y':
			case 'U':
			case 'I':
			case 'O':
			case 'P':
			case 'A':
			case 'S':
			case 'D':
			case 'F':
			case 'G':
			case 'H':
			case 'J':
			case 'K':
			case 'L':
			case 'Z':
			case 'X':
			case 'C':
			case 'V':
			case 'B':
			case 'N':
			case 'M':
			case '1':
			case '2':
			case '3':
			case '4':
			case '5':
			case '6':
			case '7':
			case '8':
			case '9':
			case '0':
			case '_':
				strData->AppendFormat(_T("%c"), cTemp);
				break;
			default:
				break;
			}
		}
	}






// 	char nTemp[32];
// 	ZeroMemory(nTemp, sizeof(nTemp));
// 	USES_CONVERSION;
// 
// 	memcpy(nTemp, sIndex == eSlaveInfo::eSocketSlave_Short ?
// 	(char*)&m_nRead_W_Area[(int)EAreaReadW::EAreaW_PLC_To_Vision_ShortFlowID]:
// 		   (char*)&m_nRead_W_Area[(int)EAreaReadW::EAreaW_PLC_To_Vision_LongFlowID], 20);
// 
// 
// 	if (strData->GetBuffer() != 0)
// 	{
// 		strData->ReleaseBuffer();
// 		strData->Empty();
// 
// 	}
// 	for (int i = 0; i < 20; i++)
// 	{
// 		if (nTemp[i] != NULL)
// 		{
// 			strData->AppendChar(nTemp[i]);
// 		}
// 	}
// 	strData->Replace(_T(" "), _T(""));
// 	*strData += _T("\0");
// 
// 
// 	for (int i = strData->GetLength() - 1; i > 0; i--)
// 	{
// 		char ch = (char)strData->GetAt(i);
// 		if (strData->GetAt(i) == ' ')
// 		{
// 			strData->Delete(i, 1);
// 		}
// 		else
// 			break;
// 	}


//	ZeroMemory(nTemp, sizeof(nTemp));

	return true;
}

bool CEventHandlerMain::ReadFlowID(eSlaveInfo sIndex)
{
	if(!m_nRead_W_Area)
		return false;

	char nTemp[20];
	ZeroMemory(nTemp, sizeof(nTemp));
	USES_CONVERSION;

	memcpy(nTemp, sIndex == eSlaveInfo::eSocketSlave_Short ?
		(char*)&m_nRead_W_Area[(int)EAreaReadW::EAreaW_PLC_To_Vision_ShortFlowID] :
		   (char*)&m_nRead_W_Area[(int)EAreaReadW::EAreaW_PLC_To_Vision_LongFlowID], 20);

	CString	strData;
	strData.Format(_T("%s"), A2T(nTemp));
	SetFlowID(sIndex,strData);

	ZeroMemory(nTemp, sizeof(nTemp));

	return true;
}

bool CEventHandlerMain::ReadStepID(eSlaveInfo sIndex,CString *strData)
{
	if(!m_nRead_W_Area)
		return _T("");




	unsigned char cTemp = ' ';
	strData->Format(_T(""));
	for (int i = 0; i < 16; i++)
	{

		unsigned short nTemp = sIndex == eSlaveInfo::eSocketSlave_Short ?
			m_nRead_W_Area[(int)EAreaReadW::EAreaW_PLC_To_Vision_ShortStepID + i] :
			m_nRead_W_Area[(int)EAreaReadW::EAreaW_PLC_To_Vision_LongStepID + i];

		//unsigned short nTemp = m_nRead_W_Area[(int)EAreaReadW::EAreaW_PLC_To_Vision_LongFlowID + i];
		for (int j = 0; j < 2; j++)
		{
			if (j == 0)
				cTemp = LOBYTE(nTemp);
			else
				cTemp = HIBYTE(nTemp);

			switch (cTemp)
			{
			case 'Q':
			case 'W':
			case 'E':
			case 'R':
			case 'T':
			case 'Y':
			case 'U':
			case 'I':
			case 'O':
			case 'P':
			case 'A':
			case 'S':
			case 'D':
			case 'F':
			case 'G':
			case 'H':
			case 'J':
			case 'K':
			case 'L':
			case 'Z':
			case 'X':
			case 'C':
			case 'V':
			case 'B':
			case 'N':
			case 'M':
			case '1':
			case '2':
			case '3':
			case '4':
			case '5':
			case '6':
			case '7':
			case '8':
			case '9':
			case '0':
			case '_':
				strData->AppendFormat(_T("%c"), cTemp);
				break;
			default:
				break;
			}
		}
	}



// 	char nTemp[20];
// 	ZeroMemory(nTemp, sizeof(nTemp));
// 	USES_CONVERSION;
// 
// 	memcpy(nTemp, sIndex == eSlaveInfo::eSocketSlave_Short ?
// 		(char*)&m_nRead_W_Area[(int)EAreaReadW::EAreaW_PLC_To_Vision_ShortStepID] :
// 		   (char*)&m_nRead_W_Area[(int)EAreaReadW::EAreaW_PLC_To_Vision_LongStepID], 20);
// 
// 	if (strData->GetBuffer() != 0)
// 	{
// 		strData->ReleaseBuffer();
// 		strData->Empty();
// 
// 	}
// 	for (int i = 0; i < 20; i++)
// 	{
// 		if (nTemp[i] != NULL)
// 		{
// 			strData->AppendChar(nTemp[i]);
// 		}
// 	}
// 	strData->Replace(_T(" "), _T(""));
// 	*strData += _T("\0");
// 
// 
// 	for (int i = strData->GetLength() - 1; i > 0; i--)
// 	{
// 		char ch = (char)strData->GetAt(i);
// 		if (strData->GetAt(i) == ' ')
// 		{
// 			strData->Delete(i, 1);
// 		}
// 		else
// 			break;
// 	}
// 
// 
// 	ZeroMemory(nTemp, sizeof(nTemp));

	return true;
}

bool CEventHandlerMain::ReadStepID(eSlaveInfo sIndex)
{
	if(!m_nRead_W_Area)
		return false;

	char nTemp[20];
	ZeroMemory(nTemp, sizeof(nTemp));
	USES_CONVERSION;

	memcpy(nTemp, sIndex == eSlaveInfo::eSocketSlave_Short ?
		(char*)&m_nRead_W_Area[(int)EAreaReadW::EAreaW_PLC_To_Vision_ShortStepID] :
		   (char*)&m_nRead_W_Area[(int)EAreaReadW::EAreaW_PLC_To_Vision_LongStepID], 20);

	CString	strData;
	strData.Format(_T("%s"), A2T(nTemp));
	SetStepID(sIndex, strData);

	ZeroMemory(nTemp, sizeof(nTemp));

	return true;
}

bool CEventHandlerMain::ReadLotID(eSlaveInfo sIndex, CString *strData, int nSize /* = 8 */)
{
	if(!m_nRead_W_Area)
		return _T("");


	unsigned char cTemp = ' ';
	strData->Format(_T(""));
	for (int i = 0; i < nSize; i++)
	{
		unsigned short nTemp = sIndex == eSlaveInfo::eSocketSlave_Short ?
			m_nRead_W_Area[(int)EAreaReadW::EAreaW_PLC_To_Vision_ShortLotID + i] :
			m_nRead_W_Area[(int)EAreaReadW::EAreaW_PLC_To_Vision_LongLotID + i];


		//unsigned short nTemp = m_nRead_W_Area[(int)EAreaReadW::EAreaW_PLC_To_Vision_LongFlowID + i];
		for (int j = 0; j < 2; j++)
		{
			if (j == 0)
				cTemp = LOBYTE(nTemp);
			else
				cTemp = HIBYTE(nTemp);

			switch (cTemp)
			{
			case 'Q':
			case 'W':
			case 'E':
			case 'R':
			case 'T':
			case 'Y':
			case 'U':
			case 'I':
			case 'O':
			case 'P':
			case 'A':
			case 'S':
			case 'D':
			case 'F':
			case 'G':
			case 'H':
			case 'J':
			case 'K':
			case 'L':
			case 'Z':
			case 'X':
			case 'C':
			case 'V':
			case 'B':
			case 'N':
			case 'M':
			case '1':
			case '2':
			case '3':
			case '4':
			case '5':
			case '6':
			case '7':
			case '8':
			case '9':
			case '0':
			case '_':
				strData->AppendFormat(_T("%c"), cTemp);
				break;
			default:
				break;
			}
		}

	}
// 	char nTemp[20];
// 	ZeroMemory(nTemp, sizeof(nTemp));
// 	USES_CONVERSION;
// 
// 	memcpy(nTemp, sIndex == eSlaveInfo::eSocketSlave_Short ?
// 		(char*)&m_nRead_W_Area[(int)EAreaReadW::EAreaW_PLC_To_Vision_ShortLotID] :
// 		   (char*)&m_nRead_W_Area[(int)EAreaReadW::EAreaW_PLC_To_Vision_LongLotID], 20);
// 
// 	if (strData->GetBuffer() != 0)
// 	{
// 		strData->ReleaseBuffer();
// 		strData->Empty();
// 
// 	}
// 	for (int i = 0; i < 20; i++)
// 	{
// 		if (nTemp[i] != NULL)
// 		{
// 			strData->AppendChar(nTemp[i]);
// 		}
// 	}
// 	strData->Replace(_T(" "), _T(""));
// 	*strData += _T("\0");
// 
// 
// 	for (int i = strData->GetLength() - 1; i > 0; i--)
// 	{
// 		char ch = (char)strData->GetAt(i);
// 		if (strData->GetAt(i) == ' ')
// 		{
// 			strData->Delete(i, 1);
// 		}
// 		else
// 			break;
// 	}
// 	
// 
// 	ZeroMemory(nTemp, sizeof(nTemp));

	return true;
}

bool CEventHandlerMain::ReadLotID(eSlaveInfo sIndex)
{
	if(!m_nRead_W_Area)
		return false;

	char nTemp[20];
	ZeroMemory(nTemp, sizeof(nTemp));
	USES_CONVERSION;

	memcpy(nTemp, sIndex == eSlaveInfo::eSocketSlave_Short ?
		(char*)&m_nRead_W_Area[(int)EAreaReadW::EAreaW_PLC_To_Vision_ShortLotID] :
		   (char*)&m_nRead_W_Area[(int)EAreaReadW::EAreaW_PLC_To_Vision_LongLotID], 20);

	CString	strData;
	strData.Format(_T("%s"), A2T(nTemp));
	SetLotID(sIndex, strData);

	ZeroMemory(nTemp, sizeof(nTemp));

	return true;
}

bool CEventHandlerMain::ReadComment(eSlaveInfo sIndex, CString *strData, int nSize /* = 8 */)
{
	if (!m_nRead_W_Area || !strData)
		return false;

	static const bool validChars[256] = {
		0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,  // 0-15
		0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,  // 16-31
		0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,  // 32-47 ('_' = 95)
		1,1,1,1,1,1,1,1,1,1,0,0,0,0,0,0,  // 48-63 (0-9)
		0,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,  // 64-79 (A-O)
		1,1,1,1,1,1,1,1,1,1,1,0,0,0,0,0,  // 80-95 (P-Z)
		0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,  // 96-111
		0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,  // 112-127
		0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,  // 128-143
		0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,  // 144-159
		0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,  // 160-175
		0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,  // 176-191
		0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,  // 192-207
		0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,  // 208-223
		0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,  // 224-239
		0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0   // 240-255
	};

	strData->Empty();
	strData->Preallocate(nSize * 2); // 理쒕? 臾몄옄 ??誘몃━ ?좊떦

	const int baseIndex = (sIndex == eSlaveInfo::eSocketSlave_Short) ?
		(int)EAreaReadW::EAreaW_PLC_To_Vision_ShortComment :
		(int)EAreaReadW::EAreaW_PLC_To_Vision_LongComment;

	for (int i = 0; i < nSize; i++) {
		const unsigned short nTemp = m_nRead_W_Area[baseIndex + i];
		const unsigned char lowByte = LOBYTE(nTemp);
		const unsigned char highByte = HIBYTE(nTemp);

		if (validChars[lowByte])
			strData->AppendChar(lowByte);
		if (validChars[highByte])
			strData->AppendChar(highByte);
	}

	return true;
}

bool CEventHandlerMain::ReadComment(eSlaveInfo sIndex)
{
	if (!m_nRead_W_Area)
		return false;

	char nTemp[20];
	ZeroMemory(nTemp, sizeof(nTemp));
	USES_CONVERSION;

	memcpy(nTemp, sIndex == eSlaveInfo::eSocketSlave_Short ?
		(char*)&m_nRead_W_Area[(int)EAreaReadW::EAreaW_PLC_To_Vision_ShortComment] :
		(char*)&m_nRead_W_Area[(int)EAreaReadW::EAreaW_PLC_To_Vision_LongComment], 20);

	CString	strData;
	strData.Format(_T("%s"), A2T(nTemp));
	SetLotID(sIndex, strData);

	ZeroMemory(nTemp, sizeof(nTemp));

	return true;
}
bool CEventHandlerMain::ReadGlassID(eSlaveInfo sIndex,CString *strData)
{
	if(!m_nRead_W_Area)
		return _T("");


	unsigned char cTemp = ' ';
	strData->Format(_T(""));
	for (int i = 0; i < 16; i++)
	{
		unsigned short nTemp = sIndex == eSlaveInfo::eSocketSlave_Short ?
			m_nRead_W_Area[(int)EAreaReadW::EAreaW_PLC_To_Vision_ShortGlassID + i] :
			m_nRead_W_Area[(int)EAreaReadW::EAreaW_PLC_To_Vision_LongGlassID + i];

		//unsigned short nTemp = m_nRead_W_Area[(int)EAreaReadW::EAreaW_PLC_To_Vision_LongFlowID + i];
		for (int j = 0; j < 2; j++)
		{
			if (j == 0)
				cTemp = LOBYTE(nTemp);
			else
				cTemp = HIBYTE(nTemp);

			switch (cTemp)
			{
			case 'Q':
			case 'W':
			case 'E':
			case 'R':
			case 'T':
			case 'Y':
			case 'U':
			case 'I':
			case 'O':
			case 'P':
			case 'A':
			case 'S':
			case 'D':
			case 'F':
			case 'G':
			case 'H':
			case 'J':
			case 'K':
			case 'L':
			case 'Z':
			case 'X':
			case 'C':
			case 'V':
			case 'B':
			case 'N':
			case 'M':
			case '1':
			case '2':
			case '3':
			case '4':
			case '5':
			case '6':
			case '7':
			case '8':
			case '9':
			case '0':
			case '_':
				strData->AppendFormat(_T("%c"), cTemp);
				break;
			default:
				break;
			}
		}


	}
// 	char nTemp[20];
// 	ZeroMemory(nTemp, sizeof(nTemp));
// 	USES_CONVERSION;
// 
// 	memcpy(nTemp, sIndex == eSlaveInfo::eSocketSlave_Short ?
// 		(char*)&m_nRead_W_Area[(int)EAreaReadW::EAreaW_PLC_To_Vision_ShortGlassID] :
// 		   (char*)&m_nRead_W_Area[(int)EAreaReadW::EAreaW_PLC_To_Vision_LongGlassID], 20);
// 	//strData->Format(_T("%s"), A2T(nTemp));
// 
// 	if (strData->GetBuffer() != 0)
// 	{
// 		strData->ReleaseBuffer();
// 		strData->Empty();
// 
// 	}
// 	for (int i = 0; i < 20; i++)
// 	{
// 		if (nTemp[i] != NULL)
// 		{
// 			strData->AppendChar(nTemp[i]);
// 		}
// 	}
// 	strData->Replace(_T(" "), _T(""));
// 	*strData += _T("\0");
// 
// 
// 	for (int i = strData->GetLength() - 1; i > 0; i--)
// 	{
// 		char ch = (char)strData->GetAt(i);
// 		if (strData->GetAt(i) == ' ')
// 		{
// 			strData->Delete(i, 1);
// 		}
// 		else
// 			break;
// 	}
// 	
// 	ZeroMemory(nTemp, sizeof(nTemp));

	return true;
}

bool CEventHandlerMain::ReadGlassID(eSlaveInfo sIndex)
{
	if(!m_nRead_W_Area)
		return false;

	char nTemp[20];
	ZeroMemory(nTemp, sizeof(nTemp));
	USES_CONVERSION;

	memcpy(nTemp, sIndex == eSlaveInfo::eSocketSlave_Short ?
		(char*)&m_nRead_W_Area[(int)EAreaReadW::EAreaW_PLC_To_Vision_ShortGlassID] :
		   (char*)&m_nRead_W_Area[(int)EAreaReadW::EAreaW_PLC_To_Vision_LongGlassID], 20);

	CString	strData;
	strData.Format(_T("%s"), A2T(nTemp));
	SetGlassID(sIndex, strData);

	ZeroMemory(nTemp, sizeof(nTemp));

	return true;
}

bool CEventHandlerMain::ReadProductKind(eSlaveInfo sIndex, CString * strData)
{
	if(!m_nRead_W_Area)
		return _T("");


	unsigned char cTemp = ' ';
	strData->Format(_T(""));
	for (int i = 0; i < 2; i++)
	{
		
		unsigned short nTemp = sIndex == eSlaveInfo::eSocketSlave_Short ?
			m_nRead_W_Area[(int)EAreaReadW::EAreaW_PLC_To_Vision_ShortProductKind + i] : 
			m_nRead_W_Area[(int)EAreaReadW::EAreaW_PLC_To_Vision_LongProductKind + i];
		for (int j = 0; j < 2; j++)
		{
			if (j == 0)
				cTemp = LOBYTE(nTemp);
			else
				cTemp = HIBYTE(nTemp);

			switch (cTemp)
			{
			case 'Q':
			case 'W':
			case 'E':
			case 'R':
			case 'T':
			case 'Y':
			case 'U':
			case 'I':
			case 'O':
			case 'P':
			case 'A':
			case 'S':
			case 'D':
			case 'F':
			case 'G':
			case 'H':
			case 'J':
			case 'K':
			case 'L':
			case 'Z':
			case 'X':
			case 'C':
			case 'V':
			case 'B':
			case 'N':
			case 'M':
			case '1':
			case '2':
			case '3':
			case '4':
			case '5':
			case '6':
			case '7':
			case '8':
			case '9':
			case '0':
			case '_':
				strData->AppendFormat(_T("%c"), cTemp);
				break;
			default:
				break;
			}
		}
	}

// 	char nTemp[2];
// 	ZeroMemory(nTemp, sizeof(nTemp));
// 
// 	USES_CONVERSION;
// 
// 	memcpy(nTemp, sIndex == eSlaveInfo::eSocketSlave_Short ?
// 		(char*)&m_nRead_W_Area[(int)EAreaReadW::EAreaW_PLC_To_Vision_ShortProductKind] :
// 		   (char*)&m_nRead_W_Area[(int)EAreaReadW::EAreaW_PLC_To_Vision_LongProductKind], 2);
// 
// 	if (strData->GetBuffer() != 0)
// 	{
// 		strData->ReleaseBuffer();
// 		strData->Empty();
// 
// 	}
// 	for (int i = 0; i < 2; i++)
// 	{
// 		if (nTemp[i] != NULL)
// 		{
// 			strData->AppendChar(nTemp[i]);
// 		}
// 	}
// 	strData->Replace(_T(" "), _T(""));
// 	*strData += _T("\0");
// 
// 
// 	for (int i = strData->GetLength() - 1; i > 0; i--)
// 	{
// 		char ch = (char)strData->GetAt(i);
// 		if (strData->GetAt(i) == ' ')
// 		{
// 			strData->Delete(i, 1);
// 		}
// 		else
// 			break;
// 	}
// 
// 	ZeroMemory(nTemp, sizeof(nTemp));

	return true;
}

bool CEventHandlerMain::ReadProductKind(eSlaveInfo sIndex)
{
	if(!m_nRead_W_Area)
		return false;

	char nTemp[4];
	ZeroMemory(nTemp, sizeof(nTemp));
	USES_CONVERSION;

	memcpy(nTemp, sIndex == eSlaveInfo::eSocketSlave_Short ?
		(char*)&m_nRead_W_Area[(int)EAreaReadW::EAreaW_PLC_To_Vision_ShortProductKind] :
		   (char*)&m_nRead_W_Area[(int)EAreaReadW::EAreaW_PLC_To_Vision_LongProductKind], 4);

	CString	strData;
	strData.Format(_T("%s"), A2T(nTemp));
	SetProductKind(sIndex, strData);

	ZeroMemory(nTemp, sizeof(nTemp));

	return true;
}

bool CEventHandlerMain::ReadTickness(eSlaveInfo sIndex, short* nData)
{
	if(!m_nRead_W_Area)
		return _T("");

	
	//ZeroMemory(nData, sizeof(nData));
	//USES_CONVERSION;

	memcpy(nData, sIndex == eSlaveInfo::eSocketSlave_Short ?
		&m_nRead_W_Area[(int)EAreaReadW::EAreaW_PLC_To_Vision_ShortTickness] :
		   &m_nRead_W_Area[(int)EAreaReadW::EAreaW_PLC_To_Vision_LongTickness], 1);


	return true;
}

bool CEventHandlerMain::ReadTickness(eSlaveInfo sIndex)
{
	if(!m_nRead_W_Area)
		return false;

	short nTemp;
	
	USES_CONVERSION;

	memcpy(&nTemp, sIndex == eSlaveInfo::eSocketSlave_Short ?
		   &m_nRead_W_Area[(int)EAreaReadW::EAreaW_PLC_To_Vision_ShortTickness] :
		   &m_nRead_W_Area[(int)EAreaReadW::EAreaW_PLC_To_Vision_LongTickness], 1);
	SetTickness(sIndex, nTemp);


	return true;
}

bool CEventHandlerMain::ReadPPid(eSlaveInfo sIndex, CString* strData)
{
	if (!m_nRead_W_Area)
		return _T("");

	char nTemp[10];
	ZeroMemory(nTemp, sizeof(nTemp));

	USES_CONVERSION;

	memcpy(nTemp, sIndex == eSlaveInfo::eSocketSlave_Short ?
		(char*)&m_nRead_W_Area[(int)EAreaReadW::EAreaW_PLC_To_Vision_ShortPPID] :
		(char*)&m_nRead_W_Area[(int)EAreaReadW::EAreaW_PLC_To_Vision_LongPPID], 10);

	if (strData->GetBuffer() != 0)
	{
		strData->ReleaseBuffer();
		strData->Empty();

	}
	for (int i = 0; i < 10; i++)
	{
		if (nTemp[i] != NULL)
		{
			strData->AppendChar(nTemp[i]);
		}
	}
	strData->Replace(_T(" "), _T(""));
	*strData += _T("\0");


	for (int i = strData->GetLength() - 1; i > 0; i--)
	{
		char ch = (char)strData->GetAt(i);
		if (strData->GetAt(i) == ' ')
		{
			strData->Delete(i, 1);
		}
		else
			break;
	}

	ZeroMemory(nTemp, sizeof(nTemp));

	return true;
}

bool CEventHandlerMain::GetIO(EIN_IO nIO)
{
	CDeviceAxlDio* pDio = dynamic_cast<CDeviceAxlDio*>(CDeviceManager::GetDeviceByIndex(typeid(CDeviceAxlDio), (int)eIOInfo::eIOInfo_IO));
	bool bRet = false;

	if(pDio)
	{
		if(!pDio->IsInitialized())
		{
			bRet = false;
			DBGPRINT(_T("Dio 초기화 실패....\r\n"));
			//return false;

		}
		else
		{
			bRet = pDio->ReadInBit((int)nIO);
		}
	}

	return bRet;
}

void CEventHandlerMain::SetIO(EOUT_IO nIO, bool bState)
{
	CDeviceAxlDio* pDio = dynamic_cast<CDeviceAxlDio*>(CDeviceManager::GetDeviceByIndex(typeid(CDeviceAxlDio), (int)eIOInfo::eIOInfo_IO));

	if(pDio)
	{
		if(!pDio->IsInitialized())
		{
			return;

		}
		else
		{
			pDio->WriteOutBit((int)nIO,bState);
		}


	}
}

void CEventHandlerMain::CreatePolder_DB(int nUnit)
{

	CLogManager::Write(0, _T("===== Sequence Call Function ===== CreateFolderDB"));

	CUtilCommFuncFile commfile;

	CString strFile1, strFile2, strFile3, strFile4, strFile5, strFile6;
	strFile1.Format(_T("D:\\DB"));

	if(!commfile.IsFolderExist(strFile1))
	{
		commfile.MakeFolder(strFile1);
		Sleep(100);
		CString strPath1, strPath2;
		strPath1.Format(_T("/C net share DB=D:\\DB /grant:everyone,full"));
		ShellExecute(NULL, _T("open"), _T("cmd.exe"), strPath1, _T("C:\\"), SW_HIDE);

		strPath2.Format(_T("/C cacls D:\\DB /t /e /g everyone:f"));
		ShellExecute(NULL, _T("open"), _T("cmd.exe"), strPath2, _T("C:\\"), SW_HIDE);
	}
	CString strTemp;
	strTemp.Format(_T("%s"), m_strGlassID[nUnit].Right(6));

	strFile2.Format(_T("%s\\%s"), strFile1, strTemp);
	if(!commfile.IsFolderExist(strFile2))
	{
		commfile.MakeFolder(strFile2);
	}

	strFile3.Format(_T("%s\\Glass"), strFile2);
	if(!commfile.IsFolderExist(strFile3))
	{
		commfile.MakeFolder(strFile3);
	}

	strFile4.Format(_T("%s\\Img"), strFile2);
	if(!commfile.IsFolderExist(strFile6))
	{
		commfile.MakeFolder(strFile4);
	}
}

bool CEventHandlerMain::InitDevice()
{
	bool bResult = false;
	do 
	{
		//Client	
		CDeviceTcpClient* pClient = dynamic_cast<CDeviceTcpClient*>(CDeviceManager::GetDeviceByIndex(typeid(CDeviceTcpClient), (int)eClientInfo::eSocket_FTP));

		if(pClient)
		{
			if(!pClient->IsInitialized())
			{
				Sleep(10);
				if(pClient->Initialize() != EDeviceInitializeResult_OK)
					m_bDeviceInit[(int)eDeviceInfo::eDevice_Client] = false;
				else
					m_bDeviceInit[(int)eDeviceInfo::eDevice_Client] = true;
				
			}
			else
			{
				//??
			}
		}

		
	
		
		CDeviceAxlDio* pDio = dynamic_cast<CDeviceAxlDio*>(CDeviceManager::GetDeviceByIndex(typeid(CDeviceAxlDio),(int)eIOInfo::eIOInfo_IO));
		
		if(pDio)
		{
			if(!pDio->IsInitialized())
			{
				if(pDio->Initialize() != EDeviceInitializeResult_OK)
					m_bDeviceInit[(int)eDeviceInfo::eDevice_IO] = false;
				else
					m_bDeviceInit[(int)eDeviceInfo::eDevice_IO] = true;

			}
			else
			{
		
			}


		}
		

		
		//RS-232 --> Tmp


		//MelSec
// 		bool bMelsec = false;
// 		do
// 		{
// 			if(CRavidMelsec::IsInitialized())
// 			{
// 				bMelsec = true;
// 				m_bDeviceInit[(int)eDeviceInfo::eDevice_PLC] = true;
// 				break;
// 			}
// 
// 			if(!CRavidMelsec::Initialize())
// 			{
// 				m_bDeviceInit[(int)eDeviceInfo::eDevice_PLC] = false;
// 				break;
// 
// 			}
// 				
// 
// 			Sleep(100);
// 
// 			if(!CRavidMelsec::Open(2))
// 			{
// 				m_bDeviceInit[(int)eDeviceInfo::eDevice_PLC] = false;
// 				break;
// 
// 			}
// 
// 			m_bDeviceInit[(int)eDeviceInfo::eDevice_PLC] = true;
// 			bMelsec = true;
// 		}
// 		while(false);



		bResult = true;

	} while (false);

	return bResult;
}

CEventHandlerBase::EEventHandlerCloseMethod CEventHandlerMain::OnClose()
{
	if(AfxMessageBox(_T("프로그램을 종료 하시겠습니까?"), MB_YESNO) == IDYES)
	{
		CSequenceManager::Stop();

		CSocketHandler* pSocketEvt = dynamic_cast<CSocketHandler*>(CEventHandlerManager::GetEventHandler((int)eHandler::eHandler_Socket));
		if (pSocketEvt)
		{
			pSocketEvt->StopThreadPcState();
			pSocketEvt->StopSocketThread();
		}

		//Stop Thread
		TerminateThread();

		
		MVSolTerminate(0);
		MVSolTerminate(1);

		//Terminate Device
		for(int  i = 0; i < (int)eDeviceInfo::eDeviceCount; i++)
		{

			//연결되있는 부분만 Terminate
			if(m_bDeviceInit[i])
				TerminateDevice((eDeviceInfo)i);

		
			bool bResult = false;


			CDeviceSocketMNETG* pMNETG = dynamic_cast<CDeviceSocketMNETG*>(CDeviceManager::GetDeviceByIndex(typeid(CDeviceSocketMNETG), 0));

			if(pMNETG != NULL)
			{
 				if(pMNETG->Terminate() == EDeviceInitializeResult_OK)
 				{
 // 					strLog.Format(_T("[Terminate] pSocketMNETG Terminate Success"));
 // 					CLogManager::Write(0, strLog);
 				}
 				else
 				{
 					bResult &= false;
 // 					strLog.Format(_T("[Terminate] pSocketMNETG Terminate Failed"));
 // 					CLogManager::Write(0, strLog);
 				}
			}
			else
			{
// 				strLog.Format(_T("[Terminate] pSocketMNETG == NULL"));
// 				CLogManager::Write(0, strLog);
			}

		}

		return EEventHandlerCloseMethod_Exit;
	}
	else
	{

		return EEventHandlerCloseMethod_DoNotExit;
	}

}

void CEventHandlerMain::OnTerminate()
{
}

bool CEventHandlerMain::StartDriverPerThread()
{
	bool bReturn = false;

	do
	{
		m_bDriverPer = true;

		CreateRavidThreadContext(pC)
		{
			while(m_bDriverPer)
			{
				
				m_csDriverPer.Lock();


				m_csDriverPer.Unlock();



				Sleep(1);
			}
		};
		CThreadHelper::Run(pC);

		m_pDriverPer = pC;

		CLogManager::Write(0, _T("[Thread] Driver Per Thread is Created!!!"));

		bReturn = true;
	}
	while(false);


	return bReturn;
}



void CEventHandlerMain::StopDriverPerThread()
{
	if(m_bDriverPer)
	{
		m_bDriverPer = false;

		if(m_pDriverPer)
		{
			CThreadHelper::Wait(m_pDriverPer, 1000);
		}
		m_pDriverPer = nullptr;
	}
}

bool CEventHandlerMain::StartFTPThread()
{
	bool bReturn = false;

	do
	{
		m_bFTP = true;

		CreateRavidThreadContext(pC)
		{
			while(m_bFTP)
			{

				m_csFTP.Lock();


				m_csFTP.Unlock();



				Sleep(1);
			}
		};
		CThreadHelper::Run(pC);

		m_pFTP = pC;

		CLogManager::Write(0, _T("[Thread] FTP Thread is Created!!!"));

		bReturn = true;
	}
	while(false);


	return bReturn;
}

void CEventHandlerMain::StopFTPThread()
{
	if(m_bFTP)
	{
		m_bFTP = false;

		if(m_pFTP)
		{
			CThreadHelper::Wait(m_pFTP, 1000);
		}
		m_pFTP = nullptr;
	}
}

bool CEventHandlerMain::StartResultMelsecThread()
{
	bool bReturn = false;

	do
	{
		m_bResultMelsec = true;

		CreateRavidThreadContext(pC)
		{
			while(m_bResultMelsec)
			{

				m_csResultMelsec.Lock();


				m_csResultMelsec.Unlock();



				Sleep(1);
			}
		};
		CThreadHelper::Run(pC);

		m_pResultMelsec = pC;

		CLogManager::Write(0, _T("[Thread] Result Melsec Thread is Created!!!"));

		bReturn = true;
	}
	while(false);


	return bReturn;
}

void CEventHandlerMain::StopResultMelsecThread()
{
	if(m_bResultMelsec)
	{
		m_bResultMelsec = false;

		if(m_pResultMelsec)
		{
			CThreadHelper::Wait(m_pResultMelsec, 1000);
		}
		m_pResultMelsec = nullptr;
	}
}

bool CEventHandlerMain::StartAliveThread()
{
	bool bReturn = false;

	do
	{
		m_bAlive = true;

		CreateRavidThreadContext(pC)
		{
			CPerformanceCounter cShortStopWatch;
			CPerformanceCounter cLongStopWatch;

			cShortStopWatch.Start();
			cLongStopWatch.Start();

			bool nLongAlive = 0;
			bool nShortAlive = 0;
			while(m_bAlive)
			{

				m_csAlive.Lock();


				CSocketHandler* pHandler = dynamic_cast<CSocketHandler*>(CEventHandlerManager::GetEventHandler((int)eHandler::eHandler_Socket));

				if (!pHandler)
					continue;;
				


				int nIndex = pHandler->GetSocket(0)->GetClientCount();
				if (nIndex == 2)
				{
					for (int i = 0; i < nIndex; ++i)
					{
						CString strIP = _T("");
						strIP = pHandler->GetSocket(0)->GetClientIP((long)i);

						if (strIP == _T("192.168.1.11"))
						{
							if (cShortStopWatch.GetElapsedTime() > 1000.)
							{


								if (!nShortAlive )
									nShortAlive = true;
								else
									nShortAlive = false;

								cShortStopWatch.Start();


								 WriteMelsecVisionIO(EAreaWriteB::EAreaB_Short_Alive, nShortAlive);

							}
							SetSocketState(0, true);
						}
						else if (strIP == _T("192.168.1.12"))
						{
							if (cLongStopWatch.GetElapsedTime() > 1000.)
							{
								cLongStopWatch.Start();

								if (!nLongAlive)
									nLongAlive = true;
								else
									nLongAlive = false;
								WriteMelsecVisionIO(EAreaWriteB::EAreaB_Long_Alive,
									nLongAlive);
							}
							
							
						}
						SetSocketState(1, true);
					}

				}
				else if (nIndex == 1)
				{
					for (int i = 0; i < nIndex; ++i)
					{
						CString strIP = _T("");
						strIP = pHandler->GetSocket(0)->GetClientIP((long)i);
					
						EAreaWriteB nData = strIP == _T("192.168.1.11") ? EAreaWriteB::EAreaB_Short_Alive : EAreaWriteB::EAreaB_Long_Alive;
						

						if (nData == EAreaWriteB::EAreaB_Short_Alive ? cShortStopWatch.GetElapsedTime() > 1000. : 
																		cLongStopWatch.GetElapsedTime() > 1000.)
						{


							if (nData == EAreaWriteB::EAreaB_Short_Alive ? !nShortAlive : !nLongAlive)
								nData == EAreaWriteB::EAreaB_Short_Alive ? nShortAlive = true : nLongAlive = true;
							else
								nData == EAreaWriteB::EAreaB_Short_Alive ? nShortAlive = false : nLongAlive = false;

							nData == EAreaWriteB::EAreaB_Short_Alive ? cShortStopWatch.Start() : cLongStopWatch.Start();
							
							WriteMelsecVisionIO(EAreaWriteB::EAreaB_Short_Alive, nData == EAreaWriteB::EAreaB_Short_Alive ?  nShortAlive : nLongAlive);

							nData == EAreaWriteB::EAreaB_Short_Alive ? SetSocketState(0,true) : SetSocketState(0, false);
							nData == EAreaWriteB::EAreaB_Long_Alive ? SetSocketState(1, true) : SetSocketState(1, false);
						}

					}
				}
				else if (nIndex == 0)
				{
					if (cShortStopWatch.GetElapsedTime() > 1000.)
					{

						cShortStopWatch.Start();


						WriteMelsecVisionIO(EAreaWriteB::EAreaB_Short_Alive, false);


						SetSocketState(0, false);
					}

					if (cLongStopWatch.GetElapsedTime() > 1000.)
					{
						cLongStopWatch.Start();

						WriteMelsecVisionIO(EAreaWriteB::EAreaB_Long_Alive,
							false);

						SetSocketState(1, false);
					}

					
				}


				
				
				

				m_csAlive.Unlock();



				Sleep(1);
			}
		};
		CThreadHelper::Run(pC);

		m_pAlive = pC;

		CLogManager::Write(0, _T("[Thread] Alive Thread is Created!!!"));

		bReturn = true;
	}
	while(false);


	return bReturn;
}

void CEventHandlerMain::StopAliveThread()
{
	if(m_bAlive)
	{
		m_bAlive = false;

		if(m_pAlive)
		{
			CThreadHelper::Wait(m_pAlive, 1000);
		}
		m_pAlive = nullptr;
	}
}

bool CEventHandlerMain::StartMelsecThread()
{
	bool bReturn = false;

	do
	{
		m_bMelsec = true;

		CreateRavidThreadContext(pC)
		{
			while(m_bMelsec)
			{

				

				CDeviceSocketMNETG* pMNETG = dynamic_cast<CDeviceSocketMNETG*>(CDeviceManager::GetDeviceByIndex(typeid(CDeviceSocketMNETG), 0));

				if(!pMNETG)
					continue;

				if(!pMNETG->IsInitialized())
					continue;

				m_csMelsec.Lock();

				//Read B
				pMNETG->RecvData((short)Dev_B, MELSEC_ADDRESS_READ_AEAR_B, sizeof(m_nRead_B_Area) / sizeof(short), m_nRead_B_Area);

				//Read W
				pMNETG->RecvData((short)Dev_W, MELSEC_ADDRESS_READ_AEAR_W, sizeof(m_nRead_W_Area) / sizeof(short), m_nRead_W_Area);

				//Write B
				//pMNETG->RecvData((short)Dev_B, MELSEC_ADDRESS_START_AEAR_B, sizeof(m_nWrite_B_Area) / sizeof(short), m_nWrite_B_Area);
				

				m_csMelsec.Unlock();



				Sleep(1);
			}
		};
		CThreadHelper::Run(pC);

		m_pMelsec = pC;

		CLogManager::Write(0, _T("[Thread] Melsec Thread is Created!!!"));

		bReturn = true;
	}
	while(false);


	return bReturn;
}

void CEventHandlerMain::StopMelsecThread()
{
	if(m_bMelsec)
	{
		m_bMelsec = false;

		if(m_pMelsec)
		{
			CThreadHelper::Wait(m_pMelsec, 1000);
		}
		m_pMelsec = nullptr;
	}
}

bool CEventHandlerMain::StartThreadPcState()
{
	bool bReturn = false;

	do
	{
		CreateRavidThreadContext(pContext)
		{
			m_bThreadPcState = true;
			while (m_bThreadPcState)
			{
				ResponcePcState();

				Sleep(PC_STATE_INTERVAL);
			}
		};
		CThreadHelper::Run(pContext);
		m_pThreadPcState = pContext;

		bReturn = true;
	} while (false);
	return bReturn;
}

void CEventHandlerMain::StopThreadPcState()
{
	if (m_bThreadPcState)
	{
		m_bThreadPcState = false;

		if (m_pThreadPcState)
		{
			CThreadHelper::Wait(m_pThreadPcState, 3000);
		}
	}

}

bool CEventHandlerMain::ResponcePcState()
{
	bool bRet = false;
	word wCurTemp = 0;
	CString strCurVersion = _T("");
	CStringA	strA;
	word wPcState[DF_PC_STATE_COUNT];
	char chVersion[(DF_PC_STATE_COUNT - 1) * 2];
	ZeroMemory(wPcState, sizeof(word) * DF_PC_STATE_COUNT);
	ZeroMemory(chVersion, sizeof(char) * (DF_PC_STATE_COUNT - 1) * 2);

	do
	{
		wCurTemp = theApp.GetPcTemp();
		strCurVersion = theApp.GetVerStr();
		if ((wCurTemp != m_wPreTemplature) || (strCurVersion.Compare(m_strPreVersion) != 0))
		{
			m_wPreTemplature = wCurTemp;
			m_strPreVersion = strCurVersion;

			wPcState[0] = wCurTemp;
			strA = strCurVersion;
			sprintf(chVersion, "%s", strA.GetBuffer());
			CopyMemory(&wPcState[1], chVersion, strCurVersion.GetLength() + 1);
			WritePcStateData(EAreaWriteW::EAraeW_Server_State, (short*)wPcState, DF_PC_STATE_COUNT);

			DBGPRINT(_T("Server Temp : %.2f, Version : %s\r\n"), (double)wCurTemp / 10., strCurVersion);
		}
		//pSocketEvt->WritePcState(EInterface::EInterface_CurPcState, theApp.GetPcTemp(), theApp.GetVerStr());

		bRet = true;
	} while (false);

	return bRet;
}

bool CEventHandlerMain::TerminateDevice(eDeviceInfo nIndex)
{
	bool bResult = false;
	do
	{
		if (m_bDeviceInit[(int)nIndex])
		{
			switch(nIndex)
			{
			case eDeviceInfo::eDevice_Client:
				break;
			case eDeviceInfo::eDevice_MasterServer:
				break;
			case eDeviceInfo::eDevice_IO:
				break;

			case eDeviceInfo::eDevice_PLC:
				break;
			case eDeviceInfo::eDeviceCount:
				break;
			default:
				break;
			}
		}
		
		bResult = true;
	}
	while(false);

	return bResult;
}

void CEventHandlerMain::RunWriteResult()
{
	CSocketHandler* pSocketEvt = dynamic_cast<CSocketHandler*>(CEventHandlerManager::GetEventHandler((int)eHandler::eHandler_Socket));
	GLASS_DATA nData;

	do 
	{
		if (!pSocketEvt)
			break;

		nData.Clear();
		nData = pSocketEvt->ReadInspectResultData(0);

		theApp.GetEvtMain()->WriteMelsecShortData(nData);

		nData.Clear();
		nData = pSocketEvt->ReadInspectResultData(1);

		theApp.GetEvtMain()->WriteMelsecLongData(nData);
	} while (false);
}

void CEventHandlerMain::ClearAlarmBit(const GLASS_DATA::ePacketClinetType& nID)
{
	switch (nID)
	{
	case GLASS_DATA::ePacketClinetType::eClient_Short:
	{
		WriteMelsecVisionIO(EAreaWriteB::EAreaB_Short_Ok, false);
		WriteMelsecVisionIO(EAreaWriteB::EAreaB_Short_Ng, false);
		WriteMelsecVisionIO(EAreaWriteB::EAreaB_Short_Alarm, false);

		WriteMelsecVisionIO(EAreaWriteB::EAreaB_Short_Chipping_Alram_Left, false);
		WriteMelsecVisionIO(EAreaWriteB::EAreaB_Short_Chipping_Alram_Right, false);
		WriteMelsecVisionIO(EAreaWriteB::EAreaB_Short_Crack_Alram_Left, false);
		WriteMelsecVisionIO(EAreaWriteB::EAreaB_Short_Crack_Alram_Right, false);

		break;
	}
	case GLASS_DATA::ePacketClinetType::eClient_Long:
	{
		WriteMelsecVisionIO(EAreaWriteB::EAreaB_Long_Ok, false);
		WriteMelsecVisionIO(EAreaWriteB::EAreaB_Long_Ng, false);
		WriteMelsecVisionIO(EAreaWriteB::EAreaB_Long_Alarm, false);

		WriteMelsecVisionIO(EAreaWriteB::EAreaB_Long_Crack_Alram_Left, false);
		WriteMelsecVisionIO(EAreaWriteB::EAreaB_Long_Crack_Alram_Right, false);
		WriteMelsecVisionIO(EAreaWriteB::EAreaB_Long_Chipping_Alram_Left, false);
		WriteMelsecVisionIO(EAreaWriteB::EAreaB_Long_Chipping_Alram_Right, false);
		WriteMelsecVisionIO(EAreaWriteB::EAreaB_Long_CCut_Lenght_Alram_TopSide_T, false);
		WriteMelsecVisionIO(EAreaWriteB::EAreaB_Long_CCut_Lenght_Alram_TopSide_B, false);
		WriteMelsecVisionIO(EAreaWriteB::EAreaB_Long_CCut_Lenght_Alram_BtmSide_T, false);
		WriteMelsecVisionIO(EAreaWriteB::EAreaB_Long_CCut_Lenght_Alram_BtmSide_B, false);
		WriteMelsecVisionIO(EAreaWriteB::EAreaB_Long_SideChipping_Alram, false);
		WriteMelsecVisionIO(EAreaWriteB::EAreaB_Long_TopChamfer_Alram, false);
		WriteMelsecVisionIO(EAreaWriteB::EAreaB_Long_BottomChamfer_Alram, false);
		break;
	}
	default:
		break;
	}

}

bool CEventHandlerMain::CheckResultNg(const GLASS_DATA::ePacketClinetType& nID, const GLASS_DATA& nData)
{
	bool bTotalResultNg = false;

	switch (nID)
	{
	case GLASS_DATA::ePacketClinetType::eClient_Short:
	{
		if (nData.sCrack_Data[0].lChippingCnt != 0)
		{
			WriteMelsecVisionIO(EAreaWriteB::EAreaB_Short_Chipping_Alram_Left, true);
			CLogManager::Write(0, _T("[Seq.][Short] =====  EAreaB_Short_Chipping_Alram_Left : NG  ====="));
			bTotalResultNg = true;
		}

		if (nData.sCrack_Data[0].lCrackCnt != 0)
		{
			WriteMelsecVisionIO(EAreaWriteB::EAreaB_Short_Crack_Alram_Left, true);
			CLogManager::Write(0, _T("[Seq.][Short] =====  EAreaB_Short_Crack_Alram_Left : NG  ====="));
			bTotalResultNg = true;
		}

		if (nData.sCrack_Data[1].lChippingCnt != 0)
		{
			WriteMelsecVisionIO(EAreaWriteB::EAreaB_Short_Chipping_Alram_Right, true);
			CLogManager::Write(0, _T("[Seq.][Short] =====  EAreaB_Short_Chipping_Alram_Right : NG  ====="));
			bTotalResultNg = true;
		}

		if (nData.sCrack_Data[1].lCrackCnt != 0)
		{
			WriteMelsecVisionIO(EAreaWriteB::EAreaB_Short_Crack_Alram_Right, true);
			CLogManager::Write(0, _T("[Seq.][Short] =====  EAreaB_Short_Crack_Alram_Right : NG  ====="));
			bTotalResultNg = true;
		}
		if (nData.sCrack_Data[0].lParticleCnt != 0)
		{
			//WriteMelsecVisionIO(EAreaWriteB::EAreaB_Short_Chipping_Alram_Right, true);
			CLogManager::Write(0, _T("[Seq.][Short] =====  EAreaB_Short_Particle_Alram_Left (%d) : NG  ====="), nData.sCrack_Data[0].lParticleCnt);
			bTotalResultNg = true;
		}

		if (nData.sCrack_Data[1].lParticleCnt != 0)
		{
			//WriteMelsecVisionIO(EAreaWriteB::EAreaB_Short_Crack_Alram_Right, true);
			CLogManager::Write(0, _T("[Seq.][Short] =====  EAreaB_Short_Particle_Alram_Right (%d) : NG  ====="), nData.sCrack_Data[1].lParticleCnt);
			bTotalResultNg = true;
		}
		if (nData.sCrack_Data[0].lScreachCnt != 0)
		{
			//WriteMelsecVisionIO(EAreaWriteB::EAreaB_Short_Chipping_Alram_Right, true);
			CLogManager::Write(0, _T("[Seq.][Short] =====  EAreaB_Short_Screach_Alram_Left (%d) : NG  ====="), nData.sCrack_Data[0].lScreachCnt);
			bTotalResultNg = true;
		}

		if (nData.sCrack_Data[1].lScreachCnt != 0)
		{
			//WriteMelsecVisionIO(EAreaWriteB::EAreaB_Short_Crack_Alram_Right, true);
			CLogManager::Write(0, _T("[Seq.][Short] =====  EAreaB_Short_Screach_Alram_Right (%d) : NG  ====="), nData.sCrack_Data[1].lScreachCnt);
			bTotalResultNg = true;
		}
		break;
	}
	case GLASS_DATA::ePacketClinetType::eClient_Long:
	{
		/*
		EAreaB_Long_Crack_Alram_Left = 0x0120,
		EAreaB_Long_Crack_Alram_Right = 0x0121,
		EAreaB_Long_Chipping_Alram_Left = 0x0130,
		EAreaB_Long_Chipping_Alram_Right = 0x0131,
		EAreaB_Long_CCut_Lenght_Alram_TopSide_T = 0x0140,
		EAreaB_Long_CCut_Lenght_Alram_TopSide_B = 0x0141,
		EAreaB_Long_CCut_Lenght_Alram_BtmSide_T = 0x0142,
		EAreaB_Long_CCut_Lenght_Alram_BtmSide_B = 0x0143,
		EAreaB_Long_SideChipping_Alram = 0x0150,
		EAreaB_Long_TopChamfer_Alram = 0x0160,
		EAreaB_Long_BottomChamfer_Alram = 0x0170,
		*/
		if (nData.sCrack_Data[0].lCrackCnt != 0)
		{
			WriteMelsecVisionIO(EAreaWriteB::EAreaB_Long_Crack_Alram_Left, true);
			CLogManager::Write(0, _T("[Seq.][Long] =====  EAreaB_Long_Crack_Alram_Left : NG  ====="));
			bTotalResultNg = true;
		}
		if (nData.sCrack_Data[1].lCrackCnt != 0)
		{
			WriteMelsecVisionIO(EAreaWriteB::EAreaB_Long_Crack_Alram_Right, true);
			CLogManager::Write(0, _T("[Seq.][Long] =====  EAreaB_Long_Crack_Alram_Right : NG  ====="));
			bTotalResultNg = true;
		}

		if (nData.sCrack_Data[0].lChippingCnt != 0)
		{
			WriteMelsecVisionIO(EAreaWriteB::EAreaB_Long_Chipping_Alram_Left, true);
			CLogManager::Write(0, _T("[Seq.][Long] =====  EAreaB_Long_Chipping_Alram_Left : NG  ====="));
			bTotalResultNg = true;
		}

		if (nData.sCrack_Data[1].lChippingCnt != 0)
		{
			WriteMelsecVisionIO(EAreaWriteB::EAreaB_Long_Chipping_Alram_Right, true);
			CLogManager::Write(0, _T("[Seq.][Long] =====  EAreaB_Long_Chipping_Alram_Right : NG  ====="));
			bTotalResultNg = true;
		}

		if (nData.sChamfer_Data[0].lCcutTopNgCnt != 0)
		{
			WriteMelsecVisionIO(EAreaWriteB::EAreaB_Long_CCut_Lenght_Alram_TopSide_T, true);
			CLogManager::Write(0, _T("[Seq.][Long] =====  EAreaB_Long_CCut_Lenght_Alram_TopSide_T : NG  ====="));
			bTotalResultNg = true;
		}

		if (nData.sChamfer_Data[0].lCcutBtmNgCnt != 0)
		{
			WriteMelsecVisionIO(EAreaWriteB::EAreaB_Long_CCut_Lenght_Alram_TopSide_B, true);
			CLogManager::Write(0, _T("[Seq.][Long] =====  EAreaB_Long_CCut_Lenght_Alram_TopSide_B : NG  ====="));
			bTotalResultNg = true;
		}

		if (nData.sChamfer_Data[1].lCcutTopNgCnt != 0)
		{
			WriteMelsecVisionIO(EAreaWriteB::EAreaB_Long_CCut_Lenght_Alram_BtmSide_T, true);
			CLogManager::Write(0, _T("[Seq.][Long] =====  EAreaB_Long_CCut_Lenght_Alram_TopSide_T : NG  ====="));
			bTotalResultNg = true;
		}

		if (nData.sChamfer_Data[0].lCcutBtmNgCnt != 0)
		{
			WriteMelsecVisionIO(EAreaWriteB::EAreaB_Long_CCut_Lenght_Alram_BtmSide_B, true);
			CLogManager::Write(0, _T("[Seq.][Long] =====  EAreaB_Long_CCut_Lenght_Alram_TopSide_B : NG  ====="));
			bTotalResultNg = true;
		}

		if (nData.sSide_Data.lSideChippingCnt != 0)
		{
			WriteMelsecVisionIO(EAreaWriteB::EAreaB_Long_SideChipping_Alram, true);
			CLogManager::Write(0, _T("[Seq.][Long] =====  EAreaB_Long_SideChipping_Alram : NG  ====="));
			bTotalResultNg = true;
		}

		if (nData.sChamfer_Data[0].lGrindNgCnt != 0)
		{
			WriteMelsecVisionIO(EAreaWriteB::EAreaB_Long_TopChamfer_Alram, true);
			CLogManager::Write(0, _T("[Seq.][Long] =====  EAreaB_Long_TopChamfer_Alram : NG  ====="));
			bTotalResultNg = true;
		}

		if (nData.sChamfer_Data[1].lGrindNgCnt != 0)
		{
			WriteMelsecVisionIO(EAreaWriteB::EAreaB_Long_BottomChamfer_Alram, true);
			CLogManager::Write(0, _T("[Seq.][Long] =====  EAreaB_Long_BottomChamfer_Alram : NG  ====="));
			bTotalResultNg = true;
		}

		if (nData.sCrack_Data[0].lParticleCnt != 0)
		{
			//WriteMelsecVisionIO(EAreaWriteB::EAreaB_Short_Chipping_Alram_Right, true);
			CLogManager::Write(0, _T("[Seq.][Long] =====  EAreaB_Long_Particle_Alram_Left (%d) : NG  ====="), nData.sCrack_Data[0].lParticleCnt);
			bTotalResultNg = true;
		}

		if (nData.sCrack_Data[1].lParticleCnt != 0)
		{
			//WriteMelsecVisionIO(EAreaWriteB::EAreaB_Short_Crack_Alram_Right, true);
			CLogManager::Write(0, _T("[Seq.][Long] =====  EAreaB_Long_Particle_Alram_Right (%d) : NG  ====="), nData.sCrack_Data[1].lParticleCnt);
			bTotalResultNg = true;
		}
		if (nData.sCrack_Data[0].lScreachCnt != 0)
		{
			//WriteMelsecVisionIO(EAreaWriteB::EAreaB_Short_Chipping_Alram_Right, true);
			CLogManager::Write(0, _T("[Seq.][Long] =====  EAreaB_Long_Screach_Alram_Left (%d) : NG  ====="), nData.sCrack_Data[0].lScreachCnt);
			bTotalResultNg = true;
		}

		if (nData.sCrack_Data[1].lScreachCnt != 0)
		{
			//WriteMelsecVisionIO(EAreaWriteB::EAreaB_Short_Crack_Alram_Right, true);
			CLogManager::Write(0, _T("[Seq.][Long] =====  EAreaB_Long_Screach_Alram_Right (%d) : NG  ====="), nData.sCrack_Data[1].lScreachCnt);
			bTotalResultNg = true;
		}

		break;
	}
	default:
		break;
	}

	return bTotalResultNg;
}

void CEventHandlerMain::SetLogDateTime(int nType)
{
	CTime tm = CTime::GetCurrentTime();
	m_strLogDate[nType].Format(_T("%04d%02d%02d"), tm.GetYear(), tm.GetMonth(), tm.GetDay());
	m_strLogTime[nType].Format(_T("%02d%02d%02d"), tm.GetHour(), tm.GetMinute(), tm.GetSecond());
	m_strLogTime2[nType].Format(_T("%02d:%02d:%02d"), tm.GetHour(), tm.GetMinute(), tm.GetSecond());
	m_strYearMonth[nType].Format(_T("%04d%02d"), tm.GetYear(), tm.GetMonth());
}

void CEventHandlerMain::SetLogTime(int nType)
{
	CTime tm = CTime::GetCurrentTime();
	m_strLogTime[nType].Format(_T("%02%02d%02d"), tm.GetHour(), tm.GetMinute(), tm.GetSecond());
	m_strLogTime2[nType].Format(_T("%02:%02d:%02d"), tm.GetHour(), tm.GetMinute(), tm.GetSecond());
}
