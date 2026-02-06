#include "stdafx.h"
#include "CSocketHandler.h"

CSocketHandler::CSocketHandler()
{
	m_Tcp = new CTcpPacket;
	m_vecData.clear();

	m_vecImageData.clear();
	m_vecResultData.clear();
	
	m_InspectListData.clear();

}


CSocketHandler::~CSocketHandler()
{
	m_cs_Dev.Lock();
	delete m_Tcp;

	// Lock the critical section if necessary


	// Iterate through the list and delete each SInterfacePacket object
	for(SInterfacePacket* pData : m_InterFacePaketData[EChannel_SOCKET::EChannel_Short])
	{
		delete pData;
	}

	// Clear the list after deleting all elements
	m_InterFacePaketData[EChannel_SOCKET::EChannel_Short].clear();

	// Iterate through the list and delete each SInterfacePacket object
	for (SInterfacePacket* pData : m_InterFacePaketData[EChannel_SOCKET::EChannel_Long])
	{
		delete pData;
	}

	// Clear the list after deleting all elements
	m_InterFacePaketData[EChannel_SOCKET::EChannel_Long].clear();

	// Unlock the critical section if it was locked
	m_cs_Dev.Unlock();
}

bool CSocketHandler::Fill_Result(OUT bool& bFlag, OUT std::vector<char>& vecResultData, IN CPacket* pPacket)
{
	bool bRet = false;
	char cStart = '#';
	char cEnd = '&';
	size_t stLength = 0;
	char* pPacketData = nullptr;
	std::vector<char>::iterator lastElementIterator;

	pPacketData = (char*)pPacket->GetData(stLength);
	if (pPacketData)
	{
		vecResultData.insert(vecResultData.end(), pPacketData, pPacketData + stLength);

		//처음 들어오면 Clear
		if (*vecResultData.begin() == cStart && !bFlag)
		{
			bFlag = true;
			vecResultData.clear();
			vecResultData.insert(vecResultData.end(), pPacketData, pPacketData + stLength);
			vecResultData.erase(vecResultData.begin());
		}

		// cEnd와 마지막 요소 비교
		lastElementIterator = vecResultData.end();
		--lastElementIterator;

		if (*lastElementIterator == cEnd)
		{
			bFlag = false;
			SetSocketData(vecResultData);
			vecResultData.clear();
		}
		bRet = true;
	}
	
	return bRet;
}

bool CSocketHandler::Fill_ImageData(OUT bool& bFlag, OUT std::vector<char>& vecImgData, IN CPacket* pPacket)
{
	bool bRet = false;
	char cStart = '#';
	char cEnd = '&';
	size_t stLength;
	char* pPacketData = nullptr;
	InpectImageHeader	sHeader;
	InpectImageData*	sImgData = nullptr;
	std::vector<char>::iterator lastElementIterator;

	pPacketData = (char*)pPacket->GetData(stLength);
	if (pPacketData)
	{
		vecImgData.insert(vecImgData.end(), pPacketData, pPacketData + stLength);

		//처음 들어오면 Clear
		if (*vecImgData.begin() == cStart && !bFlag)
		{
			bFlag = true;
			vecImgData.clear();
			vecImgData.insert(vecImgData.end(), pPacketData, pPacketData + stLength);
			vecImgData.erase(vecImgData.begin());
		}

		// cEnd와 마지막 요소 비교
		lastElementIterator = vecImgData.end();
		--lastElementIterator;

		std::copy(std::begin(vecImgData), std::begin(vecImgData) + sizeof(InpectImageHeader), (char*)&sHeader);
		//if (*lastElementIterator == cEnd)
		if(vecImgData.size() - 1 == sHeader.dwImageSize + sizeof(InpectImageHeader))
		{
			CRavidImage rimg;
			EAlgorithmResult rr;
			sImgData = new InpectImageData;
			sImgData->ClearBuffer();

			bFlag = false;
			std::copy(std::begin(vecImgData), std::begin(vecImgData) + sizeof(InpectImageHeader), (char*)&(sImgData->sHeader));

			sImgData->bImgBuffer = new BYTE[sImgData->sHeader.dwImageSize];
			ZeroMemory(sImgData->bImgBuffer, sImgData->sHeader.dwImageSize);
			std::copy(std::begin(vecImgData) + sizeof(InpectImageHeader), std::end(vecImgData) - 1 , (char*)(sImgData->bImgBuffer));


			rimg.SetImagePtr(sImgData->bImgBuffer, sImgData->sHeader.dwWidth, sImgData->sHeader.dwHeight, CRavidImage::EValueFormat_1C_U8);

			if(sImgData->sHeader.dwDevID == EChannel_Short)
				rr = rimg.Save(_T("D:\\Short_Testbmp.bmp"));
			else
				rr = rimg.Save(_T("D:\\Long_Testbmp.bmp"));


			sImgData->ClearBuffer();

			delete sImgData;
			sImgData = nullptr;

			vecImgData.clear();
		}
		bRet = true;
	}
	return	bRet;
}



void CSocketHandler::OnReceivingPacket(CPacket * pPacket, Device::CDeviceBase * pDevice)
{
	//m_cs_Dev.Lock();
	//Data
	if(!pPacket)
		return;
	if(!pDevice)
		return;

	CString strClass = pDevice->GetClassNameStr();
	long   nObjectID = -1; // pDevice->GetObjectID();
	
	//////////////////////////////////////////////////////////////////////////
	//////////////////////////////////////////////////////////////////////////
	
	if(!strClass.CompareNoCase(_T("Ravid::Device::CDeviceTcpServer")))
	{
		nObjectID = pDevice->GetObjectID();

		switch ((ESocketHead)nObjectID)
		{
		case ESocketHead::eInterface:
		{
			if (m_pServer[(int)ESocketHead::eInterface])
			{
				if (m_Tcp->RecvInterfacePacket(pPacket, m_sRecvData))
				{
					if (m_sRecvData.chHead == (char)EHead::EHead_Seq)
					{
						SetPaketData_Dev(&m_sRecvData);
						m_sRecvData.Clear();
					}
				}
			}
			else
			{
				CLogManager::Write(2, _T("인터페이스 소켓 객체 Null"));		//24.06.03 jjh- insert Alarm
				//InsertAlarm();
			}
			break;
		}
		case ESocketHead::eResult:
		{
			if (m_pServer[(int)ESocketHead::eResult])
			{
				Fill_Result(m_bFlag, m_vecResultData, pPacket);
			}
			else
			{
				CLogManager::Write(2, _T("결과 소켓 객체 Null"));		//24.06.03 jjh- insert Alarm
				//InsertAlarm();
			}
			break;
		}
		case ESocketHead::eImage:
		{
			if (m_pServer[(int)ESocketHead::eImage])
			{
				Fill_ImageData(m_bFlag, m_vecImageData, pPacket);
			}
			else
			{
				CLogManager::Write(2, _T("이미지 소켓 객체 Null"));		//24.06.03 jjh- insert Alarm
				//InsertAlarm();
			}
			break;
		}
		}
		
		//if(m_pServer[(int)ESocketHead::eInterface] && nObjectID == (int)ESocketHead::eInterface)
		//{
		//	if (m_Tcp->RecvInterfacePacket(pPacket, m_sRecvData))
		//	{
		//		if (m_sRecvData.chHead == (char)EHead::EHead_Seq)
		//		{
		//			SetPaketData_Dev(&m_sRecvData);
		//			m_sRecvData.Clear();
		//		}
		//	}
		//}

		//if (m_pServer[(int)ESocketHead::eResult])
		//{
		//	switch (pDevice->GetObjectID())
		//	{
		//	case (int)ESocketHead::eResult:
		//	{
		//		size_t stLength;
		//		char* pPacketData = nullptr;
		//		pPacketData = (char*)pPacket->GetData(stLength);
		//		if (pPacketData)
		//		{
		//			do
		//			{
		//				char cStart = '#';
		//				char cEnd = '&';
		//				std::vector<char>::iterator lastElementIterator;
		//				m_vecResultData.insert(m_vecResultData.end(), pPacketData, pPacketData + stLength);
		//				//처음 들어오면 Clear
		//				if (*m_vecResultData.begin() == cStart && !m_bFlag)
		//				{
		//					m_bFlag = true;
		//					m_vecResultData.clear();
		//					m_vecResultData.insert(m_vecResultData.end(), pPacketData, pPacketData + stLength);
		//					m_vecResultData.erase(m_vecResultData.begin());
		//				}
		//				
		//				// 					// cEnd와 마지막 요소 비교
		//				lastElementIterator = m_vecResultData.end();
		//				--lastElementIterator;
		//				if (*lastElementIterator == cEnd)
		//				{
		//					m_bFlag = false;
		//					SetSocketData(m_vecResultData);
		//					m_vecResultData.clear();
		//				}
		//			} while (false);
		//		}
		//		break;
		//	}
		//	
		//	default:
		//		break;
		//	}
		//}

		//if (m_pServer[(int)ESocketHead::eImage])
		//{
		//	switch (pDevice->GetObjectID())
		//	{
		//	case (int)ESocketHead::eImage:
		//	{
		//		static InpectImageHeader	sHeader;
		//		size_t stLength;
		//		char* pPacketData = nullptr;
		//		pPacketData = (char*)pPacket->GetData(stLength);
		//		if (pPacketData)
		//		{
		//			do
		//			{
		//				char cStart = '#';
		//				char cEnd = '&';
		//				std::vector<char>::iterator lastElementIterator;
		//				m_vecData.insert(m_vecData.end(), pPacketData, pPacketData + stLength);
		//				//처음 들어오면 Clear
		//				if (*m_vecData.begin() == cStart && !m_bFlag)
		//				{
		//					m_bFlag = true;
		//					m_vecData.clear();
		//					memcpy(&sHeader, &pPacketData[1], sizeof(InpectImageHeader));
		//					m_vecData.insert(m_vecData.end(), pPacketData, pPacketData + stLength);
		//					m_vecData.erase(m_vecData.begin());
		//				}
		//				// 					// cEnd와 마지막 요소 비교
		//				lastElementIterator = m_vecData.end();
		//				--lastElementIterator;
		//				//if (*lastElementIterator == cEnd)
		//				if (sHeader.dwImageSize + sizeof(InpectImageHeader) == m_vecData.size())
		//				{
		//					m_bFlag = false;
		//					//SetSocketData(m_vecData);
		//					BYTE* bBuff = new BYTE[sHeader.dwImageSize];
		//					ZeroMemory(bBuff, sHeader.dwImageSize);
		//					std::copy(std::begin(m_vecData) + 20, std::end(m_vecData), bBuff);
		//					//SaveBMP(_T("D:\\Test.bmp"), bBuff, sHeader.dwWidth, sHeader.dwHeight);
		//					CRavidImage rimg;
		//					rimg.SetImagePtr(bBuff, sHeader.dwWidth, sHeader.dwHeight, CRavidImage::EValueFormat_1C_U8);
		//					EAlgorithmResult rr = rimg.Save(_T("D:\\Testpng.png"));
		//					delete bBuff;
		//					bBuff = nullptr;
		//					m_vecData.clear();
		//				}
		//			} while (false);
		//		}
		//	}
		//	break;
		//	default:
		//		break;
		//	}
		//}

	}
	//m_cs_Dev.Unlock();
	
}



void CSocketHandler::Initialiaze()
{


	for (int i = 0 ; i < 4; ++i)
	{
		m_pServer[i] = dynamic_cast<CDeviceTcpServer*>(CDeviceManager::GetDeviceByIndex(typeid(CDeviceTcpServer), i));
		if(m_pServer[i] != nullptr)
		{
			if(m_pServer[i]->IsInitialized() == false)
			{
				Sleep(10);
				m_pServer[i]->Initialize();

			}
			else
			{

			}

		}
		else
		{
			//error

		}

	}
	StartSocketThread();
	StartThreadPcState();

}

void CSocketHandler::Terminate()
{

// 	m_pServer[0]->Terminate();
// 	m_pServer[1]->Terminate();
// 	m_pServer[2]->Terminate();
// 	m_pServer[3]->Terminate();
}



GLASS_DATA CSocketHandler::ReadInspectResultData(int nChannel)
{
	bool bResult = false;

	m_cs_Dev.Lock();

	GLASS_DATA nReturnData;
	nReturnData.Clear();

	for (std::list<GLASS_DATA*>::iterator it = m_InspectListData.begin(); it != m_InspectListData.end();)
	{
		if (static_cast<int>((*it)->eChannel) == nChannel)
		{
			
			bResult = true;
			// Free the memory for the current element
			nReturnData = *(*it);

			delete* it;
			it = m_InspectListData.erase(it);
			break;
			

		}
		else
		{
			++it;
		}
	}

	m_cs_Dev.Unlock();

	return nReturnData;
}

bool CSocketHandler::GetSocketData(std::vector<char> *pData)
{
	bool bResult = false;
	do 
	{
		if (!m_bFlag)
			break;
		
		m_cs.Lock();

		
		
		*pData = m_vecData;


		m_cs.Unlock();

		bResult = true;
	} while (false);
	

	
	return bResult;
}

void CSocketHandler::SetSocketData(std::vector<char> vecData)
{

	m_cs.Lock();

	
	memcpy(&m_InspectResultData, vecData.data(),sizeof(GLASS_DATA));

	SetInspectResultData_Dev(&m_InspectResultData);
	int nCheck = 0;
	

	m_cs.Unlock();
}



bool CSocketHandler::ReadInterface(int nChannel,EInterface eIO)
{
	bool bResult = false;

	m_cs_Dev.Lock();


	for(std::list<SInterfacePacket*>::iterator it = m_InterFacePaketData[nChannel].begin(); it != m_InterFacePaketData[nChannel].end();)
	{
		if(static_cast<int>((*it)->chChannel) == nChannel)
		{
			if((*it)->chData[(int)eIO])
			{
				if (eIO == EInterface::EInterface_CurPcState)
					CopyMemory(m_wPcState[nChannel], (*it)->wPcState, sizeof(word) * DF_PC_STATE_COUNT);
				bResult = true;
				// Free the memory for the current element
				delete *it;
				it = m_InterFacePaketData[nChannel].erase(it);
				break;
			}
			else
				++it;

		}
		else
		{
			++it;
		}
	}

	m_cs_Dev.Unlock();

	return bResult;
}
int* CSocketHandler::ReadModelNo(int nindex)
{
	CEventHandlerMain* pHandler = dynamic_cast<CEventHandlerMain*>(CEventHandlerManager::GetEventHandler((int)eHandler::eHandler_Main));

	if(!pHandler)
		return 0;

	
	return &m_sSendData.nModelNo;
}
CString CSocketHandler::ReadFlowID(int nIndex)
{
	CEventHandlerMain* pHandler = dynamic_cast<CEventHandlerMain*>(CEventHandlerManager::GetEventHandler((int)eHandler::eHandler_Main));

	if(!pHandler)
		return 0;

	CString strReturn(m_sRecvData.sGlassInfo.lpszFlowID);
	return strReturn;
}

bool CSocketHandler::WriteInterface(EInterface eIO, bool bOn,int nIndex)
{

	bool bReturn = false;

	do
	{
		m_sSendData.Clear();
		m_sSendData.chHead = EHead_Seq;
		m_sSendData.chChannel = nIndex;
		m_sSendData.chData[(int)eIO] = (char)bOn;

		
	
		
		m_cs_Dev.Lock();
		
		bReturn = m_Tcp->SendInterfacePacket(m_pServer[(int)ESocketHead::eInterface],m_sSendData);
		m_cs_Dev.Unlock();
	}
	while(false);

	return bReturn;

	
}
bool CSocketHandler::WriteInterface(EInterface eIO, bool bOn, int nIdnex, CString strFlowID, CString strStepID, CString strLotID, CString strGlassID, CString strProductkind, CString strPPID, int nThickness)
{
	bool bReturn = false;

	do
	{
		m_sSendData.Clear();
		m_sSendData.chHead = EHead_Seq;
		m_sSendData.chChannel = nIdnex;
		m_sSendData.nModelNo = 5;
		m_sSendData.chData[(int)eIO] = (char)bOn;

		_tcscpy(m_sSendData.sGlassInfo.lpszFlowID, (LPCTSTR)strFlowID);
		_tcscpy(m_sSendData.sGlassInfo.lpszStepID, (LPCTSTR)strStepID);
		_tcscpy(m_sSendData.sGlassInfo.lpszLotID, (LPCTSTR)strLotID);
		_tcscpy(m_sSendData.sGlassInfo.lpszGlassID, (LPCTSTR)strGlassID);
		_tcscpy(m_sSendData.sGlassInfo.lpszProductkind, (LPCTSTR)strProductkind);
		_tcscpy(m_sSendData.sGlassInfo.lpszPPID, (LPCTSTR)strPPID);

		m_sSendData.sGlassInfo.nThickness = nThickness;

		m_cs_Dev.Lock();

		bReturn = m_Tcp->SendInterfacePacket(m_pServer[(int)ESocketHead::eInterface], m_sSendData);
		m_cs_Dev.Unlock();
	} while (false);

	return bReturn;
}

bool CSocketHandler::ResponcePcState(int nChannel)
{
	bool bRet = false;

	do
	{
		//CSocketHandler* pSocketEvt = dynamic_cast<CSocketHandler*>(CEventHandlerManager::GetEventHandler((int)eHandler::eHandler_Socket));
		//if (!pSocketEvt)
		//	break;

		if (ReadInterface(nChannel, EInterface::EInterface_CurPcState))
		{
			CString		strVersion = _T("");	
			CStringA	strA = "";
			char chVersion[(DF_PC_STATE_COUNT - 1) * 2];
			ZeroMemory(chVersion, sizeof(char) * ((DF_PC_STATE_COUNT - 1) * 2));

			sprintf_s(chVersion, "%s", (char*)&m_wPcState[nChannel][1]);
			strA.Format("%s", chVersion);
			strVersion = strA;

			theApp.GetEvtMain()->WritePcStateData(
				nChannel == EChannel_Short ? EAreaWriteW::EAraeW_Short_State : EAreaWriteW::EAraeW_Long_State, 
				(short*)m_wPcState[nChannel], DF_PC_STATE_COUNT);

			DBGPRINT(_T("%s Temp : %.2f, Version : %s\r\n"), nChannel == EChannel_Short ? _T("Short") : _T("Long"), (double)m_wPcState[nChannel][0] / 10., strVersion);
		}
		
		bRet = true;
	} while (false);

	return bRet;
}

bool CSocketHandler::StartThreadPcState()
{
	bool bReturn = false;

	do
	{
		CreateRavidThreadContext(pContext)
		{
			m_bThreadPcState = true;
			while (m_bThreadPcState)
			{
				ResponcePcState(EChannel_Short);
				ResponcePcState(EChannel_Long);

				Sleep(PC_STATE_INTERVAL);
			}
		};
		CThreadHelper::Run(pContext);
		m_pThreadPcState = pContext;

		bReturn = true;
	} while (false);
	return bReturn;
}

void CSocketHandler::StopThreadPcState()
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

bool CSocketHandler::StartSocketThread()
{
	bool bReturn = false;

	do
	{
		m_bSocketCheck = true;

		CreateRavidThreadContext(pC)
		{
			while(m_bSocketCheck)
			{

				int nIndex = m_pServer[(int)ESocketHead::eInterface]->GetClientCount();
				if (nIndex == 1)
				{
					for (int i = 0; i < nIndex; ++i)
					{
						CString strIP  = _T("");
						strIP = m_pServer[(int)ESocketHead::eInterface]->GetClientIP((long)i);
					}
					
				}

				Sleep(1000);
			}
		};
		CThreadHelper::Run(pC);

		m_pSocketCheck = pC;

		CLogManager::Write(0, _T("[Thread] Socket Check Thread is Created!!!"));

		bReturn = true;
	}
	while(false);


	return bReturn;
}

void CSocketHandler::StopSocketThread()
{
	if(m_bSocketCheck)
	{
		m_bSocketCheck = false;

		if(m_pSocketCheck)
		{
			CThreadHelper::Wait(m_pSocketCheck, 1000);
		}
		m_pSocketCheck = nullptr;
	}
}