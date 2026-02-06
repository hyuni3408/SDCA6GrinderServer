#include "stdafx.h"
#include "CStopWatch.h"


CStopWatch::CStopWatch()
{
	m_dwStartTime = 0;
	m_dwElapsed = 0;;
	m_bIsStop = true;
}


CStopWatch::~CStopWatch()
{
}

void CStopWatch::Start()
{
	m_bIsStop = false;
	if (m_dwStartTime == 0)
		m_dwStartTime = ::GetTickCount();
}

void CStopWatch::Stop()
{
	m_bIsStop = true;
	m_dwElapsed = ::GetTickCount() - m_dwStartTime;
}

void CStopWatch::Reset()
{
	m_dwStartTime = ::GetTickCount();
}

void CStopWatch::ResetStart()
{
	Stop();
	Reset();
	Start();
}

DWORD CStopWatch::GetElapsedMS()
{
	if (m_bIsStop)
	{
		return m_dwElapsed;
	}
	else
	{
		return ::GetTickCount() - m_dwStartTime;
	}
}