#include "stdafx.h"
#include "TemperatureCtrl.h"

CTemperatureCtrl::CTemperatureCtrl()
{
}

CTemperatureCtrl::~CTemperatureCtrl()
{
}

bool CTemperatureCtrl::SendData(CPacket & Packet)
{
	bool bReturn = false;
	try
	{
		CDeviceRS232C* pTemperature = dynamic_cast<CDeviceRS232C*>(CDeviceManager::GetDeviceByIndex(typeid(CDeviceRS232C), eRS232_Temperature));
		if (!pTemperature)
			throw eRS232Error_Unconnected;
		if (!pTemperature->IsInitialized())
			throw eRS232CError_IsInitialized;

		m_csSendpacket.Lock();
		ECommSendResult eSendRsult;
		eSendRsult = pTemperature->Send(Packet);
		m_csSendpacket.Unlock();

		eSendRsult == ECommSendResult_OK ? bReturn = true : bReturn = false;

	}
	catch (const eRS232Error &e)
	{
		ErrorProcess(e);
	}
	return bReturn;
}

bool CTemperatureCtrl::InitDeviceTemperature()
{
	bool bRet = false;
	CString strMsg;
	CDeviceRS232C* pTemperature = dynamic_cast<CDeviceRS232C*>(CDeviceManager::GetDeviceByIndex(typeid(CDeviceRS232C), eRS232_Temperature));


	do 
	{
		if(pTemperature != NULL)
		{
			if(pTemperature->Initialize() == EDeviceInitializeResult_OK)
				strMsg.Format(_T("[Initialize] Temperature Ctrl Initialized Successed"));
			else
				strMsg.Format(_T("[Initialize] Temperature Ctrl Initialized Failed"));

			//RTS & DTR 사용 처리
			bRet = UseRTS_DTR() ;

			CLogManager::Write(eLogType_Device, strMsg);
		}
	} while (false);

	return bRet;
}

bool CTemperatureCtrl::TerminateDviceTemperature()
{
	CString strMsg;
	CDeviceRS232C* pTemperature = dynamic_cast<CDeviceRS232C*>(CDeviceManager::GetDeviceByIndex(typeid(CDeviceRS232C), eRS232_Temperature));
	if (pTemperature)
	{
		if (pTemperature->IsInitialized())
		{
			if (pTemperature->Terminate() == EDeviceTerminateResult_OK)
				strMsg.Format(_T("[Terminate] Temperature Ctrl Terminate Successed"));
			else
				strMsg.Format(_T("[Terminate] Temperature Ctrl Terminate Failed"));
		}
	}
	return false;
}

void CTemperatureCtrl::ErrorProcess(eRS232Error error)
{
	CString strError;
	switch (error)
	{
	case eRS232Error_Unconnected:
		strError.Format(_T("RS232Error_Unconnected"));
		break;
	case eRS232CError_IsInitialized:
		strError.Format(_T("RS232CError_IsInitialized"));
		break;
	default:
		strError.Format(_T("RS232CError"));
		break;

	}
	CLogManager::Write(0, strError);
}

bool CTemperatureCtrl::UseRTS_DTR()
{
	bool bRet = false;
	CString strMessage;
	HANDLE hPort = 0;
	DCB*	dcpParam = nullptr;

	CDeviceRS232C* pTemperature = nullptr; 
	
	do
	{
		pTemperature = dynamic_cast<CDeviceRS232C*>(CDeviceManager::GetDeviceByIndex(typeid(CDeviceRS232C), eRS232_Temperature));

		if(pTemperature != NULL)
		{
			dcpParam = &((CTemperatureCtrl*)pTemperature)->m_dcbParam;
			hPort = ((CTemperatureCtrl*)pTemperature)->m_hPort;

			dcpParam->fRtsControl = RTS_CONTROL_ENABLE;
			dcpParam->fRtsControl = DTR_CONTROL_ENABLE;

			if(!SetCommState(hPort, dcpParam))
			{
				strMessage = CMultiLanguageManager::GetString(ELanguageParameter_Failedtosetcommunicationparameter);
				break;
			}
			strMessage = CMultiLanguageManager::GetString(ELanguageParameter_TheDevicehasbeensuccessfullyinitialized);
			bRet = true;
		}
	}while(false);

	CLogManager::Write(eLogType_Device, _T("[Temperature Ctrl] %s"), strMessage);

	return bRet;
}

bool CTemperatureCtrl::RequestCurrentTemperature()
{
	bool bReturn = false;
	CStringA strValue;
	CString	stCh, stPacket;
	CPacket cPacket;

	try
	{
		//01 : 1번 Device에 
		//03 : 연속 읽기 수행(최소 3개 인듯)
		//0001 : 시작 주소
		//0003 : 3개 영역 Read
		//F8   : LCR CheckSum 값
		strValue.Format(":010300010003F8\r\n");

		cPacket.SetData((char*)(LPCSTR)strValue, strValue.GetLength());
		bReturn = SendData(cPacket);

		for(size_t i = 0; i < strValue.GetLength(); i++)
		{
			stCh.Format(_T("%c"), (char*)(LPCSTR)strValue[i]);
			stPacket.Append(stCh);
		}

		DBGPRINT(_T("Send : %s\r\n"), stPacket);

		cPacket.Clear();
	}
	catch(const eRS232Error &e)
	{
		ErrorProcess(e);
	}
	return bReturn;

}