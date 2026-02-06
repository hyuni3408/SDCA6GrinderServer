#pragma once

class CFormViewMain : public CRavidFormViewBase
{
	DECLARE_DYNCREATE(CFormViewMain)

protected:
	CFormViewMain();
	virtual ~CFormViewMain();

public:
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_FORM_VIEW_MAIN };
#endif
#ifdef _DEBUG
	virtual void AssertValid() const;
#ifndef _WIN32_WCE
	virtual void Dump(CDumpContext& dc) const;
#endif
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);

	DECLARE_MESSAGE_MAP()

private:
	enum eName
	{
		eName_Model = 0,

		//---------------------------//
		eName_NetWork_Group,
		eName_Short_Client,
		eName_Long_Client,
		//---------------------------//

		//---------------------------//
		eName_Short_Group,
		eName_Short_GlassID,
		eName_Short_FlowID,
		eName_Short_StepID,
		eName_Short_LotID,
		//---------------------------//
		
		//---------------------------//
		eName_Short_Step_Read,
		eName_Short_Step_MelsecOn,
		eName_Short_Step_SenSorOn,
		eName_Short_Step_GrabStart,
		eName_Short_Step_GrabEnd,
		eName_Short_Step_InspectEnd,
		eName_Short_Step_Result,
		eName_Short_Step_SendData,
		eName_Short_Step_Finish,
		//---------------------------//

		//---------------------------//
		eName_Long_Group,
		eName_Long_GlassID,
		eName_Long_FlowID,
		eName_Long_StepID,
		eName_Long_LotID,
		//---------------------------//

		//---------------------------//
		eName_Long_Step_Read,
		eName_Long_Step_MelsecOn,
		eName_Long_Step_SenSorOn,
		eName_Long_Step_GrabStart,
		eName_Long_Step_GrabEnd,
		eName_Long_Step_InspectEnd,
		eName_Long_Step_Result,
		eName_Long_Step_SendData,
		eName_Long_Step_Finish,
		//---------------------------//

		eNameCount,


	};

	enum eTitle
	{
		eTitle_Model = 0,
		//---------------------------//
		eTitle_Short_GlassID,
		eTitle_Short_FlowID,
		eTitle_Short_StepID,
		eTitle_Short_LotID,
		//---------------------------//


		//---------------------------//
		eTitle_Long_Group,
		eTitle_Long_GlassID,
		eTitle_Long_FlowID,
		eTitle_Long_StepID,
		eTitle_Long_LotID,
		//---------------------------//
		
		eTitleCount,
	};

	enum eBtn
	{
		eBtn_ShortLight = 0,
		eBtn_LongLight,

		eBtnCount,
	};

	
  	CGradientStaticEx m_stName[eNameCount];
  	CGradientStaticEx m_stLable[eTitleCount];
 
  	CButtonST m_Btn[eBtnCount];

	CImage asd;


	bool m_bClientState[(int)eServerInfo::eSocketServerCount];

	eSeqStep m_ClientSeqState[(int)eServerInfo::eSocketServerCount] = { eSeqStep::eSeqStep_UnKnown, };

public:
	afx_msg void OnSize(UINT nType, int cx, int cy);
	virtual void OnInitialUpdate();
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg void OnDestroy();


	CCriticalSection m_csClientState;

	void	SetClientPCState(int nChannel, bool bFlag)
	{
		m_csClientState.Lock();
		m_bClientState[nChannel] = bFlag;
		m_csClientState.Unlock();

	}

	bool	GetClientPCState(int nChannel)
	{
		return m_bClientState[nChannel];
	}


	void	SetNetWorkState();


	CCriticalSection m_csClientSeqState;

	void	SetClientSeqState(int nClient, eSeqStep eState)
	{
		m_csClientState.Lock();
		m_ClientSeqState[nClient] = eState;
		m_csClientState.Unlock();

	}

	eSeqStep	GetClientSeqState(int nClient)
	{
		return m_ClientSeqState[nClient];
	}

	void	ClearClientState()
	{
		m_csClientSeqState.Lock();
		for (int i = 0; i < (int)eServerInfo::eSocketServerCount;++i)
			m_ClientSeqState[i] = eSeqStep::eSeqStep_UnKnown;

		m_csClientSeqState.Unlock();
	}


	void	SetState();


	afx_msg void OnBnClickedBtShortLightOff();
	afx_msg void OnBnClickedBtLongLightOff2();
	CRavidImage ri;
	CRavidImage riTest;

	afx_msg void OnBnClickedBtLongLightOff3();
	afx_msg void OnBnClickedBtLongLightOff5();
	afx_msg void OnBnClickedBtLongLightOff4();
	afx_msg void OnBnClickedBtLongLightOff8();
	afx_msg void OnBnClickedBtLongLightOff11();
	afx_msg void OnBnClickedBtLongLightOff9();
	afx_msg void OnBnClickedBtLongLightOff10();
	afx_msg void OnBnClickedBtLongLightOff12();
	afx_msg void OnBnClickedBtLongLightOff13();
	afx_msg void OnBnClickedBtLongLightOff7();




	void	SetLableColorTest(int nIndex);
	void	SetLableColorTest2(int nIndex);

	void ClearLableColorTest();
	void ClearLableColorTest2();
	afx_msg void OnBnClickedBtShortMelseconTest();
	afx_msg void OnBnClickedBtShortSensoronTest();
	afx_msg void OnBnClickedBtLongMelseconTest();

	void SetGlassData(int nIndex, CString strGlassID, CString strFlowID, CString strStepID, CString strLotID);


	PROCESS_INFORMATION pinfo;
	afx_msg void OnBnClickedBtPTest();
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
};
