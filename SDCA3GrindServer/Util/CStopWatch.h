#pragma once
class CStopWatch
{
public:
	CStopWatch();
	virtual ~CStopWatch();

	void Start();
	void Stop();
	void Reset();

	void ResetStart();

	DWORD GetElapsedMS();

	bool IsRunning() { return m_bIsStop == false; }

private:
	DWORD m_dwStartTime;
	DWORD m_dwElapsed;
	bool m_bIsStop;
};

