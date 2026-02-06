#pragma once
#include "stdafx.h"
#include <string>
using namespace std;


//////////////////////////////////////////////////////////////////////////


#pragma pack(push, 1)
typedef struct sInspectData
{
	char chStx = SCH;
	char chHead = -1;
	char chChannel = -1;
	
	SAutoRunInfo sGlassInfo;

	long nChippingCnt[2] = { 0, };
	DEVPOINT	dbtChippingSize[2][MAX_CRACK_CNT];
	DEVPOINT	dptChippingPos[2][MAX_CRACK_CNT];

	long lCrackCnt[2];
	long lCrackCareCnt[2];
	DEVPOINT	dbtCrackSize[2][MAX_CRACK_CNT];
	DEVPOINT	dbtCrackCareSize[2][MAX_CRACK_CNT];
	DEVPOINT	dptCrackPos[2][MAX_CRACK_CNT];
	DEVPOINT	dptCrackCarePos[2][MAX_CRACK_CNT];
	bool bUsedCrackCare = false;

	long nGrindNgCnt[2];
	bool bGringNG[2][100];
	double dblGrindData[2][100];
	DEVPOINT	dptGrindNgPos[2][100];

	long lSideNgCnt;
	bool bSideNG[200];
	double	dblSideTopData[200];
	double	dblSideGapData[200];
	double	dblSideBtmData[200];
	DEVPOINT	dptSidePos[200];

	long lSideChippingCnt;
	long lSideChippingCareCnt;
	DEVPOINT	dbtSideChippingSize[MAX_CRACK_CNT];
	DEVPOINT	dbtSideChippingPos[MAX_CRACK_CNT];

	bool bCurved_LorR_Crack[2];
	bool bCurved_Side;
	double dblCurved_LorR_Crack[2];
	double m_dCurved_Side;

	bool bCcutLengthErrorL;
	bool bCcutLengthErrorR;
	double dblCcutLengthLX;
	double dblCcutLengthLY;
	double dblCcutLengthRX;
	double dblCcutLengthRY;
	bool bSideChippingNg;
	bool bSideChippingCareNg;

	DEVPOINT	pTestPoint;
	TCHAR cTest;

	char chECH = ECH;
}SInspectData, *pInspectData;
#pragma pack(pop)


//////////////////////////////////////////////////////////////////////////


class CTcpPacket
{
public:
	CTcpPacket::CTcpPacket() { };
	virtual CTcpPacket::~CTcpPacket() { };

	//////////////////////////////////////////////////////////////////////////
	// Send Packet Data
public:
	bool RecvInterfacePacket(Ravid::Framework::CPacket * pPacket, SInterfacePacket& sData);
	bool RecvInspectPacket(Ravid::Framework::CPacket * pPacket, CHAMFER_DATA& sData);
//	bool RecvImagePacket(Ravid::Framework::CPacket * pPacket, SInterfacePacket& sInterfaceInfo);

	bool CheckSTX(std::vector<char>& vctData);

	bool SendInterfacePacket(CDeviceTcpServer* pClient,SInterfacePacket& sData);
	bool SendInspectPacket(SInspectData& sData);
private:
	std::vector<char> m_vctInterfacePacketRecv;
	std::vector<char> m_vctInspectPacketRecv;
	std::vector<char> m_vctImagePacketRecv;
};