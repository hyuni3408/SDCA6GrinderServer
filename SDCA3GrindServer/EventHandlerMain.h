#pragma once


//통합 관리 Handler 작성.....


class CEventHandlerMain : public Ravid::Framework::CEventHandlerBase
{
public:
	CEventHandlerMain();
	virtual ~CEventHandlerMain();

	virtual void OnInspect(_In_ Algorithms::CRavidImage* pImgInfo, _In_ int nInspectionType, _In_opt_ CRavidImageView* pView = nullptr, _In_opt_ int nChannel = -1) { }
	virtual void OnTeach(_In_ Algorithms::CRavidImage* pImgInfo, _In_ CTeachingObject* pTeachingObject, _In_opt_ CRavidImageView* pView = nullptr, _In_opt_ int nChannel = -1) { }
	virtual void OnAcquisition(_In_ Ravid::Algorithms::CRavidImage* pImgInfo, _In_ int nChannel, _In_opt_ Ravid::Framework::CRavidImageView* pView = nullptr, _In_opt_ Ravid::Device::CDeviceBase* pDevice = nullptr) { }
	virtual void OnReceivingPacket(_In_ CPacket* pPacket, _In_ Device::CDeviceBase* pDevice);
	virtual void OnLogMessage(_In_ SRavidLogData* pLogData) { }

	virtual void OnSequenceStart();
	virtual void OnSequencePause();
	virtual void OnSequenceStop();

	virtual void OnOpenModel(_In_ CModelInfo* pModelInfo);
	virtual void OnCloseModel(_In_ CModelInfo* pModelInfo);
	virtual void OnNewModel(_In_ Ravid::Framework::CModelInfo* pModelInfo);
	virtual void OnCopyModel(_In_ Ravid::Framework::CModelInfo* pModelInfo);
	virtual void OnDeleteModel(_In_ int nModelNumber);

	virtual void OnModelParameterSaveChanged();
	virtual void OnCloseModelManager();
	virtual void OnModelTableSaveChanged(_In_ ERavidTableEventModelManager eEvent, _In_ CModelInfo* pModelInfo, _In_ CString strPreValue);

	virtual CEventHandlerBase::EEventHandlerCloseMethod OnClose();
	virtual void OnTerminate();

private:
	


	bool m_bDeviceInit[(int)eDeviceInfo::eDeviceCount];


	
	//Thread......
		//Driver
	ThreadContext*		m_pDriverPer;
	volatile bool		m_bDriverPer;
	CCriticalSection	m_csDriverPer;

	bool				StartDriverPerThread();
	void				StopDriverPerThread();

		//ftp
	ThreadContext*		m_pFTP;
	volatile bool		m_bFTP;
	CCriticalSection	m_csFTP;

	bool				StartFTPThread();
	void				StopFTPThread();

	//ResultMelsec
	ThreadContext*		m_pResultMelsec;
	volatile bool		m_bResultMelsec;
	CCriticalSection	m_csResultMelsec;

	bool				StartResultMelsecThread();
	void				StopResultMelsecThread();

	//ServerAlive  (IO)
	ThreadContext*		m_pAlive;
	volatile bool		m_bAlive;
	CCriticalSection	m_csAlive;

	bool				StartAliveThread();
	void				StopAliveThread();

	//Read Melsec
	ThreadContext*		m_pMelsec;
	volatile bool		m_bMelsec;
	CCriticalSection	m_csMelsec;

	CCriticalSection	m_cWritesMelsec;

	bool				StartMelsecThread();
	void				StopMelsecThread();

	////////////////////////////////////////////////////////////////////////
	//Pc State
	word	m_wPcState[DF_PC_STATE_COUNT];

	volatile bool	m_bThreadPcState;
	ThreadContext*	m_pThreadPcState;
	bool			StartThreadPcState();
	void			StopThreadPcState();

	bool ResponcePcState();

	word			m_wPreTemplature;
	CString			m_strPreVersion;


	bool				InitDevice();
	bool				TerminateDevice(eDeviceInfo nIndex);

	short    m_nRead_B_Area[(int)EAreaReadB::EReadAreaB_Count / 16 + 1] = { 0, };
	short    m_nRead_W_Area[(int)EAreaReadW::EReadAreaW_Count] = { 0, };


	short    m_nWrite_B_Area[(int)EAreaWriteB::EAreaB_Count / 16 + 1] = { 0, };
	short    m_nWrite_W_Area[(int)EAreaWriteW::EAreaW_Count] = { 0, };

	SModelModelParam m_modelParam;
	CModelCtrl m_modelCtrl;

	//ID
	CString m_strFlowID[(int)eSlaveInfo::eSocketSlaveCount];
	CString m_strStepID[(int)eSlaveInfo::eSocketSlaveCount];
	CString m_strLotID[(int)eSlaveInfo::eSocketSlaveCount];
	CString m_strComment[(int)eSlaveInfo::eSocketSlaveCount];
	CString m_strGlassID[(int)eSlaveInfo::eSocketSlaveCount];
	CString m_strProductKind[(int)eSlaveInfo::eSocketSlaveCount];
	int m_nTickness[(int)eSlaveInfo::eSocketSlaveCount] = { 0, };
	CString m_strPPid[(int)eSlaveInfo::eSocketSlaveCount];

public:

	bool				InitHandler();
	

	bool				InitThread();

	bool				TerminateThread();


	bool m_bSocketState[2] = { false, };
	void SetSocketState(int nIndex, bool bState) { m_bSocketState[nIndex] = bState; }
	bool GetSocketState(int nIndex) { return m_bSocketState[nIndex]; }

	CMVSolTrigger m_cMVSol[(int)TRIGGER::TRIGGER_COUNT];
	CMVSolTrigger* GetMVSol(int nIndex) { return &m_cMVSol[nIndex]; }

	void MVSolOpen(int nTrigger,std::string strPortNumber);

	void MVSolTerminate(int nTrigger);

	bool SetMVSolTrigger(int nTrigger,int nTriggerCH, EPacketDir eDir);

	void AllClearMVSolTrigger();

	void ClearMVSolTriggerBeforeGrab(int nTrigger);


	
	//DIO
	bool				OutIOAlive(int nUnit,bool bOn);
	bool				IsInSensor(int nUnit);

	



	CRavidGraphView* GetImageGraphView(eGraphView eIndex);

	void TestFuntion();

	CModelCtrl GetModelCtrl() const { return m_modelCtrl; }



	//melsec

	////////////////////////////////////////////////////////////////////////////
	//// Read IO
	bool					        ReadMelsecPLCIO(EAreaReadB eAddress);
	//bool					        ReadMelsecVisionIO(EAreaB eAddress);
	//
	//// Read Data			        
	bool 					        ReadMelsecWord(EAreaReadW eAddress,short *nData,int nSize);
	bool 					        ReadMelsecWord(EAreaReadW eAddress,long *nData,int nSize);
	//long					        ReadMelsecVisionWord(EAreaW eAddress);
	//
	////////////////////////////////////////////////////////////////////////////
	//// Write IO
	bool					        WriteMelsecVisionIO(EAreaWriteB eAddress, bool bSignal);
	bool							ClearVisionIO(int nBlock = 0);
	//jhnam Add
	bool							WriteMelsecVisionAliveIO(EAreaWriteB eAddress, long nData);
	//// Write Data			        
	bool					        WriteMelsecVisionData(EAreaWriteW eAddress, long nData);

	short							ConversionPLCDATA(const double& dVal);

	bool							FillMelsecShortData(short* sData, int& nSize, const GLASS_DATA& nData);
	bool					        WriteMelsecShortData(GLASS_DATA& nData);

	bool							FillMelsecLongData(short* sData, int& nLen, const GLASS_DATA& nData);
	bool					        WriteMelsecLongData(GLASS_DATA& nData);

	bool					        MakePLCWord(long nValue, long& nFirst, long& nSecond);

	bool							WriteResultData(EAreaWriteW eAddress, short* pData, long nSize);
	bool							WritePcStateData(EAreaWriteW eAddress, short* pData, long nSize);

	bool							ReadFlowID(eSlaveInfo sIndex,CString *strData);
	bool							ReadFlowID(eSlaveInfo sIndex);
	void							SetFlowID(eSlaveInfo eClient,CString strData)
	{
		m_strFlowID[(int)eClient].Format(_T("%s"),strData);
	
	}
	

	bool							ReadStepID(eSlaveInfo sIndex,CString *strData);
	bool							ReadStepID(eSlaveInfo sIndex);
	void							SetStepID(eSlaveInfo eClient, CString strData)
	{
		m_strStepID[(int)eClient].Format(_T("%s"), strData);

	}

	bool							ReadLotID(eSlaveInfo sIndex, CString *strData, int nSize  = 8 );
	bool							ReadLotID(eSlaveInfo sIndex);
	void							SetLotID(eSlaveInfo eClient, CString strData)
	{
		m_strLotID[(int)eClient].Format(_T("%s"), strData);

	}

	bool							ReadComment(eSlaveInfo sIndex, CString *strData, int nSize = 8);
	bool							ReadComment(eSlaveInfo sIndex);
	void							SetComment(eSlaveInfo eClient, CString strData)
	{
		m_strComment[(int)eClient].Format(_T("%s"), strData);

	}

	bool							ReadGlassID(eSlaveInfo sIndex,CString *strData);
	bool							ReadGlassID(eSlaveInfo sIndex);
	void							SetGlassID(eSlaveInfo eClient, CString strData)
	{
		m_strGlassID[(int)eClient].Format(_T("%s"), strData);

	}
	bool							ReadProductKind(eSlaveInfo sIndex,CString *strData);
	bool							ReadProductKind(eSlaveInfo sIndex);
	void							SetProductKind(eSlaveInfo eClient, CString strData)
	{
		m_strProductKind[(int)eClient].Format(_T("%s"), strData);

	}

	bool							ReadTickness(eSlaveInfo sIndex, short *nData);
	bool							ReadTickness(eSlaveInfo sIndex);
	void							SetTickness(eSlaveInfo eClient, int nData)
	{
		m_nTickness[(int)eClient] = nData ;

	}



// 	bool							ReadTickness(eSlaveInfo sIndex, short* nData);
// 	bool							ReadTickness(eSlaveInfo sIndex);
// 	void							SetTickness(eSlaveInfo eClient, int nData)
// 	{
// 		m_nTickness[(int)eClient] = nData;
// 
// 	}

	bool							ReadPPid(eSlaveInfo sIndex, CString* strData);
	void							SetPPid(eSlaveInfo eClient, CString strData)
	{
		m_strPPid[(int)eClient].Format(_T("%s"), strData);

	}

	//IO
	bool			GetIO(EIN_IO nIO);

	void			SetIO(EOUT_IO nIO,bool bState);


	//
	void CreatePolder_DB(int nUnit);




	bool asdasd = false;





	bool m_bLongMelsec = false;
	bool m_bShortMelsec = false;
	bool m_bShortSensor = false;

	void	SetLongMelsec(bool bFlag) {m_bLongMelsec = bFlag; };
	bool	GetLongMelsec() {return m_bLongMelsec;};
	
	void	SetShortMelsec(bool bFlag) { m_bShortMelsec = bFlag; };
	bool	GetShortMelsec() { return m_bShortMelsec; };

	
	void	SetShortSensor(bool bFlag) { m_bShortSensor = bFlag; };
	bool	GetShortSensor() { return m_bShortSensor; };


private:
	bool bDeviceNumFlag = false;

public:
	void SetDeviceNumFlag(bool bFlag) { bDeviceNumFlag = bFlag; }
	bool GetDeviceNumFlag() {
		return bDeviceNumFlag;
	}

public:
	void SaveBMP(const wchar_t* filename, const uint8_t* buffwe, int width, int height);

	void RunWriteResult();
public:
	void ClearAlarmBit(const GLASS_DATA::ePacketClinetType& nID);
	bool CheckResultNg(const GLASS_DATA::ePacketClinetType& nID, const GLASS_DATA& nData);

private:
	CString m_strLogTime[(int)EChannel_SOCKET::EChannel_Count];
	CString m_strLogTime2[(int)EChannel_SOCKET::EChannel_Count];
	CString m_strLogDate[(int)EChannel_SOCKET::EChannel_Count];
	CString m_strYearMonth[(int)EChannel_SOCKET::EChannel_Count];
public:
	void	SetLogDateTime(int nType);
	void	SetLogTime(int nType);
	void	SetLogDate(int nType) { CTime tm = CTime::GetCurrentTime(); m_strLogDate[nType].Format(_T("%04d%02d%02d"), tm.GetYear(), tm.GetMonth(), tm.GetDay()); }

	CString GetLogTime(int nType) { return m_strLogTime[nType]; }
	CString GetLogTime2(int nType) { return m_strLogTime2[nType]; }
	CString GetLogDate(int nType) { return m_strLogDate[nType]; }
	CString GetLogYearMonth(int nType) { return m_strYearMonth[nType]; }
};

