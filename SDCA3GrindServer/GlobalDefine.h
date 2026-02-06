#pragma once

#include "Def_Error.h"
#include "Def_stringConv.h"


#define LOGPATH_IMAGE					_T("D:\\02.Image Log")
#define LOGPATH_RESULT					_T("D:\\03.Result Log")
#define LOGPATH_PANNEL					_T("D:\\04.Sensor Log")
#define LOGPATH_WATER					_T("D:\\05.WaterSensor Log")
#define LOGPATH_VIDEO					_T("D:\\06.Video Log")
#define LOGPATH_PLC					_T("D:\\07.PLC Log")

#define WM_VIEW_VISIBLE			(WM_USER + 999)
#define WM_USER_LOGINED			(WM_USER + 998)
#define WM_TOOLBOX_INITILZED	(WM_USER + 997)


#define UM_EASYTOOL_CAMERA				(WM_USER + 0x0101)
#define UM_EASYTOOL_SETTING				(WM_USER + 0x0102)
#define UM_EASYTOOL_ZOOM				(WM_USER + 0x0103)

#define IMAGE_X_SIZE 5120
#define IMAGE_Y_SIZE 5120

#define DF_PATH_MODEL_LOG _T("D:\\OLED_Recipe")
#define DF_PATH_INFO_LOG	_T("D:\\OLED_A6LCH01R_CLHU_VISION_SERVER\\Log\\")
#define DF_PATH_ERROR_LOG	_T("D:\\OLED_A6LCH01R_CLHU_VISION_SERVER\\ErrLog\\")

#define DF_PATH_REPORT_DB	_T("D:\\DB")
#define DF_PATH_REPORT_IMG	_T("D:\\IMAGE")


#if 1
#define DF_PATH_REPORT_SHORT_DB	_T("W:\\")
#define DF_PATH_REPORT_SHORT_IMG	_T("Y:\\")
#define DF_PATH_REPORT_LONG_DB	_T("X:\\")
#define DF_PATH_REPORT_LONG_IMG	_T("Z:\\")  
#else
#define DF_PATH_REPORT_SHORT_DB		_T("D:\\DB_Short")
#define DF_PATH_REPORT_SHORT_IMG	_T("D:\\IMAGE_Short")
#define DF_PATH_REPORT_LONG_DB		_T("D:\\DB_Long")
#define DF_PATH_REPORT_LONG_IMG		_T("D:\\IMAGE_Long")
#endif // 0




#define IMAGE_X_SIZE 5120
#define IMAGE_Y_SIZE 5120

#define FORM_BK_COLOR (RGB(220, 220, 220))
#define FORM_FORE_COLOR (RGB(100, 100, 100))

#define MENU_BTN_BACK_COLOR (RGB(220, 220, 220))
#define MENU_BTN_FORE_COLOR (RGB(0, 0, 0))

#define MENU_BTN_MOUSE_ON_BK_COLOR (RGB(210, 210, 210))
#define MENU_BTN_MOUSE_DOWN_BK_COLOR (RGB(190, 190, 190))

#define MENU_BTN_MOUSE_ON_FG_COLOR (RGB(0, 0, 0))
#define MENU_BTN_MOUSE_DOWN_FG_COLOR (DARKBLUE)

#define MACHINE_DEFFER 1			//

#define MANUAL_PAGE_BK_COLOR (RGB(220, 220, 220))
#define MANUAL_PAGE_FG_COLOR (RGB(64, 64, 64))

#define SENSOR_OFF_COLOR	(LIGHTGRAY)
#define SENSOR_ON_COLOR		(RGB(0, 170, 0))

#define Dev_B                           23
#define Dev_W                           24

#define MELSEC_ADDRESS_START_AEAR_B		0x400
#define MELSEC_ADDRESS_START_AEAR_W		0x400

#define MELSEC_ADDRESS_READ_AEAR_B		0x100
#define MELSEC_ADDRESS_READ_AEAR_W		0x100


#define SCH '#'
#define ECH '$'

#define DF_PC_STATE_COUNT	(10)

#define SOCKET_INTERVAL	(100)
#define PC_STATE_INTERVAL	(5000)

#define DF_END_INTERVAL	(200)

#define DF_PLC_DECIMAL	(1000.)
#define DF_GRIND_DATA_COUNT	(35)
#define DF_SIDE_DATA_COUNT	(225)

#define RANGE_IN(x, x1, x2)		((((x)>=(x1)) && ((x)<=(x2))) ? (true) : (false))

#define DYNAMICCAST_HANDLER(wnd, id)  dynamic_cast<wnd*>(CEventHandlerManager::GetEventHandler(id));
#define DYNAMICCAST_DEVICE(wnd, id)   dynamic_cast<wnd*>(CDeviceManager::GetDeviceByIndex(typeid(wnd), id));
#define DYNAMICCAST_FINDVIEW(wnd, id) dynamic_cast<wnd*>(CUIManager::FindView(typeid(wnd), id));

#define DF_INTERVAL_1us		(1)
#define DF_INTERVAL_10us	(DF_INTERVAL_1us * (10))
#define DF_INTERVAL_100us	(DF_INTERVAL_10us * (10))
#define DF_INTERVAL_1S		(DF_INTERVAL_100us * (10))
#define DF_INTERVAL_10S		(DF_INTERVAL_1S * (10))
#define DF_INTERVAL_15S		(DF_INTERVAL_1S * (15))

#define PXL_RESOLUTION_CRACK	(0.014)
#define PXL_RESOLUTION_SIDE		(0.0055)
#define PXL_RESOLUTION_GRIND	(0.0043125000000)

#define USE_SERVER
#define USE_LONG

typedef std::vector<std::string> VecString;


////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// IO Address

enum ePosition
{
	ePosition_Top = 0,
	ePosition_Btm,

	ePosition_MAX,
};

typedef enum tagEReportType
{
	EReport_NG = 0,
	EReport_OK,
	EReport_All,

}EReportType;

enum eReportCol
{
	eReportCol_Date = 0,
	eReportCol_Time,
	eReportCol_GlassID,
	eReportCol_LotID,
	eReportCol_ClientType,

	eReportCol_Left_Start,
	eReportCol_Left_End,
	eReportCol_Right_Start,
	eReportCol_Right_End,

	eReportCol_Left_Cnt_Crack,
	eReportCol_Left_Cnt_Chipping,
	eReportCol_Left_Cnt_Screach,
	eReportCol_Left_Cnt_Particle,

	eReportCol_Right_Cnt_Crack,
	eReportCol_Right_Cnt_Chipping,
	eReportCol_Right_Cnt_Screach,
	eReportCol_Right_Cnt_Particle,

	eReportCol_Top_Start,
	eReportCol_Top_End,
	eReportCol_Btm_Start,
	eReportCol_Btm_End,

	eReportCol_Top_Cnt_CcutTop,
	eReportCol_Top_Cnt_CcutBtm,
	eReportCol_Btm_Cnt_CcutTop,
	eReportCol_Btm_Cnt_CcutBtm,

	eReportCol_Top_Cnt_Grind,
	eReportCol_Btm_Cnt_Grind,

	eReportCol_Comment,

	eReportCol_Empty,

	eReportCol_MAX,
};

typedef enum Crack_Cam
{
	CRACK_LEFT = 0,
	CRACK_RIGHT,

	CRACK_MAX,
}Crack_Cam_e;

enum eSequence
{
	eSequence_Long = 0,
	eSequence_Short,

	eSequence_Count,
};

enum EViewType
{
	EViewType_Graph_GrindTop = 0,
	EViewType_Graph_GrindBtm,
	EViewType_Graph_SideTop,
	EViewType_Graph_SideGap,
	EViewType_Graph_SideBtm,
	EViewType_Graph_Etc01,
	EViewType_Graph_Etc02,

	EViewType_MainView,
	EViewType_FormView_Graph,
	EViewType_FormView_Top,
	EViewType_FormView_DefectReview,
	EViewType_FormView_DefectThumbnail,

	EViewType_Count,
};

enum eUIConfigurationNum
{
	eUI_NonMain = 0,
	eUI_GraphMain,
	eUI_DefectReview,

};


enum class ESocketHead
{
	EHead_Unknown = -1,
	eInterface= 0,
	eResult,
	eImage,
	eSub,
	eSocketCount,
};


enum EHead
{
	EHead_Unknown = -1,
	EHead_Seq = 0,
	EHead_Image,
	EHead_Result,
};

enum EChannel_SOCKET
{
	E_Unknown = -1,
	EChannel_Short = 0,
	EChannel_Long,

	EChannel_Count,

};

enum class EInterface
{
	EInterface_Start = 0,

	EInterface_GrabStart,
	EInterface_GrabEnd,

	EInterface_InspectStart,
	EInterface_InspectEnd,

	EInterface_MsgDataRefresh,

	EInterface_CurvedStart,

	EInterface_CurPcState,

	EInterface_REQ_Start,
	EInterface_REQ_Stop,

	EInterface_Count,
};

enum class ECrackCamPos
{
	ECrackCamPos_Top = 0,
	ECrackCamPos_Btm,

	ECrackCamPos_MAX,
};


enum EIN_IO
{
	EIN_0 = 0,
	EIN_1,
	EIN_2,
	EIN_3,
	EIN_4,
	EIN_5,
	EIN_6,
	EIN_7,
	EIN_8,
	EIN_9,

	EIN_COUNT,
};

enum EOUT_IO
{
	EOUT_0 = 0,
	EOUT_1,
	EOUT_2,
	EOUT_3,
	EOUT_4,
	EOUT_5,
	EOUT_6,
	EOUT_7,
	EOUT_8,
	EOUT_9,

	EOUT_COUNT,

};
//

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Melsec Address
enum class EAreaWriteB
{
	EAreaB_Short_Alive = 0x0000,
	EAreaB_Short_Ready = 0x0001,
	EAreaB_Short_Busy  = 0x0002,
	EAreaB_Short_Ok = 0x0004,
	EAreaB_Short_Ng = 0x0005,
	EAreaB_Short_Alarm = 0x0006,
	
	EAreaB_Short_Crack_Alram_Left = 0x0020,
	EAreaB_Short_Crack_Alram_Right = 0x0021,
	
	EAreaB_Short_Chipping_Alram_Left = 0x0030,
	EAreaB_Short_Chipping_Alram_Right = 0x0031,
	
	EAreaB_Short_CCut_Lenght_Alram_Left_A = 0x0040,
	EAreaB_Short_CCut_Lenght_Alram_Right_A = 0x0041,
	EAreaB_Short_CCut_Lenght_Alram_Left_B = 0x0042,
	EAreaB_Short_CCut_Lenght_Alram_Right_B = 0x0043,
	
	
	
	EAreaB_Long_Alive = 0x0100,
	EAreaB_Long_Ready = 0x0101,
	EAreaB_Long_Busy = 0x0102,
	EAreaB_Long_Ok = 0x0104,
	EAreaB_Long_Ng = 0x0105,
	EAreaB_Long_Alarm = 0x0106,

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
	
	EAreaB_Count   = 0x12FF,
};

enum class EAreaWriteW
{
	
	// PLC  //////////////////////////////////////////////////////////////////
	// W400 //////////////////////////////////////////////////////////////////
	EAreaW_Short_Curve_Left = 0x0000,
	EAreaW_Short_Curve_Right = 0x0001,
	EAreaW_Short_Data2 = 0x0002,
	EAreaW_Short_Data3 = 0x0003,
	EAreaW_Short_Data4 = 0x0004,
	EAreaW_Short_Data5 = 0x0005,
	EAreaW_Short_Data6 = 0x0006,
	EAreaW_Short_Data7 = 0x0007,
	EAreaW_Short_Data8 = 0x0008,
	EAreaW_Short_Data9 = 0x0009,

	EAraeW_Server_State = 0x0060,	//Version / Temp
	EAraeW_Short_State = 0x0070,
	EAraeW_Long_State = 0x0080,

	// W210 //////////////////////////////////////////////////////////////////

	// W500 //////////////////////////////////////////////////////////////////
	EAreaW_Long_Curve_Left = 0x0100,
	EAreaW_Long_Curve_Right = 0x0101,
	EAreaW_Long_Curve_Side = 0x0102,
	EAreaW_Long_ChippingCount = 0x0103,
	EAreaW_Long_CCutLenght_Left_X = 0x0104,
	EAreaW_Long_CCutLenght_Left_Y = 0x0105,
	EAreaW_Long_CCutLenght_Right_X = 0x0106,
	EAreaW_Long_CCutLenght_Right_Y = 0x0107,


	EAreaW_Long_GrindData_Top = 0x0110,  //20Ea...
	

	EAreaW_Long_GrindData_Bottom = 0x0140,  //20Ea...

	EAreaW_Long_GrindData_Min_Top = 0x0170,  
	EAreaW_Long_GrindData_Max_Top = 0x0171,
	EAreaW_Long_GrindData_Avg_Top = 0x0172,
	EAreaW_Long_GrindData_Min_Bottom = 0x0173,
	EAreaW_Long_GrindData_Max_Bottom = 0x0174,
	EAreaW_Long_GrindData_Avg_Bottom = 0x0175,


	EAreaW_Long_GrindData_SideTop = 0x0190, //150..

	EAreaW_Long_GrindData_SideGap = 0x0280, //150..

	EAreaW_Long_GrindData_SideBtm = 0x0370, //150..


	EAreaW_Last = 0x02C5, //150..

	EAreaW_Count = 0x12FF,
};







enum class EAreaReadB
{

// PLC  //////////////////////////////////////////////////////////////////
// B100 //////////////////////////////////////////////////////////////////
EAreaB_PLC_To_Vision_ShortStart = 0x0000,
EAreaB_PLC_To_Vision_ShortEnd = 0x0001,
EAreaB_PLC_To_Vision_LongStart = 0x0002,
EAreaB_PLC_To_Vision_LongEnd = 0x0003,


EReadAreaB_Count = 0x12FF,
};

enum class EAreaReadW
{

	EAreaW_PLC_To_Vision_ShortFlowID = 0x0000,
	EAreaW_PLC_To_Vision_ShortStepID = 0x0010,
	EAreaW_PLC_To_Vision_ShortLotID = 0x0020,
	EAreaW_PLC_To_Vision_ShortComment = 0x0028,
	EAreaW_PLC_To_Vision_ShortGlassID = 0x0030,
	EAreaW_PLC_To_Vision_ShortProductKind = 0x0040,
	EAreaW_PLC_To_Vision_ShortTickness = 0x0042,
	EAreaW_PLC_To_Vision_ShortPPID = 0x0045,

	EAreaW_PLC_To_Vision_LongFlowID = 0x0050,
	EAreaW_PLC_To_Vision_LongStepID = 0x0060,
	EAreaW_PLC_To_Vision_LongLotID = 0x0070,
	EAreaW_PLC_To_Vision_LongComment = 0x0078,
	EAreaW_PLC_To_Vision_LongGlassID = 0x0080,
	EAreaW_PLC_To_Vision_LongProductKind = 0x0090,
	EAreaW_PLC_To_Vision_LongTickness = 0x0092,
	EAreaW_PLC_To_Vision_LongPPID = 0x0095,


	EReadAreaW_Count = 0x12FF,
};


//Model
#pragma pack(push, 1)
struct SModelModelParam
{
	// 1.System parametar
	//    Trigger Param
	//       1'st Trigger Param
	ModelParam(long, lLineStratPoistion_0);
	ModelParam(long, lLineCycle_0);
	ModelParam(long, lLineEndTriggerCnt_0);
	ModelParam(long, lAreaTopStartPosition_0);
	ModelParam(long, lAreaTopCycle_0);
	ModelParam(long, lAreaTopEndTriggertCnt_0);
	ModelParam(long, lAreaBtmStartPosition_0);
	ModelParam(long, lAreaBtmCycle_0);
	ModelParam(long, lAreaBtmEndTriggertCnt_0);
	ModelParam(long, lSideStartPosition_0);
	ModelParam(long, lSideCycle_0);
	ModelParam(long, lSideEndTriggertCnt_0);
	//       2'st Trigger Param
	ModelParam(long, lLineStratPoistion_1);
	ModelParam(long, lLineCycle_1);
	ModelParam(long, lLineEndTriggerCnt_1);
	ModelParam(long, lAreaTopStartPosition_1);
	ModelParam(long, lAreaTopCycle_1);
	ModelParam(long, lAreaTopEndTriggertCnt_1);
	ModelParam(long, lAreaBtmStartPosition_1);
	ModelParam(long, lAreaBtmCycle_1);
	ModelParam(long, lAreaBtmEndTriggertCnt_1);
	ModelParam(long, lSideStartPosition_1);
	ModelParam(long, lSideCycle_1);
	ModelParam(long, lSideEndTriggertCnt_1);
	//       Light Value
	ModelParam(long, lShort_R_LightValue);
	ModelParam(long, lShort_L_LightValue);
	ModelParam(long, lLong_R_LightValue);
	ModelParam(long, lLong_L_LightValue);
	ModelParam(long, lChamfer_Upper_Coaxial_LightValue);
	ModelParam(long, lChamfer_Upper_Back_LightValue);
	ModelParam(long, lChamfer_Lower_Coaxial_LightValue);
	ModelParam(long, lChamper_Lower_Back_LightValue);
	ModelParam(long, lSidemount_Upper_LightValue);
	ModelParam(long, lSidemount_Lower_LightValue);
	ModelParam(long, lSidemount_Ring_LightValue);
	//       FTP System Data
	ModelParam(long, lFtp_Save_Option);
	ModelParam(long, lFtp_SignalFile_Option);
	ModelParam(CString, strFtp_IP);
	ModelParam(CString, strFtp_ID);
	ModelParam(CString, strFtp_Password);
	ModelParam(CString, strFtp_HomePath);
	ModelParam(long, lFtp_RetryCycleTime);
	ModelParam(long, lFtp_RetryCount);
	ModelParam(long, lFtp_LocalSaveOption);
	ModelParam(CString, strFtp_LocalHomePath);
	//       HDD Cleaner Check Param
	ModelParam(double, dbHdd_Disk_Percent);
	//       Melsec 메모리 번지 크랙 중알람 파라메터
	ModelParam(CString, str_MelsecCrackAlram_Short_L);
	ModelParam(CString, str_MelsecCrackAlram_Short_R);
	ModelParam(CString, str_MelsecCrackAlram_Long_L);
	ModelParam(CString, str_MelsecCrackAlram_Long_R);
	//       Melsec 메모리 번지 크랙(경)칩핑 알람 파라메타
	ModelParam(CString, str_MelsecCrackChippingAlram_Short_L);
	ModelParam(CString, str_MelsecCrackChippingAlram_Short_R);
	ModelParam(CString, str_MelsecCrackChippingAlram_Long_L);
	ModelParam(CString, str_MelsecCrackChippingAlram_Long_R);
	//       Melsec 메모리 번지 Ccut길이 파라메타
	ModelParam(CString, str_MelsecCcutAlram_L);
	ModelParam(CString, str_MelsecCcutAlram_R);
	//       Side Chipping 갯수 초과 알람 파라메타
	ModelParam(CString, str_MelsecSideChippingCareAlram);
	//       Ccut 길이 알람 전달 파라메타
	ModelParam(CString, str_MelsecCcutLengthA);
	ModelParam(CString, str_MelsecCcutLengthB);
	//       장변 사이드 알람 사용/미사용 파라메타
	ModelParam(long, lUseSideAlram);
	//       모니터링 아이피 Address
	ModelParam(CString, str_Monitoring_IpAdd1);
	ModelParam(CString, str_Monitoring_IpAdd2);
	//    장비 상태 관련 PLC Address
	ModelParam(CString, str_MelsecEquipAddress);
	//    모니터링 전송IP 파라메타 
	ModelParam(long, lCheckSendMonitoring);
	//       면취량 데이터 알람 파라메타
	ModelParam(long, lGrindNgLimitLeft);
	ModelParam(long, lGrindNgLimitRight);
};
#pragma pack(pop)


enum class eHandler
{
	eHandler_Main =0,
	eHandler_Socket,

	eHandlerCount,
};

enum class eGraphView
{
	eGraph_GrindTop = 0,
	eGraph_GrindBtm,
	eGraph_SideTop,
	eGraph_SideGap,
	eGraph_SideBtm,

	eGraphViewCount,
};

enum class eDeviceInfo
{
	eDevice_Client = 0,
	eDevice_MasterServer,
	eDevice_IO,
	eDevice_ShortTrigger,
	eDevice_LongTrigger,

	eDevice_Temp,



	eDevice_PLC,


	eDeviceCount,
};

enum class eClientInfo
{
	eSocket_Error = -1,
	eSocket_FTP,

	eSocketClientCount,
};

enum class eServerInfo
{
	eSocketServerError = -1,

	eSocketServerMaster = 0,

	eSocketServerCount,
};

enum class eSlaveInfo
{
	eSocketError = -1,

	eSocketSlave_Short = 0,
	eSocketSlave_Long,

	eSocketSlaveCount,
};


enum class eIOInfo
{
	eIOInfo_IO = 0,

	eIOInfoCount,
};

enum class eTriggerInfo
{
	eTriggerInfo_ShortTrigger = 0,
	eTriggerInfo_LongTrigger,

	eTriggerInfo_Count,

};



enum class eSeqStep
{
	eSeqStep_UnKnown = -1,

	eSeqStep_Ready = 0,
	eSeqStep_MelSecOn,
	eSeqStep_SensorOn,
	eSeqStep_GrabStart,
	eSeqStep_GrabEnd,
	eSeqStep_InspectEnd,
	eSeqStep_Result,
	eSeqStep_SendData,
	eSeqStep_End,


	eSeqStepCount,
};

enum EPacketDir
{
	// Direction
	EPacketDir_None = -1,

	EPacketDir_Send_Foward = 0,
	EPacketDir_Send_Foward_Ack,
	EPacketDir_Send_Backward,
	EPacketDir_Send_Backward_Ack,

};




enum class TRIGGER
{
	TRIGGER_SHORT = 0,
	TRIGGER_LONG,
	TRIGGER_COUNT,


};

enum EMelsec_Address_ReadArea
{
};


static LPCTSTR GetGraphName(eGraphView eType)
{
	static LPCTSTR lpszName[] =
	{
		_T("Graph View [Grind Top]"),
		_T("Graph View [Grind Btm]"),
		_T("Graph View [Side Top]"),
		_T("Graph View [Side Gap]"),
		_T("Graph View [Side Btm]"),
	};
	return lpszName[(int)eType];
}

static LPCTSTR g_szImageSave_Root[]
{
	_T("D Drive"),
	_T("E Drive"),
	_T("F Drive"),
};

typedef struct sFtpData
{
	CString	lpszFtp_save_option;
	CString	lpszFtp_signalfile_Option;
	CString	lpszFtp_address;
	CString	lpszFtp_login_id;
	CString	lpszFtp_login_password;
	CString	lpszFtp_home_path;

	long	lFtp_retry_term_time;
	long	lFtp_retry_count;

	CString	local_save_option;
	CString	local_home_path;

}
SFtpData, *LPFtpData;







typedef struct DEVPOINT
{
	double	x = 0.;
	double	y = 0.;


	DEVPOINT()
	{
		Clear();
	}
	void Clear()
	{
		x = 0;
		y = 0;
	}

	operator POINT()
	{
		POINT pt;

		pt.x = (long)x;
		pt.y = (long)y;

		return pt;
	}

	DEVPOINT& operator =(POINT& pt)
	{
		x = pt.x;
		y = pt.y;

		return *this;
	}
}
DEVPOINT, *LPSDEVPOINT;

#pragma pack(push, 1)
typedef struct InpectImageHeader
{
	DWORD	dwDevID;
	DWORD	dwIndex;
	DWORD	dwWidth;
	DWORD	dwHeight;
	size_t	dwImageSize;

	InpectImageHeader()
	{
		clear();
	}

	void clear()
	{
		dwDevID = 0;
		dwIndex = 0;
		dwWidth = 0;
		dwHeight = 0;
		dwImageSize = 0;
	}

	void FillInpectImageHeader(DWORD val0, DWORD val1, DWORD val2, DWORD val3)
	{
		dwDevID = val0;
		dwIndex = val1;
		dwWidth = val2;
		dwHeight = val3;
		dwImageSize = dwWidth * dwHeight;
	}
}InpectImageHeader, *LPInpectImageHeader;
#pragma pack(pop)

#pragma pack(push, 1)
typedef struct InpectImageData
{
	InpectImageHeader sHeader;
	BYTE*	bImgBuffer;

	InpectImageData()
	{
		clear();
	}

	void clear()
	{
		//chStx = '#';
		sHeader.clear();
		bImgBuffer = nullptr;
		//chEnd = '&';
	}

	void FillInpectImageData(EChannel_SOCKET eDev, DWORD dwIdx, CRavidImage& prvImg)
	{
		//chStx = '#';
		sHeader.FillInpectImageHeader((DWORD)eDev, dwIdx, (DWORD)prvImg.GetSizeX(), (DWORD)prvImg.GetSizeY());

		bImgBuffer = new BYTE[sHeader.dwImageSize];
		memcpy_s(bImgBuffer, sHeader.dwImageSize, prvImg.GetBuffer(), sHeader.dwImageSize);
		//chEnd = '&';
	}

	void ClearBuffer()
	{
		if (bImgBuffer != nullptr)
		{
			delete bImgBuffer;
			bImgBuffer = nullptr;
		}
		clear();
	}
}InpectImageData, *LPInpectImageData;
#pragma pack(pop)

typedef struct tagStSearchCondition
{
	CString strStartDate;
	CString strEndDate;
	CString strStartTime;
	CString strEndTime;

	void copy(const tagStSearchCondition& cond)
	{
		strStartDate = cond.strStartDate;
		strEndDate = cond.strEndDate;
		strStartTime = cond.strStartTime;
		strEndTime = cond.strEndTime;
	}
} StSearchCondition;