#include "stdafx.h"
#include "DeviceMVSolRS232C.h"

CDeviceMVSolRS232C::CDeviceMVSolRS232C()
{
	ZeroMemory(m_cPacketSirial, sizeof(m_cPacketSirial));
	m_nPacketsize = 0;
	m_bPacketStart = false;
	
	
	//SetMVSolParam(EMVSolCmd_CountClear, true, 1);
}


CDeviceMVSolRS232C::~CDeviceMVSolRS232C()
{
}

bool CDeviceMVSolRS232C::SetMVSolBoard(int nDevNo, EMVSolCommand eCommand, long dwInData, EMVSol_EReadAndWrite eRW/* = EMVSol_EReadAndWrite_Write*/, int nPositionNo/* = 0*/, EMVSol_EncoderType eType/* = EMVSol_EncoderType_DIFF*/, EMVSol_StartDI eDI/* = EMVSol_StartDI_HIGH*/, EMVSol_AxisCh eAxisXCh/* = EMVSol_AxisCh0*/, EMVSol_AxisCh eAxisYCh/* = EMVSol_AxisCh0*/, EMVSol_OutTrgCh eOutTrg)
{
	
	bool bReturn = false;
	m_csSendLock.Lock();

	do
	{
		CPacket sSendPacket;

		CDeviceRS232C* pRs232c = dynamic_cast<CDeviceRS232C*>(CDeviceManager::GetDeviceByObjectID(typeid(CDeviceRS232C), nDevNo));
		if(!pRs232c)
			break;

		bool bMagicCode[9] = { false };
		int nMagicCodeCount = 0;

		WORD wAddress = 0;
		long dwData = 0;

		char sAddress[2];
		ZeroMemory(sAddress, sizeof(sAddress));
		char sData[4];
		ZeroMemory(sData, sizeof(sData));

		switch(eCommand)
		{
		case EMVSolCommand_SetEncoderResolution:
			{
				wAddress = EncoderResolution;
				dwData = dwInData;
				memcpy(sAddress, &wAddress, sizeof(wAddress));
				memcpy(sData, &dwData, sizeof(dwData));
			}
			break;
		case EMVSolCommand_TriggerSetting:
			{
				wAddress = TriggerSetting;
				dwData = eType | eAxisYCh << 4 | eAxisXCh << 8 | eDI << 12;
				memcpy(sAddress, &wAddress, sizeof(wAddress));
				memcpy(sData, &dwData, sizeof(dwData));
			}
			break;
		case EMVSolCommand_TriggerSelOutChWidth:
			{
				wAddress = TriggerOutChWidth;
				dwData = dwInData;
				dwData = eOutTrg | dwData << 4;                     //// 수정
				memcpy(sAddress, &wAddress, sizeof(wAddress));
				memcpy(sData, &dwData, sizeof(dwData));
			}
			break;
		case EMVSolCommand_StrobeSelOutChWidth:
			{
				wAddress = StrobeOutChWidth;
				dwData = dwInData;
				dwData = (dwData << 4) | nPositionNo;
				memcpy(sAddress, &wAddress, sizeof(wAddress));
				memcpy(sData, &dwData, sizeof(dwData));
			}
			break;
		case EMVSolCommand_TriggerEnable_X:
			{
				wAddress = StartAxisXEnableAdd + (0x0004 * nPositionNo);
				dwData = dwInData;
				memcpy(sAddress, &wAddress, sizeof(wAddress));
				memcpy(sData, &dwData, sizeof(dwData));
			}
			break;
		case EMVSolCommand_TriggerEnable_Y:
			{
				wAddress = StartAxisYEnableAdd + (0x0004 * nPositionNo);
				dwData = dwInData;
				memcpy(sAddress, &wAddress, sizeof(wAddress));
				memcpy(sData, &dwData, sizeof(dwData));
			}
			break;
		case EMVSolCommand_TriggerPosition_X:
			{
				wAddress = StartAxisXPositionAdd + (0x0004 * nPositionNo);
				dwData = dwInData + EncoderPulseZero;
				memcpy(sAddress, &wAddress, sizeof(wAddress));
				memcpy(sData, &dwData, sizeof(dwData));
			}
			break;
		case EMVSolCommand_TriggerPosition_Y:
			{
				wAddress = StartAxisYPositionAdd + (0x0004 * nPositionNo);
				dwData = dwInData + EncoderPulseZero;
				memcpy(sAddress, &wAddress, sizeof(wAddress));
				memcpy(sData, &dwData, sizeof(dwData));
			}
			break;
		case EMVSolCommand_TriggerInPositionOffset_X:
			{
				wAddress = StartAxisXOffsetAdd + (0x0004 * nPositionNo);
				dwData = dwInData;
				memcpy(sAddress, &wAddress, sizeof(wAddress));
				memcpy(sData, &dwData, sizeof(dwData));
			}
			break;
		case EMVSolCommand_TriggerInPositionOffset_Y:
			{
				wAddress = StartAxisYOffsetAdd + (0x0004 * nPositionNo);
				dwData = dwInData;
				memcpy(sAddress, &wAddress, sizeof(wAddress));
				memcpy(sData, &dwData, sizeof(dwData));
			}
			break;
		case EMVSolCommand_ClearEndcoder:
			{
				wAddress = SetClearCurrentPos;
				dwData = dwInData;
				memcpy(sAddress, &wAddress, sizeof(wAddress));
				memcpy(sData, &dwData, sizeof(dwData));
			}
			break;
		case EMVSolCommand_ClearCount:
			{
				wAddress = SetClearCount;
				dwData = dwInData;
				memcpy(sAddress, &wAddress, sizeof(wAddress));
				memcpy(sData, &dwData, sizeof(dwData));
			}
			break;
		case EMVSolCommand_SetVirtualEncodeCh0:
			{
				wAddress = SetVirtualEnCoderCH0;
				dwData = dwInData;
				memcpy(sAddress, &wAddress, sizeof(wAddress));
				memcpy(sData, &dwData, sizeof(dwData));
			}
			break;
		case EMVSolCommand_SetVirtualEncodeCh1:
			{
				wAddress = SetVirtualEnCoderCH1;
				dwData = dwInData;
				memcpy(sAddress, &wAddress, sizeof(wAddress));
				memcpy(sData, &dwData, sizeof(dwData));
			}
			break;
		case EMVSolCommand_SetLiveModeTrigger:
			{
				wAddress = CameraLive;
				dwData = dwInData;
				memcpy(sAddress, &wAddress, sizeof(wAddress));
				memcpy(sData, &dwData, sizeof(dwData));
			}
			break;
		case EMVSolCommand_SetLiveModeTriggerInterval:
			{
				wAddress = CameraLiveInterval;
				dwData = dwInData;
				memcpy(sAddress, &wAddress, sizeof(wAddress));
				memcpy(sData, &dwData, sizeof(dwData));
			}
			break;
		case EMVSolCommand_SetLiveModeTriggerStrobeDelay:
			{
				wAddress = CameraLiveStrobeDelay;
				dwData = dwInData;
				memcpy(sAddress, &wAddress, sizeof(wAddress));
				memcpy(sData, &dwData, sizeof(dwData));
			}
			break;
		case EMVSolCommand_SetManualTrigger:
			{
				wAddress = CameraGrab;
				dwData = dwInData;
				memcpy(sAddress, &wAddress, sizeof(wAddress));
				memcpy(sData, &dwData, sizeof(dwData));
			}
			break;
		case EMVSolCommand_SetSaveParam:
			{
				wAddress = SaveParamMVSol;
				dwData = dwInData;
				memcpy(sAddress, &wAddress, sizeof(wAddress));
				memcpy(sData, &dwData, sizeof(dwData));
			}
			break;

		case EMVSolCommand_GetCurrentPositionX:
			{
				wAddress = GetCurrentPositionX;
				dwData = dwInData;
				memcpy(sAddress, &wAddress, sizeof(wAddress));
				memcpy(sData, &dwData, sizeof(dwData));
			}
			break;

		case EMVSolCommand_GetCurrentPositionY:
			{
				wAddress = GetCurrentPositionY;
				dwData = dwInData;
				memcpy(sAddress, &wAddress, sizeof(wAddress));
				memcpy(sData, &dwData, sizeof(dwData));
			}
			break;

		case EMVSolCommand_GetDICount:
			{
				wAddress = GetDICount;
				dwData = dwInData;
				memcpy(sAddress, &wAddress, sizeof(wAddress));
				memcpy(sData, &dwData, sizeof(dwData));
			}
			break;

		case EMVSolCommand_GetTriggerCount:
			{
				wAddress = GetTriggerCount;
				dwData = dwInData;
				memcpy(sAddress, &wAddress, sizeof(wAddress));
				memcpy(sData, &dwData, sizeof(dwData));
			}
			break;

		case EMVSolCommand_GetStrobeCount:
			{
				wAddress = GetStrobeCount;
				dwData = dwInData;
				memcpy(sAddress, &wAddress, sizeof(wAddress));
				memcpy(sData, &dwData, sizeof(dwData));
			}
			break;
		default:
			break;
		}

		char cCheckSum;
		ZeroMemory(&cCheckSum, sizeof(cCheckSum));
		char cRW;
		switch(eRW)
		{
		case EMVSol_EReadAndWrite_Read:
			cRW = READ;
			break;
		case EMVSol_EReadAndWrite_Write:
			cRW = WRITE;
			break;
		default:
			break;
		}

		cCheckSum = cRW + sAddress[0] + sAddress[1] + sData[0] + sData[1] + sData[2] + sData[3] + STATE;

		char sTemp[9] = { cRW, sAddress[0], sAddress[1], sData[0], sData[1], sData[2], sData[3], STATE, cCheckSum };

		for(int i = 0; i < 9; ++i)
		{
			if(sTemp[i] == 0x02 || sTemp[i] == 0x03 || sTemp[i] == 0x7D)
			{
				sTemp[i] = sTemp[i] ^ 0x20;
				bMagicCode[i] = true;
				nMagicCodeCount++;
			}
		}

		char pSendData[2048];
		size_t stLangth = 11 + nMagicCodeCount;


		pSendData[0] = STX;

		if(nMagicCodeCount > 0)
		{
			int nCheckSumIndex = 0;
			int nCount = 0;
			for(int i = 0; i < 9; ++i)
			{
				if(bMagicCode[i] == true)
				{
					pSendData[1 + i + nCount] = UNIQUECODE;
					pSendData[2 + i + nCount] = sTemp[i];
					nCount++;
				}
				else
				{
					pSendData[1 + i + nCount] = sTemp[i];
				}
			}
		}
		else
		{
			memcpy(pSendData + 1, &sTemp, sizeof(sTemp));
		}

		pSendData[11 + nMagicCodeCount - 1] = ETX;

		bReturn = sSendPacket.SetData(pSendData, stLangth);
		if(pRs232c->Send(sSendPacket) != ECommSendResult_OK)
			bReturn &= false;
	}
	while(false);

	m_csSendLock.Unlock();

	return bReturn;
}

void CDeviceMVSolRS232C::OnReceivingPacket(CPacket * pPacket, Device::CDeviceBase * pDevice)
{
	do
	{
		int nObjectID = pDevice->GetObjectID();

		if(nObjectID == 0)
			break;

		if(!pPacket) break;

		if(!pDevice) break;

		CDeviceRS232C* pRS232c = dynamic_cast<CDeviceRS232C*>(pDevice);
		if(pRS232c)
		{
			if(!pRS232c->IsInitialized()) break;

			CString strClass = pDevice->GetClassNameStr();
			if(strClass.IsEmpty()) break;

			long nDeviceObjectID = pDevice->GetObjectID();


			if(!strClass.CompareNoCase(_T("Ravid::Device::CDeviceRS232C")) && nDeviceObjectID == 1)
			{


				size_t stLength;
				char* pPacketData = nullptr;
				pPacketData = (char*)pPacket->GetData(stLength);

				if(pPacketData)
				{
					bool bCheckMagic = false;
					for(int i = 0; i < stLength; ++i)
					{
						if(pPacketData[i] == 0x02)
						{
							m_nPacketsize = 0;
							m_bPacketStart = true;
						}

						if(m_bPacketStart)
						{
							m_cPacketSirial[m_nPacketsize] = pPacketData[i];
							m_nPacketsize++;
						}

						if(pPacketData[i] == 0x03)
						{
							if(m_nPacketsize < 11)
								break;

							WORD wAddress = 0;
							long dwData = 0;

							//Create Recieve Packet Total Code
							char* pTemp = new char[m_nPacketsize];
							memcpy(pTemp, m_cPacketSirial, (sizeof(char) * m_nPacketsize));

							int nInData = 0;
							for(int i = 0; i < m_nPacketsize; ++i)
							{
								if(pTemp[i] == 0x7D)
								{
									bCheckMagic = true;
									continue;
								}

								if(bCheckMagic)
								{
									m_cPacketSirial[nInData] = pTemp[i] ^ 0x20;
									bCheckMagic = false;
								}
								else
								{
									m_cPacketSirial[nInData] = pTemp[i];
								}
								nInData++;
							}

							//Copy Address & Data
							memcpy(&wAddress, m_cPacketSirial + 2, (sizeof(char) * 2));
							memcpy(&dwData, m_cPacketSirial + 4, (sizeof(char) * 4));

							CString strMsg, strData;

							bool bLog = false;
							if(EUserType_Root == CAuthorityManager::GetCurrentUserType())
								bLog = true;

							switch(wAddress)
							{
							case EncoderResolution:
								{
									strMsg.Format(_T("[Recieve MVSol1] EncoderResolution : Address [ 0x%04X ] Pulse/Unit [ %ld ]"), (int)wAddress, (long)dwData);
									//CLogManager::Write(0, strMsg);
								}
								break;
							case TriggerSetting:
								{
									strMsg.Format(_T("[Recieve MVSol1] TriggerSetting : Address [ 0x%04X ] Data [ %ld ]"), (int)wAddress, (long)dwData);
									//CLogManager::Write(0, strMsg);
								}
								break;
							case TriggerOutChWidth:
								{
									strMsg.Format(_T("[Recieve MVSol1] TriggerOutChWidth : Address [ 0x%04X ] Data [ %ld ]"), (int)wAddress, (long)dwData);
									//CLogManager::Write(0, strMsg);
								}
								break;
							case StrobeOutChWidth:
								{
									strMsg.Format(_T("[Recieve MVSol1] StrobeOutChWidth : Address [ 0x%04X ] Data [ %ld ]"), (int)wAddress, (long)dwData);
									//CLogManager::Write(0, strMsg);
								}
								break;
							case SetClearCurrentPos:
								{
									strMsg.Format(_T("[Recieve MVSol1] SetClearCurrentPos : Address [ 0x%04X ] Data [ %ld ]"), (int)wAddress, (long)dwData);
									//CLogManager::Write(0, strMsg);
								}
								break;
							case SetVirtualEnCoderCH0:
								{
									strMsg.Format(_T("[Recieve MVSol1] SetVirtualEnCoderCH0 : Address [ 0x%04X ] Data [ %ld ]"), (int)wAddress, (long)dwData);
									//CLogManager::Write(0, strMsg);
								}
								break;
							case SetVirtualEnCoderCH1:
								{
									strMsg.Format(_T("[Recieve MVSol1] SetVirtualEnCoderCH1 : Address [ 0x%04X ] Data [ %ld ]"), (int)wAddress, (long)dwData);
									//CLogManager::Write(0, strMsg);
								}
								break;
							case CameraLive:
								{
									strMsg.Format(_T("[Recieve MVSol1] CameraLive : Address [ 0x%04X ] Data [ %ld ]"), (int)wAddress, (long)dwData);
									//CLogManager::Write(0, strMsg);
								}
								break;
							case CameraLiveInterval:
								{
									strMsg.Format(_T("[Recieve MVSol1] CameraLiveInterval : Address [ 0x%04X ] Data [ %ld ]"), (int)wAddress, (long)dwData);
									//CLogManager::Write(0, strMsg);
								}
								break;
							case CameraLiveStrobeDelay:
								{
									strMsg.Format(_T("[Recieve MVSol1] CameraLiveStrobeDelay : Address [ 0x%04X ] Data [ %ld ]"), (int)wAddress, (long)dwData);
									//CLogManager::Write(0, strMsg);
								}
								break;
							case CameraGrab:
								{
									strMsg.Format(_T("[Recieve MVSol1] CameraGrab : Address [ 0x%04X ] Data [ %ld ]"), (int)wAddress, (long)dwData);
									//CLogManager::Write(0, strMsg);
								}
								break;
							case GetCurrentPositionX:
								{
									dwData = dwData - EncoderPulseZero;
									bLog = false;
									SetMVSolBoard(nDeviceObjectID, EMVSolCommand_GetCurrentPositionX, 0, EMVSol_EReadAndWrite_Read);
								}
								break;
							case GetCurrentPositionY:
								{
									dwData = dwData - EncoderPulseZero;
									bLog = false;
									SetMVSolBoard(nDeviceObjectID, EMVSolCommand_GetCurrentPositionY, 0, EMVSol_EReadAndWrite_Read);
								}
								break;
							case GetDICount:
								{
									bLog = false;
									SetMVSolBoard(nDeviceObjectID, EMVSolCommand_GetDICount, 0, EMVSol_EReadAndWrite_Read);
								}
								break;
							case GetTriggerCount:
								{
									bLog = false;
									SetMVSolBoard(nDeviceObjectID, EMVSolCommand_GetTriggerCount, 0, EMVSol_EReadAndWrite_Read);
								}
								break;
							case GetStrobeCount:
								{
									bLog = false;
									SetMVSolBoard(nDeviceObjectID, EMVSolCommand_GetStrobeCount, 0, EMVSol_EReadAndWrite_Read);
								}
								break;
							case SaveParamMVSol:
								{
									strMsg.Format(_T("[Recieve MVSol1] SaveParamMVSol : Address [ 0x%04X ] Data [ %ld ]"), (int)wAddress, (long)dwData);
									//CLogManager::Write(0, strMsg);
								}
								break;
							default:
								{
									dwData = dwData - EncoderPulseZero;
									strMsg.Format(_T("[Recieve MVSol1] PositionSettingData : Address [ 0x%04X ] Pulse/Unit [ %ld ]"), (int)wAddress, (long)dwData);
									//CLogManager::Write(0, strMsg);
								}
								break;
							}

							if(bLog)
								CLogManager::Write(0, strMsg);

							m_nPacketsize = 0;
							m_bPacketStart = false;

							if(pTemp)
							{
								delete[] pTemp;
								pTemp = NULL;
							}
						}
					}
				}
			}

		}
	}
	while(false);
}


void CDeviceMVSolRS232C::SetEnableTrgOut(int nDevNo)
{
	SetMVSolBoard(0, EMVSolCommand_TriggerSetting, 0, EMVSol_EReadAndWrite_Write, 0, EMVSol_EncoderType_DIFF, EMVSol_StartDI_LOW, EMVSol_AxisCh0, EMVSol_AxisCh0, EMVSol_OutTrgCh0);

	Sleep(100);

	SetMVSolBoard(0, EMVSolCommand_TriggerSetting, 0, EMVSol_EReadAndWrite_Write, 0, EMVSol_EncoderType_DIFF, EMVSol_StartDI_HIGH, EMVSol_AxisCh0, EMVSol_AxisCh0, EMVSol_OutTrgCh0);
}

void CDeviceMVSolRS232C::SetEnableTrgOutOn(int nDevNo)
{
	SetMVSolBoard(0, EMVSolCommand_TriggerSetting, true, EMVSol_EReadAndWrite_Write, 0, EMVSol_EncoderType_DIFF, EMVSol_StartDI_HIGH);
}

void CDeviceMVSolRS232C::SetEnableTrgOutOff(int nDevNo)
{
	SetMVSolBoard(0, EMVSolCommand_TriggerSetting, true, EMVSol_EReadAndWrite_Write, 0, EMVSol_EncoderType_DIFF, EMVSol_StartDI_LOW);
}

//bool CDeviceMVSolRS232C::SetTriggerPositionX(int nDevNo, long dwData, int nPositionNo)
//{
//	bool bReturn = false;
//
//	do
//	{
//		SetMVSolBoard(0, CDeviceMVSolRS232C::EMVSolCommand_TriggerPosition_X, dwData, CDeviceMVSolRS232C::EMVSol_EReadAndWrite_Write, nPositionNo);
//
//		bReturn = true;
//
//	}
//	while(false);
//
//	return bReturn;
//}


bool CDeviceMVSolRS232C::SettingTrgPos(int nDevNo, std::vector<long long> vctPostion, bool bAxisX, bool bClearAll)
{
	bool bReturn = false;

	do
	{
		EMVSolCommand eComd1 = bAxisX ? EMVSolCommand_TriggerPosition_X : EMVSolCommand_TriggerPosition_Y;  // X/Y둘중
		EMVSolCommand eComd2 = bAxisX ? EMVSolCommand_TriggerEnable_X   : EMVSolCommand_TriggerEnable_Y;

		
		if(bClearAll)
		{
			// 데이터 초기화
			for(int i = 0; i < 64; i++) // 초기화니까 전체 크기 64 입력
			{
				bReturn &= SetMVSolBoard(nDevNo, eComd1, 0, EMVSol_EReadAndWrite_Write, i, EMVSol_EncoderType_DIFF, EMVSol_StartDI_CH0, EMVSol_AxisCh0, EMVSol_AxisCh0);
				Sleep(10);

				bReturn &= SetMVSolBoard(nDevNo, eComd2, false, EMVSol_EReadAndWrite_Write, i, EMVSol_EncoderType_DIFF, EMVSol_StartDI_CH0, EMVSol_AxisCh0, EMVSol_AxisCh0);
				Sleep(10);
			}
		}
		else
		{
			// 데이터 입력
			int i = 0;
			for(long long nPos : vctPostion)
			{
				bReturn &= SetMVSolBoard(0, eComd2, true, EMVSol_EReadAndWrite_Write, i, EMVSol_EncoderType_DIFF, EMVSol_StartDI_CH0, EMVSol_AxisCh0, EMVSol_AxisCh0);
				i++;
				Sleep(10);
			}

			//Sleep(100);
			i = 0;
			for(long long nPos : vctPostion)
			{
				bReturn &= SetMVSolBoard(0, eComd1, (long)nPos, EMVSol_EReadAndWrite_Write, i, EMVSol_EncoderType_DIFF, EMVSol_StartDI_CH0, EMVSol_AxisCh0, EMVSol_AxisCh0);
				i++;
				Sleep(10);
			}
		}
	}
	while(false);

	return bReturn;
}

void CDeviceMVSolRS232C::SetEncoderOption(int nDevNo, long lPulse)
{
	SetMVSolBoard(nDevNo, EMVSolCommand_SetEncoderResolution, lPulse, EMVSol_EReadAndWrite_Write, 0, EMVSol_EncoderType_DIFF);
}


void CDeviceMVSolRS232C::SetResetCount(int nDevNo)
{

	SetMVSolBoard(0, EMVSolCommand_ClearCount, true);

	SetMVSolBoard(0, EMVSolCommand_ClearEndcoder, true);
}

void CDeviceMVSolRS232C::SetFactoryInit(int nDevNo)
{
	SetMVSolBoard(0, EMVSolCommand_SetInitParam, 1);
}

void CDeviceMVSolRS232C::SetTrgOption(int nDevNo, long lTriggerPluseWidth, EMVSol_OutTrgCh eOutTrgCh)
{
	SetMVSolBoard(nDevNo, EMVSolCommand_TriggerSelOutChWidth, lTriggerPluseWidth, EMVSol_EReadAndWrite_Write, 0, EMVSol_EncoderType_DIFF, EMVSol_StartDI_HIGH, EMVSol_AxisCh0, EMVSol_AxisCh0, eOutTrgCh);
}

void CDeviceMVSolRS232C::SetTrgOutChannel(int nDevNo, int nChannel)
{
	SetMVSolBoard(nDevNo, EMVSolCommand_TriggerSetting, nChannel, EMVSol_EReadAndWrite_Write, 0, EMVSol_EncoderType_DIFF, EMVSol_StartDI_CH0, EMVSol_AxisCh0, EMVSol_AxisCh0, EMVSol_OutTrgCh0);
}


//bool CDeviceMVSolRS232C::SetEnableTriggerX(int nNo, bool bEnable)
//{
//	bool bReturn = false;
//
//	do
//	{
//		if(!IsInitialized())
//			break;
//
//		WORD wAddress = StartAxisXEnableAdd + (0x0004 * nNo);
//		long nData = (long)bEnable;
//		if(!SetMVSolBoard(wAddress, nData, EMVSol_EReadAndWrite_Write))
//			break;
//
//		bReturn = true;
//	}
//	while(false);
//
//	return bReturn;
//}

//
//bool CDeviceMVSolRS232C::PreProcessingMvSol(CDeviceRS232C* m_pMvsol)
//{
//	bool bReturn = false;
//	
//	//pMvsol->se
//
//	SetMVSolBoard(2, EMVSolCommand_SetSaveParam, SetClearCurrentPos);
//	int a = 0;
//	return bReturn;
//}

//bool CDeviceMVSolRS232C::SetMVSolParam(EMVSolCmd eCmd, long dwData, int nPosNo)
//{
//	bool bReturn = true;
//	CDeviceMVSolRS232C MVSol;
//
//	do
//	{
//		int nDeviceNo = EDeviceRS232_MVSol;
//
//		switch(eCmd)
//		{
//		case EMVSolCmd_FirstSetting:
//			break;
//		case EMVSolCmd_CountClear:
//			bReturn &= MVSol.SetMVSolBoard(nDeviceNo, CDeviceMVSolRS232C::EMVSolCommand_ClearCount, 1);
//			bReturn &= MVSol.SetMVSolBoard(nDeviceNo, CDeviceMVSolRS232C::EMVSolCommand_ClearEndcoder, 1);
//			break;
//		case EMVSolCmd_DICount:
//			bReturn &= MVSol.SetMVSolBoard(nDeviceNo, CDeviceMVSolRS232C::EMVSolCommand_TriggerSetting, 0, CDeviceMVSolRS232C::EMVSol_EReadAndWrite_Write, 0, CDeviceMVSolRS232C::EMVSol_EncoderType_DIFF, CDeviceMVSolRS232C::EMVSol_StartDI_LOW, CDeviceMVSolRS232C::EMVSol_AxisCh0, CDeviceMVSolRS232C::EMVSol_AxisCh1);
//			bReturn &= MVSol.SetMVSolBoard(nDeviceNo, CDeviceMVSolRS232C::EMVSolCommand_TriggerSetting, 0, CDeviceMVSolRS232C::EMVSol_EReadAndWrite_Write, 0, CDeviceMVSolRS232C::EMVSol_EncoderType_DIFF, CDeviceMVSolRS232C::EMVSol_StartDI_HIGH, CDeviceMVSolRS232C::EMVSol_AxisCh0, CDeviceMVSolRS232C::EMVSol_AxisCh1);
//			break;
//		case EMVSolCmd_TrgPosX:
//			bReturn &= MVSol.SetMVSolBoard(nDeviceNo, CDeviceMVSolRS232C::EMVSolCommand_TriggerPosition_X, dwData, CDeviceMVSolRS232C::EMVSol_EReadAndWrite_Write, nPosNo);
//			break;
//		case EMVSolCmd_TrgPosY:
//			bReturn &= MVSol.SetMVSolBoard(nDeviceNo, CDeviceMVSolRS232C::EMVSolCommand_TriggerPosition_Y, dwData, CDeviceMVSolRS232C::EMVSol_EReadAndWrite_Write, nPosNo);
//			break;
//		case EMVSolCmd_EnableTrgPosX:
//			bReturn &= MVSol.SetMVSolBoard(nDeviceNo, CDeviceMVSolRS232C::EMVSolCommand_TriggerEnable_X, dwData, CDeviceMVSolRS232C::EMVSol_EReadAndWrite_Write, nPosNo);
//			break;
//		case EMVSolCmd_EanbleTrgPosY:
//			bReturn &= MVSol.SetMVSolBoard(nDeviceNo, CDeviceMVSolRS232C::EMVSolCommand_TriggerEnable_Y, dwData, CDeviceMVSolRS232C::EMVSol_EReadAndWrite_Write, nPosNo);
//			break;
//		case EMVSolCmd_OffsetTrgPosX:
//			bReturn &= MVSol.SetMVSolBoard(nDeviceNo, CDeviceMVSolRS232C::EMVSolCommand_TriggerInPositionOffset_X, dwData, CDeviceMVSolRS232C::EMVSol_EReadAndWrite_Write, nPosNo);
//			break;
//		case EMVSolCmd_OFfsetTrgPosY:
//			bReturn &= MVSol.SetMVSolBoard(nDeviceNo, CDeviceMVSolRS232C::EMVSolCommand_TriggerInPositionOffset_Y, dwData, CDeviceMVSolRS232C::EMVSol_EReadAndWrite_Write, nPosNo);
//			break;
//		case EMVSolCmd_Count:
//			break;
//		default:
//			break;
//		}
//
//
//	}
//	while(false);
//	return bReturn;
//}

//bool PreProcessingRecievingPacket(CPacket* pPacket, Device::CDeviceBase* pDevice, int nObjectID, CFormViewExample* pViewForm)
//{
//	bool bReturn = false;
//	do	
//	{
//		// light packet >> break
//		int nObjectIDCheck = pDevice->GetObjectID();
//		
//
//		CDeviceRS232C* pRS232c = dynamic_cast<CDeviceRS232C*>(pDevice);
//		if(pRS232c)
//		{
//			CString strClass = pDevice->GetClassNameStr();
//			if(strClass.IsEmpty())
//				break;
//
//			long nDeviceObjectID = pDevice->GetObjectID();
//
//			if(!strClass.CompareNoCase(_T("Ravid::Device::CDeviceRS232C")) && nDeviceObjectID == nObjectID)
//			{
//	
//				size_t stLength;
//				char* pPacketData = nullptr;
//				pPacketData = (char*)pPacket->GetData(stLength);
//
//				if(pPacketData)
//				{
//					bool bCheckMagic = false;
//					for(size_t i = 0; i < stLength; ++i)
//					{
//						if(pPacketData[i] == 0x02)
//						{
//							m_nPacketsize = 0;
//							m_bPacketStart = true;
//						}
//
//						if(m_bPacketStart)
//						{
//							m_cPacketSirial[m_nPacketsize] = pPacketData[i];
//							m_nPacketsize++;
//						}
//
//						if(pPacketData[i] == 0x03)
//						{
//							if(m_nPacketsize < 11)
//								break;
//
//							WORD wAddress = 0;
//							long dwData = 0;
//
//							//Create Recieve Packet Total Code
//							char* pTemp = new char[m_nPacketsize];
//							memcpy(pTemp, m_cPacketSirial, (sizeof(char) * m_nPacketsize));
//
//							int nInData = 0;
//							for(int i = 0; i < m_nPacketsize; ++i)
//							{
//								if(pTemp[i] == 0x7D)
//								{
//									bCheckMagic = true;
//									continue;
//								}
//
//								if(bCheckMagic)
//								{
//									m_cPacketSirial[nInData] = pTemp[i] ^ 0x20;
//									bCheckMagic = false;
//								}
//								else
//								{
//									m_cPacketSirial[nInData] = pTemp[i];
//								}
//								nInData++;
//							}
//
//							//Copy Address & Data
//							memcpy(&wAddress, m_cPacketSirial + 2, (sizeof(char) * 2));
//							memcpy(&dwData, m_cPacketSirial + 4, (sizeof(char) * 4));
//
//
//							CString strMsg, strData;
//
//							switch(wAddress)
//							{
//							case EncoderResolution:
//								{
//									strMsg.Format(_T("[Recieve MVSol1] EncoderResolution : Address [ 0x%04X ] Pulse/Unit [ %ld ]"), (int)wAddress, (long)dwData);
//									CLogManager::Write(0, strMsg);
//								}
//								break;
//							case TriggerSetting:
//								{
//									strMsg.Format(_T("[Recieve MVSol1] TriggerSetting : Address [ 0x%04X ] Data [ %ld ]"), (int)wAddress, (long)dwData);
//									CLogManager::Write(0, strMsg);
//								}
//								break;
//							case TriggerOutChWidth:
//								{
//									strMsg.Format(_T("[Recieve MVSol1] TriggerOutChWidth : Address [ 0x%04X ] Data [ %ld ]"), (int)wAddress, (long)dwData);
//									CLogManager::Write(0, strMsg);
//								}
//								break;
//							case StrobeOutChWidth:
//								{
//									strMsg.Format(_T("[Recieve MVSol1] StrobeOutChWidth : Address [ 0x%04X ] Data [ %ld ]"), (int)wAddress, (long)dwData);
//									CLogManager::Write(0, strMsg);
//								}
//								break;
//							case SetClearCurrentPos:
//								{
//									strMsg.Format(_T("[Recieve MVSol1] SetClearCurrentPos : Address [ 0x%04X ] Data [ %ld ]"), (int)wAddress, (long)dwData);
//									CLogManager::Write(0, strMsg);
//								}
//								break;
//							case SetVirtualEnCoderCH0:
//								{
//									strMsg.Format(_T("[Recieve MVSol1] SetVirtualEnCoderCH0 : Address [ 0x%04X ] Data [ %ld ]"), (int)wAddress, (long)dwData);
//									CLogManager::Write(0, strMsg);
//								}
//								break;
//							case SetVirtualEnCoderCH1:
//								{
//									strMsg.Format(_T("[Recieve MVSol1] SetVirtualEnCoderCH1 : Address [ 0x%04X ] Data [ %ld ]"), (int)wAddress, (long)dwData);
//									CLogManager::Write(0, strMsg);
//								}
//								break;
//							case CameraLive:
//								{
//									strMsg.Format(_T("[Recieve MVSol1] CameraLive : Address [ 0x%04X ] Data [ %ld ]"), (int)wAddress, (long)dwData);
//									CLogManager::Write(0, strMsg);
//								}
//								break;
//							case CameraLiveInterval:
//								{
//									strMsg.Format(_T("[Recieve MVSol1] CameraLiveInterval : Address [ 0x%04X ] Data [ %ld ]"), (int)wAddress, (long)dwData);
//									CLogManager::Write(0, strMsg);
//								}
//								break;
//							case CameraLiveStrobeDelay:
//								{
//									strMsg.Format(_T("[Recieve MVSol1] CameraLiveStrobeDelay : Address [ 0x%04X ] Data [ %ld ]"), (int)wAddress, (long)dwData);
//									CLogManager::Write(0, strMsg);
//								}
//								break;
//							case CameraGrab:
//								{
//									strMsg.Format(_T("[Recieve MVSol1] CameraGrab : Address [ 0x%04X ] Data [ %ld ]"), (int)wAddress, (long)dwData);
//									CLogManager::Write(0, strMsg);
//								}
//								break;
//							case GetCurrentPositionX:
//								{
//									dwData = dwData - EncoderPulseZero;
//									pMVSolView->SetCurrentPostionX(dwData);
//									SetMVSolBoard(nDeviceObjectID, EMVSolCommand_GetCurrentPositionX, 0, EMVSol_EReadAndWrite_Read);
//								}
//								break;
//							case GetCurrentPositionY:
//								{
//									dwData = dwData - EncoderPulseZero;
//									pMVSolView->SetCurrentPostionY(dwData);
//									SetMVSolBoard(nDeviceObjectID, EMVSolCommand_GetCurrentPositionY, 0, EMVSol_EReadAndWrite_Read);
//								}
//								break;
//							case GetDICount:
//								{
//									pMVSolView->SetDICount(dwData);
//									SetMVSolBoard(nDeviceObjectID, EMVSolCommand_GetDICount, 0, EMVSol_EReadAndWrite_Read);
//								}
//								break;
//							case GetTriggerCount:
//								{
//									pMVSolView->SetTriggerCount(dwData);
//									SetMVSolBoard(nDeviceObjectID, EMVSolCommand_GetTriggerCount, 0, EMVSol_EReadAndWrite_Read);
//								}
//								break;
//							case GetStrobeCount:
//								{
//									pMVSolView->SetStrobeCount(dwData);
//									SetMVSolBoard(nDeviceObjectID, EMVSolCommand_GetStrobeCount, 0, EMVSol_EReadAndWrite_Read);
//								}
//								break;
//							case SaveParamMVSol:
//								{
//									strMsg.Format(_T("[Recieve MVSol1] SaveParamMVSol : Address [ 0x%04X ] Data [ %ld ]"), (int)wAddress, (long)dwData);
//									CLogManager::Write(0, strMsg);
//								}
//								break;
//
//
//							default:
//								{
//									dwData = dwData - EncoderPulseZero;
//									strMsg.Format(_T("[Recieve MVSol1] PositionSettingData : Address [ 0x%04X ] Pulse/Unit [ %ld ]"), (int)wAddress, (long)dwData);
//									CLogManager::Write(0, strMsg);
//								}
//								break;
//							}
//
//							m_nPacketsize = 0;
//							m_bPacketStart = false;
//
//							if(pTemp)
//							{
//								delete[] pTemp;
//								pTemp = NULL;
//							}
//						}
//					}
//				}
//			}
//		}
//	}
//	while(false);
//
//	return bReturn;
//}


CDeviceMVSolRS232c::CDeviceMVSolRS232c()
{

}


CDeviceMVSolRS232c::~CDeviceMVSolRS232c()
{
}
