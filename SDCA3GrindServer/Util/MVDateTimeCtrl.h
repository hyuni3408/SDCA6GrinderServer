#pragma once

#include <afxdtctl.h>

#define MV_TIME_FORMAT			_T("HH:mm")
#define MV_TIME_SEC_FORMAT		_T("HH:mm:ss")
#define MV_DATE_FORMAT			_T("yyyy-MM-dd")

#define MV_ALLTIME_START		_T("00:00")
#define MV_ALLTIME_END			_T("23:59")
#define MV_DAYTIME_START		_T("08:31")
#define MV_DAYTIME_END			_T("20:30")
#define MV_NIGHTTIME_START		_T("20:31")
#define MV_NIGHTTIME_END		_T("08:30")

enum {
	DS_DATE_MONTH = 0,
	DS_DATE_DAY = 1,
	DS_DATE_PLATE = 2
};// DS_DAY_TYPE;

enum {
	DS_TIME_ALL = 0,
	DS_TIME_DAYLIGHT = 1,
	DS_TIME_NIGHTLIGHT = 2
};// DS_TIME_TYPE;

class CMVDateTimeCtrl : public CDateTimeCtrl
{
public:
	CMVDateTimeCtrl(void);
	virtual ~CMVDateTimeCtrl(void);

	void InitInstance(BOOL isTimeFormat, LPCTSTR lpszTime = NULL);

	void SetCurrentTime();
	BOOL SetTimeStr(LPCTSTR lpszTime);
	CString GetTimeStr();
	CString GetDateStr();

	void SetDateBefore(UINT nBeforeDate = 1);
	void SetDateAfter(UINT nAfterDate = 1);

	BOOL IsTimeFormat();	// FALSE = Date_Format, TRUE = Time_Format

	void SetFont(const LOGFONT& lf, BOOL bRedraw = TRUE);

	CMVDateTimeCtrl& operator=(const CMVDateTimeCtrl& ctrl);

	virtual void PreSubclassWindow();

private:
	CFont m_font;
};

