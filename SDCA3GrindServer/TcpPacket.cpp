#include "stdafx.h"
#include "TcpPacket.h"

bool CTcpPacket::RecvInterfacePacket(Ravid::Framework::CPacket * pPacket, SInterfacePacket& sData)
{
	bool bReturn = false;

	do
	{
		size_t szLength = 0;
		char* pPacketData = pPacket->GetData(szLength);

		m_vctInterfacePacketRecv.insert(m_vctInterfacePacketRecv.end(), pPacketData, pPacketData + szLength);

		CheckSTX(m_vctInterfacePacketRecv);

		szLength = m_vctInterfacePacketRecv.size();
		int nCheckSize = sizeof(SInterfacePacket);

		if(szLength >= nCheckSize)
		{
			if(m_vctInterfacePacketRecv.at(nCheckSize - 1) == ECH)
				memcpy(&sData, &m_vctInterfacePacketRecv.at(0), sizeof(SInterfacePacket));
				
			
				
			m_vctInterfacePacketRecv.erase(m_vctInterfacePacketRecv.begin(), m_vctInterfacePacketRecv.begin() + sizeof(SInterfacePacket));

		
		}
	
		bReturn = true;
		
	}
	while(false);

	return bReturn;
}

bool CTcpPacket::RecvInspectPacket(Ravid::Framework::CPacket * pPacket, CHAMFER_DATA& sData)
{
	bool bReturn = false;

	do
	{
		size_t szLength = 0;
		char* pPacketData = pPacket->GetData(szLength);

		m_vctInspectPacketRecv.insert(m_vctInspectPacketRecv.end(), pPacketData, pPacketData + szLength);

		CheckSTX(m_vctInspectPacketRecv);

		szLength = m_vctInspectPacketRecv.size();
		int nCheckSize = sizeof(CHAMFER_DATA);

		if(szLength >= nCheckSize)
		{
			if(m_vctInspectPacketRecv.at(nCheckSize - 1) == ECH)
				memcpy(&sData, &m_vctInspectPacketRecv.at(0), sizeof(CHAMFER_DATA));

			m_vctInspectPacketRecv.erase(m_vctInspectPacketRecv.begin(), m_vctInspectPacketRecv.begin() + sizeof(CHAMFER_DATA));
		}

		bReturn = true;
	}
	while(false);

	return bReturn;
}
// 
// bool CTcpPacket::RecvImagePacket(Ravid::Framework::CPacket * pPacket)
// {
// 	bool bReturn = false;
// 
// 	do
// 	{
// 		
// 		bReturn = true;
// 	}
// 	while(false);
// 
// 	return bReturn;
// }

bool CTcpPacket::CheckSTX(std::vector<char>& vctData)
{
	bool bReturn = false;

	do
	{
		size_t szLength = vctData.size();

		if(!szLength)
			break;

		if(vctData.at(0) == SCH)
		{

		}
		else
		{
			auto iter = std::find(vctData.begin(), vctData.end(), SCH);
			if(iter != vctData.end())
			{
				vctData.erase(vctData.begin(), iter);
			}
			else
			{
				vctData.clear();
				break;
			}
		}

		bReturn = true;
	}
	while(false);

	return bReturn;
}

bool CTcpPacket::SendInterfacePacket(CDeviceTcpServer* pClient,SInterfacePacket & sData)
{
	bool bReturn = false;

	
	if(!pClient->IsInitialized() && pClient->Initialize() != EDeviceInitializeResult_OK)
		return false;


	

	pClient->Lock();
	CPacket Packet;
	Packet.Clear();
	Packet.SetData(reinterpret_cast<char*>(&sData), sizeof(SInterfacePacket));

	bool bResult = (pClient->Send(&Packet) == ECommSendResult_OK);

	pClient->Unlock();

	return bResult;


}

bool CTcpPacket::SendInspectPacket(SInspectData & sData)
{
	bool bReturn = false;

	do
	{
		CDeviceTcpServer* pClient = dynamic_cast<CDeviceTcpServer*>(CDeviceManager::GetDeviceByIndex(typeid(CDeviceTcpServer), 1));
		if (pClient)
		{
			if (!pClient->IsInitialized())
				if (!pClient->Initialize() == EDeviceInitializeResult_OK)
					break;

			pClient->Lock();
			CPacket Packet;
			Packet.Clear();
			Packet.SetData((char*)&sData, sizeof(SInspectData));

			if (pClient->Send(&Packet) != ECommSendResult_OK)
				break;

			pClient->Unlock();

			bReturn = true;
		}
		bReturn = true;
	}
	while(false);

	return bReturn;
}
