#if !defined(DISP_SPACE_DISP_EX_H)
#define DISP_SPACE_DISP_EX_H

#if _MSC_VER > 1000
#pragma once
#endif 

#include "ExtCtrlsDef.h"
#include "StyleProgressEx.h"
#include <list>
using namespace std;
// CDiskSpaceDispEx

class EXT_API CDiskSpaceDispEx : public CStyleProgressEx
{
	DECLARE_DYNAMIC(CDiskSpaceDispEx)

public:
	CDiskSpaceDispEx();
	virtual ~CDiskSpaceDispEx();

	BOOL SetTargetDrive(LPCTSTR szDrive);
	BOOL StartMonitoring(DWORD dwRefreshTime);
	BOOL StopMonitoring();

	void SetFont(CFont* pFont, BOOL bRedraw = TRUE);
	CFont* GetFont();

	void SetWarningStateRatio(double dNormal = 85.0, double dWarnning = 90, double dEmergency = 95);
	void SetTextColor(COLORREF crNoraml, COLORREF crWarnning, COLORREF crEmergency);
	COLORREF GetTextColorNormal();
	COLORREF GetTextColorWarning();
	COLORREF GetTextColorEmergency();

	void SetName(LPCTSTR szName);
	LPCTSTR GetName();

	void EnableDrawName(BOOL bEnable);
	BOOL IsEnabledDrawName();

	void EnableDrawCapacity(BOOL bEnable);
	BOOL IsEnabledDrawCapacity();

protected:
	DECLARE_MESSAGE_MAP()

private:
	CFont m_font;

	double m_dNormalRatio;
	COLORREF m_crTextColor_N;

	double m_dWarnningRatio;
	COLORREF m_crTextColor_W;

	double m_dEmergencyRatio;
	COLORREF m_crTextColor_E;

	bool m_bDrawName;
	CString m_strName;

	bool m_bDrawCapacity;

	CString m_strTargetDrive;
	HANDLE m_hMonitoring;
	BOOL m_bExitThread;
	DWORD m_dwRefreshTime;	

	static UINT __stdcall ThreadMonitoring(void* pParam);
	
public:
	virtual void PreSubclassWindow();
	virtual BOOL Create(DWORD dwStyle, const RECT& rect, CWnd* pParentWnd, UINT nID);
};

#endif