#pragma once
#include "stdafx.h"
#include "resource.h"
#include "Util/MVDateTimeCtrl.h"
#include "Util/MVEdit.h"

using namespace Ravid::Framework;




typedef enum tagEDefectReviewCollum_Index
{
	EDF_ReviewCollum_No = 0,

	EDF_ReviewCollum_Date,
	EDF_ReviewCollum_Time,

	EDF_ReviewCollum_GlsID,
	EDF_ReviewCollum_LotID,
	EDF_ReviewCollum_Type,		//장변 불량인지, 단변 불량인지 정의
	EDF_ReviewCollum_Comment,	//Comment

	EDF_ReviewCollum_Crack,		//크랙
	EDF_ReviewCollum_Chipping,	//칩핑
	EDF_ReviewCollum_Screach,	//스크래치
	EDF_ReviewCollum_Particle,	//이물
	EDF_ReviewCollum_Ccut,		//Ccut
	EDF_ReviewCollum_G_Distance,	//면취량

	ETop_ReviewCollum_MAX,
}ETopResultCollum_Index;

static const CString strDefectReviewHeader[ETop_ReviewCollum_MAX] = {
	_T("No"),
	_T("날짜"), _T("시간"),
	_T("Glass_ID"), _T("Lot_ID"), _T("장/단"), _T("Comment"),
	_T("크랙 불량"),_T("칩핑 불량"),  _T("S/C 불량"), _T("이물 불량"), _T("C-컷 불량"), _T("면취량 불량"),
};

static const double dblDefectReviewColSize[ETop_ReviewCollum_MAX] = {
	55.0,
	100.0, 90.0,
	155.0, 145.0, 90, 145.0,
	95.0, 95.0, 95.0, 95.0, 95.0, 95.0
};

typedef enum tagTreeCrl_Item
{
	ETreeCrl_Item_Crack = EDefectType_Crack,
	ETreeCrl_Item_Chipping = EDefectType_Chipping,
	ETreeCrl_Item_Screach = EDefectType_Screach,
	ETreeCrl_Item_Particle = EDefectType_Particle,
	ETreeCrl_Item_Ccut = EDefectType_Ccut,
	ETreeCrl_Item_G_Distance = EDefectType_G_Distance,

	ETreeCrl_Item_MAX,
}ETreeCrl_Item;

static const CString strDefectName[ETreeCrl_Item_MAX] = {
	_T("크랙"), _T("칩핑"), _T("S/C"), _T("이물"), _T("C-컷"), _T("면취량"),
};

class CFormViewDefectReview :
	public CRavidFormViewBase
{

	typedef enum tagESheetMode
	{
		EDefectReview = 0,

		EMode_Max_Count,
	}ESheetMode;

	typedef enum tagETitle
	{
		ETitle_DateTime = 0,
		ETitle_Tilde,
		ETitle_GLS_ID,
		ETitle_LOT_ID,
		ETitle_JUDGE_TYPE,

		ETitle_Max_Count,
	}ETitle;
	
	typedef enum tagEBtn
	{
		EBtnSearch = 0,

		EBtn_Count,
	}EBtnHistory;



	DECLARE_DYNCREATE(CFormViewDefectReview)

public:
	CFormViewDefectReview();
	virtual ~CFormViewDefectReview();

#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_FORM_VIEW_DF_REVIEW};
#endif
#ifdef _DEBUG
	virtual void AssertValid() const;
#ifndef _WIN32_WCE
	virtual void Dump(CDumpContext& dc) const;
#endif
#endif

private:
	CRavidSheet m_sheetReview;
	int			m_nSelSheetNum;

public:

	void InitSheetTitle(int nMode);
	bool InitSheetMode(int nMode);
	bool InitDefectReviewSheet();

	bool RunSearchDefectReview();
	bool FillSheetDefectReviewData(OUT CRavidSheet & sheetParam, IN const map<CString, stUnitReport>&	mapDefectReview);
	afx_msg void OnNMDbClickSheet(NMHDR* pNMHDR, LRESULT* pResult);


private:
	void InitResultSheet(CRavidSheet& sheetParam, int nColCount, double dblFontSize);
	void SetSheetFontSize(CRavidSheet& sheet, double dSize);




#pragma region DateTime 관리
private:
	CMVDateTimeCtrl m_dtStartDate;
	CMVDateTimeCtrl m_dtEndDate;
	CMVDateTimeCtrl m_dtStartTime;
	CMVDateTimeCtrl m_dtEndTime;

private:
	void InitDateTimeCtrl(LOGFONT& lf);
#pragma endregion

#pragma region Edit Control 관리
private:
	CMVEdit m_edtGlsID;
	CMVEdit m_edtLotID;

private:
	void InitEditCtrl();

#pragma endregion

#pragma region Title Label 관리
private:
	CCtrlLabel	m_lbTitle[ETitle_Max_Count];

	void InitTitle();


#pragma endregion

#pragma region Combobox 관리
private:
	CComboBox	m_cmbJudgeType;

public:
	void InitComboBoxCtrl();

#pragma endregion


#pragma region Button Control 관리
private:
	CCtrlGradientButton	m_btn[EBtn_Count];

private:
	void InitButtonCtrl();

#pragma endregion

#pragma region Defect Type Tree Control
private:
	CTreeCtrl		m_tcList;
	CFont      m_fontLabel2;
	bool		m_bSelDefectType[EDefectType_MAX];

private:
	void InitTreeCtrl(CTreeCtrl* pTcList);
	void FillMapPathTree(CTreeCtrl* pTcList);
	void ExpandTreeCtrl(CTreeCtrl* pTcList);
	void CheckChildItems(bool bCheck, CTreeCtrl* pTcList, HTREEITEM hItem);

public:
	afx_msg void OnNMClickList(NMHDR* pNMHDR, LRESULT* pResult);
#pragma endregion

#pragma region Defect Type Tree Control
private:
	map<CString, stUnitReport>		m_mapDefectReview;

#pragma endregion

protected:
	virtual void DoDataExchange(CDataExchange* pDX);

	DECLARE_MESSAGE_MAP()

	//Msg
public:
	afx_msg void OnSize(UINT nType, int cx, int cy);
	virtual void OnInitialUpdate();
	afx_msg void OnDestroy();

	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);

	bool SelectRowDefectInfo(IN CRavidSheet& sheetParam, IN const int& nRow, IN const map<CString, stUnitReport>& mapData);

	void ClearThumbnailView();
	//sub Defect Info function
	bool UpdateDefectInfo(IN const stUnitReport& stReport, IN const int& nClientID, IN const bool* bSelDefectType, IN const bool& bIsGlsA);
	bool LoadDefectInfo(OUT vector<sDefectInfo_s>& vecDefect, OUT vector<CRavidImage*>& vecImg, IN const int& nClientID, IN const Crack_Cam& eCam, IN const bool* bSelDefectType, IN const stUnitReport& stReport);
	bool ComputeDefectPostion(OUT CRavidPoint<double>& dblPt, IN const int& nClientID, IN const Crack_Cam& eType, IN const bool& bIsGlsA,IN const stCrackReport& stData, IN sDefectInfo_s stDefect);
	bool DisplayDefectInfo(IN const int& nClientID, IN const Crack_Cam& eType, IN const stUnitReport& stReport, IN const bool& bIsGlsA, IN vector<sDefectInfo_s>& vecDefect, IN const vector<CRavidImage*>& vecImg);

	//sub CCut Info function
	bool UpdateCcutInfo(IN const stUnitReport& stReport, IN const int& nClientID, IN const bool* bSelDefectType, IN const bool& bIsGlsA);
	bool LoadCcutInfo(OUT map<int, CcutPairPtInfo>& mapCcutInfo, OUT map<int, CRavidImage*>& mapImg, IN const int& nClientID, IN const bool* bSelDefectType, IN const stUnitReport& stReport);
	bool ComputeCcutPosition(OUT CRavidPoint<double>& dblPt, IN const int& nClientID, IN const int& nID, IN const bool& bIsGlsA, IN const stGrindReport& stData);
	bool DisplayCcutInfo(IN const int& nClientID, IN const stUnitReport& stReport, IN const bool& bIsGlsA, IN const map<int, CcutPairPtInfo>& mapCcutInfo, IN const map<int, CRavidImage*>& vecImg);

	//sub GreindDist Info function
	bool UpdateGrindDistInfo(IN const stUnitReport& stReport, IN const int& nClientID, IN const bool* bSelDefectType, IN const bool& bIsGlsA);
	bool LoadGrindDistInfo(OUT map<double, FindPairPoint>& mapGrindDist, OUT map<int, CRavidImage*>& mapImg, IN const int& nClientID, IN const eChamferType& eType, IN const bool* bSelDefectType,  IN const stUnitReport& stReport);
	bool ComputeGrinderPosition(OUT CRavidPoint<double>& dblPt, IN const int& nClientID, IN const eChamferType& eType, IN const int& nID, IN const bool& bIsGlsA, IN const stGrindReport& stData);
	bool DisplayGrindDistInfo(IN const int& nClientID, IN const eChamferType& eType, IN const stUnitReport& stReport, IN const bool& bIsGlsA, IN map<double, FindPairPoint>& mapGrindDist, IN map<int, CRavidImage*>& vecImg);
private:
	vector<sDefectInfo_s>	m_vecDefectInfo[Crack_Cam::CRACK_MAX];
	vector<CRavidImage*>	m_vecDefectImg[Crack_Cam::CRACK_MAX];

	map<int, CcutPairPtInfo>	m_mapCcutInfo;
	map<int, CRavidImage*>		m_mapCcutImg;

	map<double, FindPairPoint>	m_mapGrindDistInfo[(int)eChamferType::COUNT];
	map<int, CRavidImage*>		m_mapGrindDistImg[(int)eChamferType::COUNT];


};

