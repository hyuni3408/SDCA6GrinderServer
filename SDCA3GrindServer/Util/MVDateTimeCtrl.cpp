#include "stdafx.h"
#include "MVDateTimeCtrl.h"

// [2018/8/23 JGKIM] v1.0 생성
// 시간 포맷은 "HH:MM" 날짜 포맷은 "YYYY-mm-dd"


CMVDateTimeCtrl::CMVDateTimeCtrl(void)
{
}


CMVDateTimeCtrl::~CMVDateTimeCtrl(void)
{
	if (m_font.GetSafeHandle())
		m_font.DeleteObject();
}

void CMVDateTimeCtrl::InitInstance(BOOL isTimeFormat, LPCTSTR lpszTime /*= NULL*/)
{
	__super::SetFormat((isTimeFormat) ? MV_TIME_FORMAT : MV_DATE_FORMAT);
	if(lpszTime == NULL)
		SetCurrentTime();
	else
	{
		if( SetTimeStr(lpszTime) == FALSE )
			SetCurrentTime();
	}
}

void CMVDateTimeCtrl::SetCurrentTime()
{
	CTime tm = CTime::GetCurrentTime();
	__super::SetTime(&tm);
}

BOOL CMVDateTimeCtrl::SetTimeStr(LPCTSTR lpszTime)
{
	BOOL bRetv = FALSE;
	COleDateTime otm;
	if( otm.ParseDateTime(lpszTime) == true )
		bRetv = __super::SetTime(otm);

	return bRetv;
}

CString CMVDateTimeCtrl::GetTimeStr()
{
	CTime tm;
	__super::GetTime(tm);
	if((__super::GetStyle() & DTS_TIMEFORMAT) != DTS_TIMEFORMAT)
		tm = CTime::GetCurrentTime();
	return tm.Format(_T("%H:%M"));		// 23:09
	//return tm.Format(_T("%H:%M:%S"));		// 23:09:59

}

CString CMVDateTimeCtrl::GetDateStr()
{
	CTime tm;

	__super::GetTime(tm);
	if((__super::GetStyle() & DTS_TIMEFORMAT) == DTS_TIMEFORMAT)	// 시간 포맷인경우 현재 날짜 사용
		tm = CTime::GetCurrentTime();
	return tm.Format(_T("%Y-%m-%d"));	// 2018-01-31
}

void CMVDateTimeCtrl::SetDateBefore(UINT nBeforeDate /*= 1*/)
{
	CTime curTime;
	if( IsTimeFormat() == FALSE && __super::GetTime(curTime) == 0)
	{
		CTimeSpan tSpan(nBeforeDate, 0, 0, 0);
		curTime -= tSpan;
		__super::SetTime(&curTime);
	}
}

void CMVDateTimeCtrl::SetDateAfter(UINT nAfterDate /*= 1*/)
{
	CTime curTime;
	if( IsTimeFormat() == FALSE && __super::GetTime(curTime) == 0)
	{
		CTimeSpan tSpan(nAfterDate, 0, 0, 0);
		curTime += tSpan;
		__super::SetTime(&curTime);
	}
}

BOOL CMVDateTimeCtrl::IsTimeFormat()
{
	return (CDateTimeCtrl::GetStyle() == DTS_TIMEFORMAT);
}

void CMVDateTimeCtrl::SetFont(const LOGFONT& lf, BOOL bRedraw /*= TRUE*/)
{
	m_font.DeleteObject();
	m_font.CreatePointFontIndirect(&lf);

	CDateTimeCtrl::SetFont(&m_font, bRedraw);
}

CMVDateTimeCtrl& CMVDateTimeCtrl::operator=(const CMVDateTimeCtrl& ctrl)
{
	CTime tm;
	ctrl.GetTime(tm);
	__super::SetTime(&tm);
	return *this;
}

void CMVDateTimeCtrl::PreSubclassWindow()
{
	// get current font
	CFont* pFont = GetFont();
	if (!pFont)
	{
		HFONT hFont = (HFONT)GetStockObject(DEFAULT_GUI_FONT);
		if (hFont == NULL)
			hFont = (HFONT) GetStockObject(ANSI_VAR_FONT);
		if (hFont)
			pFont = CFont::FromHandle(hFont);
	}
	ASSERT(pFont);
	ASSERT(pFont->GetSafeHandle());

	// create the font for this control
	LOGFONT lf;
	pFont->GetLogFont(&lf);
	m_font.CreateFontIndirect(&lf);

//	CDateTimeCtrl::PreSubclassWindow();
}
