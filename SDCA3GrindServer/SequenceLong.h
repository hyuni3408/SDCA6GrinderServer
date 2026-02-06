#pragma once

class CSequenceLong : public Ravid::Framework::CSequenceInfo
{
public:
	CSequenceLong();
	virtual ~CSequenceLong();

	enum EStep
	{

		EStep_Idle = 0,
		EStep_Ready,
		EStep_Wait,

		EStep_Start,
		EStep_GrabStart,
		EStep_GrabEnd,

		EStep_InspectStart,
		EStep_InspectStartCheck,
		EStep_InspectEnd,
		EStep_InspectEndCehck,
		EStep_MsgDataRefresh,


		eTimeOut,
		eWrite_Alarm_On,
		eWrite_Alarm_Off,
		eTimeOut_Idle,

		EStep_End,

		EStep_SaveReport,
	};

public:
	bool m_bReset = false;
private:
	int  m_nResetRetryCnt = 0;
	bool m_bFlag = false;

protected:

	virtual void OnStart() { };
	virtual void OnPause() { };
	virtual void OnStop();

	virtual bool Work();

	EStep m_eStep = EStep_Idle;

	CPerformanceCounter m_pcTackTime;
	CPerformanceCounter m_TimeOut;

	CString	m_strGlass, m_strLot;
};

