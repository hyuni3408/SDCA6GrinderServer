#include "stdafx.h"
#include "MVTime.h"
#include <time.h>
#include <ATLComTime.h>

CMVTime::CMVTime(void)
{
	//(CTime)*this = __super::GetCurrentTime();
}

CMVTime::CMVTime(LPCTSTR lpDate, LPCTSTR lpTime)
{
	SetTime(lpDate, lpTime);
}

CMVTime::CMVTime(int nYear, int nMonth, int nDay, int nHour, int nMin, int nSec, int nDST)
{
	SetTime(nYear, nMonth, nDay, nHour, nMin, nSec, nDST);
}

CMVTime::~CMVTime(void)
{
}

BOOL CMVTime::SetTime(const COleDateTime& otm)
{
	SYSTEMTIME	systemtime;
	otm.GetAsSystemTime(systemtime);
	(CTime&)*this = CTime(systemtime);

	return TRUE;
}

BOOL CMVTime::SetTime(LPCTSTR lpDate, LPCTSTR lpTime)
{
	CTime curTime = __super::GetCurrentTime();
	struct tm atm;
	curTime.GetLocalTm(&atm);

	if (lpDate)
	{
#ifdef _UNICODE
		swscanf_s(lpDate, _T("%d-%d-%d"), &atm.tm_year, &atm.tm_mon, &atm.tm_mday);
#else
		sscanf_s(lpDate, _T("%d-%d-%d"), &atm.tm_year, &atm.tm_mon, &atm.tm_mday);
#endif
		atm.tm_year -= 1900;
		atm.tm_mon -= 1;
	}
	if (lpTime)
#ifdef _UNICODE
		swscanf_s(lpTime, _T("%d:%d"), &atm.tm_hour, &atm.tm_min);
#else
		sscanf_s(lpTime, _T("%d:%d"), &atm.tm_hour, &atm.tm_min);
#endif
	atm.tm_sec = 0;
	atm.tm_isdst = -1;

	__time64_t mew_tm = _mktime64(&atm);

	(CTime&)*this = CTime(mew_tm);
	return TRUE;
}

BOOL CMVTime::SetTime(const std::string& strDate, const std::string& strTime)
{
	CTime curTime = __super::GetCurrentTime();
	struct tm atm;
	curTime.GetLocalTm(&atm);

	if ((int)strDate.size() > 0)
	{
		sscanf_s(strDate.c_str(), "%d-%d-%d", &atm.tm_year, &atm.tm_mon, &atm.tm_mday);
		atm.tm_year -= 1900;
		atm.tm_mon -= 1;
	}
	if ((int)strTime.size() > 0)
		sscanf_s(strTime.c_str(), "%d:%d", &atm.tm_hour, &atm.tm_min);
	atm.tm_sec = 0;
	atm.tm_isdst = -1;

	__time64_t mew_tm = _mktime64(&atm);

	(CTime&)*this = CTime(mew_tm);
	return TRUE;
}


BOOL CMVTime::SetTime2(LPCTSTR lpDate, LPCTSTR lpTime)
{
	CString	stDate = _T("");
	CString	stTime = _T("");
	//CString	stTmp = _T("123456");
	int nYear = 0, nMonth = 0, nDay = 0, nHour = 0, nMin = 0, nSec = 0;
	struct tm atm;

	stDate = lpDate;
	stTime = lpTime;

	nYear = _ttol(stDate.Left(4));
	nMonth = _ttol(stDate.Left(6).Right(2));
	nDay = _ttol(stDate.Right(2));


	nHour = _ttol(stTime.Right(5).Left(1)) + (_ttol(stTime.Left(1)) * 10);
	nMin = _ttol(stTime.Right(4).Left(2));
	nSec = _ttol(stTime.Right(2));

	atm.tm_year = nYear - 1900;
	atm.tm_mon = nMonth - 1;
	atm.tm_mday = nDay;
	atm.tm_hour = nHour;
	atm.tm_min = nMin;
	atm.tm_sec = nSec;
	atm.tm_isdst = -1;

	__time64_t	new_tm = _mktime64(&atm);
	ATLASSUME(!new_tm != -1);
	if (new_tm != -1)
		(CTime&)*this = CTime(new_tm);
	/*CTime curTime = __super::GetCurrentTime();
	struct tm atm;
	curTime.GetLocalTm(&atm);

	if(lpDate)
	{
		swscanf_s(lpDate, _T("%d-%d-%d"), &atm.tm_year, &atm.tm_mon, &atm.tm_mday);

	}*/

	return TRUE;
}

BOOL CMVTime::SetTime(int nYear, int nMonth, int nDay, int nHour, int nMin, int nSec, int nDST)
{
	struct tm atm;
	atm.tm_year = nYear - 1900;
	atm.tm_mon = nMonth - 1;
	atm.tm_mday = nDay;
	atm.tm_hour = nHour;
	atm.tm_min = nMin;
	atm.tm_sec = nSec;
	atm.tm_isdst = nDST;

	__time64_t	new_tm = _mktime64(&atm);
	ATLASSUME(!new_tm != -1);
	if(new_tm != -1)
		(CTime&)*this = CTime(new_tm);

	return TRUE;

}

CString	CMVTime::GetDateStr(const CString& strFormat /* = DF_DEFAULT_DATE_FORMAT */)
{
	return __super::Format(strFormat);
}

CString CMVTime::GetTimeStr(const CString& strFormat /* = DF_DEFAULT_TIME_FORMAT */)
{
	return __super::Format(strFormat);
}

CString CMVTime::GetDateTimeStr(const CString& strFormat /* = DF_DEFAULT_DATETIME_FORMAT */)
{
	return __super::Format(strFormat);
}

void CMVTime::Subtract(int nDay, int nHour, int nMin, int nSec)
{
	CTimeSpan	ts(nDay, nHour, nMin, nSec);
	(CTime&)*this -= ts;
}

void CMVTime::Add(int nDay, int nHour, int nMin, int nSec)
{
	CTimeSpan	ts(nDay, nHour, nMin, nSec);
	(CTime&)*this += ts;

}