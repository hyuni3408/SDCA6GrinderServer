#pragma once
#include "atltime.h"
#include "atlComTime.h"
#include <string>

#define DF_DEFAULT_DATE_FORMAT		_T("%Y-%m-%d")
#define DF_DEFAULT_TIME_FORMAT		_T("%H-%M-%S")
#define DF_DEFAULT_STIME_FORMAT		_T("%H%M%S")
#define DF_DEFAULT_DATETIME_FORMAT		_T("%Y-%m-%d %H-%M-%S")

class CMVTime : public CTime
{
public:
	CMVTime(void);
	CMVTime(LPCTSTR lpDate, LPCTSTR lpTime);
	CMVTime(int nYear, int nMonth, int nDay, int nHour, int nMin, int nSec, int nDST = -1);
	virtual ~CMVTime(void);

	BOOL SetTime(const COleDateTime& otm);
	BOOL SetTime(LPCTSTR lpDate, LPCTSTR lpTime);
	BOOL SetTime2(LPCTSTR lpDate, LPCTSTR lpTime);
	BOOL SetTime(const std::string& strDate, const std::string& strTime);
	BOOL SetTime(int nYear, int nMonth, int nDay, int nHour, int nMin, int nSec, int nDST = -1);

	CString GetDateStr(const CString& strFormat = DF_DEFAULT_DATE_FORMAT);
	CString GetTimeStr(const CString& strFormat = DF_DEFAULT_TIME_FORMAT);
	CString GetDateTimeStr(const CString& strFormat = DF_DEFAULT_DATETIME_FORMAT);

	void Subtract(int nDay, int nHour, int nMin, int nSec = 0);
	void Add(int nDay, int nHour, int nMin, int nSec = 0);
};