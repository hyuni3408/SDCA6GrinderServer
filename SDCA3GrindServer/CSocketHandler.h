#pragma once

#include "TcpPacket.h"
class CSocketHandler : public Ravid::Framework::CEventHandlerBase
{
public:
	CSocketHandler();
	virtual ~CSocketHandler();

	virtual void OnReceivingPacket(_In_ CPacket* pPacket, _In_ Device::CDeviceBase* pDevice);

private:
	CDeviceTcpServer* m_pServer[(int)ESocketHead::eSocketCount];

	/*std::vector<char>m_vecData;*/

	bool m_bFlag = false;

	CCriticalSection m_cs;
public:
	std::vector<char>m_vecData;
	std::vector<char>m_vecResultData;
	std::vector<char>m_vecImageData;

	void Initialiaze();
	void Terminate();

	word	m_wPcState[EChannel_Count][DF_PC_STATE_COUNT];


	SInterfacePacket m_sSendData;
	SInterfacePacket m_sRecvData;

	std::list<GLASS_DATA*> m_InspectListData;
	GLASS_DATA m_InspectResultData;

	void SetInspectResultData_Dev(GLASS_DATA* pData)
	{
		m_cs_Dev.Lock();

		GLASS_DATA* pNewData = new GLASS_DATA;
		pNewData->Clear();
		// Copy data from pData to pNewData
		*pNewData = *pData;


		m_InspectListData.push_back(pNewData);
		m_cs_Dev.Unlock();

	}

	GLASS_DATA ReadInspectResultData(int nChannel);


	//////////////////////////////////////////////////////////////////////////Interface
	SInterfacePacket* GetRecvData() { return &m_sRecvData; }
	SInterfacePacket* GetSendData() { return &m_sSendData; }



	CDeviceTcpServer* GetSocket(int nServer)
	{
		return m_pServer[nServer];
	};

	//Server갯수는 나중에 처리...
	bool GetSocketData(std::vector<char> *pData);

	void	SetSocketData(std::vector<char> vecData);
	

	CPerformanceCounter m_InspectTacTime;


	bool CheckSTX(std::vector<char>& vctData);

	std::vector<char> m_vctInterfacePacketRecv;
	std::vector<char> m_vctInspectPacketRecv;
	std::vector<char> m_vctImagePacketRecv;


	//////////////////////////////////////////////////////////////////////////
	// TCP
private:
	CCriticalSection m_cs_Dev;

	CTcpPacket* m_Tcp = nullptr;

	
	std::list<SInterfacePacket*> m_InterFacePaketData[EChannel_SOCKET::EChannel_Count];
	
	void SetPaketData_Dev(SInterfacePacket* pData) 
	{
		m_cs_Dev.Lock();

		SInterfacePacket* pNewData = new SInterfacePacket;
   // Copy data from pData to pNewData
		*pNewData = *pData;
		if (pNewData->chChannel == EChannel_SOCKET::EChannel_Short)
		{
			m_InterFacePaketData[EChannel_SOCKET::EChannel_Short].push_back(pNewData);
			CLogManager::Write(0, _T("[SOCKET 1] == Value (%d)"), pNewData->chChannel);

		}
		else if (pNewData->chChannel == EChannel_SOCKET::EChannel_Long)
		{
			m_InterFacePaketData[EChannel_SOCKET::EChannel_Long].push_back(pNewData);
			CLogManager::Write(0, _T("[SOCKET 2] == Value (%d)"), pNewData->chChannel);

		}
		else
		{
			CLogManager::Write(0, _T("[SOCKET 3] == Value (%d)"), pNewData->chChannel);
			delete pNewData;
			pNewData = nullptr;
		}

		m_cs_Dev.Unlock();

	}

	
	ThreadContext *		m_pSocketCheck;
	volatile bool		m_bSocketCheck;
	CCriticalSection	m_cSocketCheck;

	bool				StartSocketThread();
	
public:
	void				StopSocketThread();

	CTcpPacket* GetTcp()
	{
		return m_Tcp;
	}
	bool ReadInterface(int nChannel,EInterface eIO);
	int* ReadModelNo(int nIdnex);
	CString ReadFlowID(int nIdnex);

	bool WriteInterface(EInterface eIO, bool bOn,int nIdnex);
	bool WriteInterface(EInterface eIO, bool bOn, int nIdnex, CString strFlowID, CString strStepID, CString strLotID, CString strGlassID, CString strProductkind, CString strPPID, int nThickness);



	//////////////////////////////////////////////////////////////////////////
	void ClearAll()
	{
		m_cs_Dev.Lock();

		for (int i = 0; i < EChannel_SOCKET::EChannel_Count; i++)
		{
			Clear(i);
		}
		m_cs_Dev.Unlock();
	};

	void Clear(int nChannel)
	{
		for (SInterfacePacket* pData : m_InterFacePaketData[nChannel])
		{

			CLogManager::Write(0, _T("Data...??"));

			delete pData;
			pData = nullptr;

		}
		m_InterFacePaketData[nChannel].clear();
	}


	bool Fill_Result(OUT bool& bFlag, OUT std::vector<char>& vecResultData, IN CPacket* pPacket);
	bool Fill_ImageData(OUT bool& bFlag, OUT std::vector<char>& vecData, IN CPacket* pPacket);

	////////////////////////////////////////////////////////////////////////
	//Pc State
	volatile bool	m_bThreadPcState;
	ThreadContext*	m_pThreadPcState;
	bool			StartThreadPcState();
	void			StopThreadPcState();

	bool ResponcePcState(int nChannel);
};

