#pragma once
#include "stdafx.h"

//////////////////////////////////////////////////////////////////////////
//Address
#define EncoderResolution			0x0000

#define TriggerSetting				0x0004

#define TriggerOutChWidth			0x0008
#define StrobeOutChWidth			0x010C

#define SetVirtualEnCoderCH0		0x000C
#define SetVirtualEnCoderCH1		0x0010

#define SetClearCurrentPos			0x00D8
#define GetCurrentPositionX			0x00E4
#define GetCurrentPositionY			0x00E8

#define SetClearCount				0x00F8
#define GetDICount					0x00F0
#define GetTriggerCount				0x00F4
#define GetStrobeCount				0x0114

#define CameraLive					0x0118
#define	CameraLiveInterval			0x011C
#define CameraLiveStrobeDelay		0x0120

#define CameraGrab					0x012C

#define StartAxisXPositionAdd		0x0800
#define StartAxisYPositionAdd		0x0900
#define StartAxisXEnableAdd			0x0A00
#define StartAxisYEnableAdd			0x0B00
#define StartAxisXOffsetAdd			0x0C00
#define StartAxisYOffsetAdd			0x0D00

#define SaveParamMVSol				0x0F04
//////////////////////////////////////////////////////////////////////////
//Channel Sel
#define ENABLE_CH0					0x0001
#define ENABLE_CH1					0x0002
#define ENABLE_CH2					0x0004
#define ENABLE_CH3					0x0008
//////////////////////////////////////////////////////////////////////////
//Zero Position
#define EncoderPulseZero			(long)2147483648
//////////////////////////////////////////////////////////////////////////
const unsigned char STX = 0x02;
const unsigned char ETX = 0x03;
const unsigned char UNIQUECODE = 0x7D;
const unsigned char MAGICCODE = 0x20;

const unsigned char READ = 0x52;
const unsigned char WRITE = 0x57;

const unsigned char READACK = 0x72;
const unsigned char WRITEACK = 0x77;

const unsigned char STATE = 0x00;
//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

// using namespace Ravid;
// using namespace Ravid::Framework;
// using namespace Ravid::Device;

class CFormViewExample;

class CDeviceMVSolRS232C : public Ravid::Framework::CEventHandlerBase
{
public:
	CDeviceMVSolRS232C();
	~CDeviceMVSolRS232C();

public:
	//////////////////////////////////////////////////////////////////////////
	enum EMVSolCommand
	{
		EMVSolCommand_SetEncoderResolution = 0,

		EMVSolCommand_TriggerSetting,

		EMVSolCommand_TriggerSelOutChWidth,
		EMVSolCommand_StrobeSelOutChWidth,

		EMVSolCommand_TriggerEnable_X,
		EMVSolCommand_TriggerEnable_Y,

		EMVSolCommand_TriggerPosition_X,
		EMVSolCommand_TriggerPosition_Y,

		EMVSolCommand_TriggerInPositionOffset_X,
		EMVSolCommand_TriggerInPositionOffset_Y,

		EMVSolCommand_ClearEndcoder,
		EMVSolCommand_ClearCount,

		EMVSolCommand_SetVirtualEncodeCh0,
		EMVSolCommand_SetVirtualEncodeCh1,

		EMVSolCommand_SetLiveModeTrigger,
		EMVSolCommand_SetLiveModeTriggerInterval,
		EMVSolCommand_SetLiveModeTriggerStrobeDelay,

		EMVSolCommand_SetManualTrigger,

		EMVSolCommand_GetCurrentPositionX,
		EMVSolCommand_GetCurrentPositionY,

		EMVSolCommand_GetDICount,
		EMVSolCommand_GetTriggerCount,
		EMVSolCommand_GetStrobeCount,

		EMVSolCommand_SetSaveParam,
		EMVSolCommand_SetInitParam,
	};

	enum EMVSolCmd
	{
		EMVSolCmd_FirstSetting = 0,
		EMVSolCmd_CountClear,
		EMVSolCmd_DICount,
		EMVSolCmd_TrgPosX,
		EMVSolCmd_TrgPosY,
		EMVSolCmd_EnableTrgPosX,
		EMVSolCmd_EanbleTrgPosY,
		EMVSolCmd_OffsetTrgPosX,
		EMVSolCmd_OFfsetTrgPosY,

		EMVSolCmd_Count,
	};


	enum EMVSol_EncoderType
	{
		EMVSol_EncoderType_DIFF = 0,
		EMVSol_EncoderType_TTL,
		EMVSol_EncoderType_VIRTUAL,
	};

	enum EMVSol_EReadAndWrite
	{
		EMVSol_EReadAndWrite_Read = 0,
		EMVSol_EReadAndWrite_Write,
	};

	enum EMVSol_StartDI
	{
		EMVSol_StartDI_CH0 = 0,
		EMVSol_StartDI_CH1,
		EMVSol_StartDI_CH2,
		EMVSol_StartDI_CH3,
		EMVSol_StartDI_CH4,
		EMVSol_StartDI_CH5,
		EMVSol_StartDI_CH6,
		EMVSol_StartDI_HIGH,
		EMVSol_StartDI_LOW,
		EMVSol_StartDI_DISABLE,
	};

	enum EMVSol_AxisCh
	{
		EMVSol_AxisCh0 = 0,
		EMVSol_AxisCh1,
		EMVSol_AxisCh2,
		EMVSol_AxisCh3,
	};

	enum EMVSol_AxisNo
	{
		EMVSol_AxisNo_X = 0,
		EMVSol_AxisNo_Y,
	};

	enum EMVSol_OutTrgCh
	{
		EMVSol_OutTrgCh0 = 1,
		EMVSol_OutTrgCh1 = 2,
		EMVSol_OutTrgCh2 = 4,
		EMVSol_OutTrgCh3 = 8,
	};

	enum EMVSol_PositionX
	{
		EMVSol_PositionX_1 =0,
		EMVSol_PositionX_2,
		EMVSol_PositionX_3,
		EMVSol_PositionX_4,
		EMVSol_PositionX_5,
		EMVSol_PositionX_6,
		EMVSol_PositionX_7,
		EMVSol_PositionX_8,
		EMVSol_PositionX_9,
		EMVSol_PositionX_10,
		EMVSol_PositionX_11,
		EMVSol_PositionX_12,
		EMVSol_PositionX_13,
		EMVSol_PositionX_14,
		EMVSol_PositionX_15,
		EMVSol_PositionX_16,

		EMVSol_PositionX_Count,
	};

	enum EMVSol_PositionY
	{
		EMVSol_PositionY_1 = 0,
		EMVSol_PositionY_2,
		EMVSol_PositionY_3,
		EMVSol_PositionY_4,
		EMVSol_PositionY_5,
		EMVSol_PositionY_6,
		EMVSol_PositionY_7,
		EMVSol_PositionY_8,
		EMVSol_PositionY_9,
		EMVSol_PositionY_10,
		EMVSol_PositionY_11,
		EMVSol_PositionY_12,
		EMVSol_PositionY_13,
		EMVSol_PositionY_14,
		EMVSol_PositionY_15,
		EMVSol_PositionY_16,

		EMVSol_PositionY_Count,
	};

	enum EMVSol_PositionNo
	{
		EMVSol_PositionNo_0 = 0,
		EMVSol_PositionNo_1,
		EMVSol_PositionNo_2,
		EMVSol_PositionNo_3,
		EMVSol_PositionNo_4,
		EMVSol_PositionNo_5,
		EMVSol_PositionNo_6,
		EMVSol_PositionNo_7,
		EMVSol_PositionNo_8,
		EMVSol_PositionNo_9,
		EMVSol_PositionNo_10,
		EMVSol_PositionNo_11,
		EMVSol_PositionNo_12,
		EMVSol_PositionNo_13,
		EMVSol_PositionNo_14,
		EMVSol_PositionNo_15,


		EMVSol_PositionNo_Count,
	};

	//////////////////////////////////////////////////////////////////////////

public:
	bool SetMVSolBoard(int nDevNo, EMVSolCommand eCommand, long dwInData, EMVSol_EReadAndWrite eRW = EMVSol_EReadAndWrite_Write, int nPositionNo = 0, EMVSol_EncoderType eType = EMVSol_EncoderType_DIFF, EMVSol_StartDI eDI = EMVSol_StartDI_HIGH, EMVSol_AxisCh eAxisXCh = EMVSol_AxisCh0, EMVSol_AxisCh eAxisYCh = EMVSol_AxisCh0, EMVSol_OutTrgCh eOutTrg = EMVSol_OutTrgCh0);

	virtual void OnReceivingPacket(_In_ CPacket* pPacket, _In_ Device::CDeviceBase* pDevice);


	void SetEnableTrgOut(int nDevNo);
	void SetEnableTrgOutOn(int nDevNo);
	void SetEnableTrgOutOff(int nDevNo);

	bool SettingTrgPos(int nDevNo, std::vector<long long> vctPostion, bool bAxisX = true, bool bClearAll = false);

	void SetResetCount(int nDevNo);

	void SetFactoryInit(int nDevNo);

	
	void SetTrgOutChannel(int nDevNo, int nChannel);	

	//void SetTrgOption(int nDevNo, long lTriggerPluseWidth = 1000, EMVSol_OutTrgCh eOutTrgCh = EMVSol_OutTrgCh0);
   void SetTrgOption(int nDevNo, long lTriggerPluseWidth, EMVSol_OutTrgCh eOutTrgCh);

	//void SetTrgOption(int nDevNo, long lTriggerPluseWidth);

	void SetEncoderOption(int nDevNo, long lPulse = 1);
	//bool PreProcessingRecievingPacket(CPacket* pPacket, Device::CDeviceBase* pDevice, int nObjectID, CFormViewExample* pViewForm);
	//bool PreProcessingMvSol(CDeviceRS232C* m_pMvsol);
	
	CDeviceRS232C m_rsMVSol;

	
	//bool SetTriggerPositionX(int nDevNo, long dwData, int nPositionNo);

	//bool SetEnableTriggerX(int nDevNo, bool bEnable);


	//bool InitEnableTriggerX();

	//bool SetMVSolParam(EMVSolCmd eCmd, long dwData = 0, int nPosNo = 0);
	//bool SetMVSolParam(EMVSolCmd eCommand, CDeviceEuresysGrablinkFull* pGrabber, long dwData = 0, int nPosNo = 0);

protected:
	char m_cPacketSirial[1024];
	int m_nPacketsize;
	bool m_bPacketStart;
	CCriticalSection m_csSendLock;
};

class CDeviceMVSolRS232c
{
public:
	CDeviceMVSolRS232c();
	~CDeviceMVSolRS232c();

	
};