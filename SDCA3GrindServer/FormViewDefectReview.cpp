#include "stdafx.h"
#include "FormViewDefectReview.h"
#include <ctime>
#define random() (rand() % 10)*2 

IMPLEMENT_DYNCREATE(CFormViewDefectReview, CRavidFormViewBase)

CFormViewDefectReview::CFormViewDefectReview()
	: CRavidFormViewBase(IDD_FORM_VIEW_DF_REVIEW)
{
}

CFormViewDefectReview::~CFormViewDefectReview()
{
}

BEGIN_MESSAGE_MAP(CFormViewDefectReview, CRavidFormViewBase)
	ON_WM_SIZE()
	ON_WM_DESTROY()
	ON_NOTIFY(NM_CLICK, TC_DEFECT_TYPE, &CFormViewDefectReview::OnNMClickList)
	ON_NOTIFY(NM_DBLCLK, IDC_SHEET_REVIEW, &CFormViewDefectReview::OnNMDbClickSheet)

END_MESSAGE_MAP()

#ifdef _DEBUG
void CFormViewDefectReview::AssertValid() const
{
	CRavidFormViewBase::AssertValid();
}

#ifndef _WIN32_WCE
void CFormViewDefectReview::Dump(CDumpContext& dc) const
{
	CRavidFormViewBase::Dump(dc);
}
#endif
#endif //_DEBUG

void CFormViewDefectReview::InitSheetTitle(int nMode)
{
	do
	{
		m_nSelSheetNum = nMode;
	} while (false);
}

bool CFormViewDefectReview::InitSheetMode(int nMode)
{
	bool bReturn = false;

	do
	{
		switch (nMode)
		{
		case EDefectReview:
		{
			bReturn = InitDefectReviewSheet();
			break;
		}
		}
	} while (false);

	return bReturn;
}

bool CFormViewDefectReview::InitDefectReviewSheet()
{
	bool bReturn = false;
	int	nRowCnt = 0;
	int nRowHeight = 0;
	const int nColsStatistics = ETop_ReviewCollum_MAX;

	do
	{
		InitResultSheet(m_sheetReview, nColsStatistics, 20.);

		for (int i = 0; i < nColsStatistics; i++)
		{
			m_sheetReview.SetColumnWidth(i, dblDefectReviewColSize[i]);
			m_sheetReview.SetItemText(nRowCnt, (int)i, strDefectReviewHeader[i]);
		}
		bReturn = true;
	} while (false);

	return bReturn;
}

void CFormViewDefectReview::OnNMDbClickSheet(NMHDR* pNMHDR, LRESULT* pResult)
{
	Ravid::Framework::NM_GRIDVIEW* item = (Ravid::Framework::NM_GRIDVIEW*)pNMHDR;
	int			nRow = 0;

	do
	{
		nRow = item->iRow;
		//Select Row Cell Line
		m_sheetReview.SetSelectedRange(nRow, EDF_ReviewCollum_No, nRow, EDF_ReviewCollum_G_Distance, true);
		//Select Defect Info Display
		SelectRowDefectInfo(m_sheetReview, nRow, m_mapDefectReview);
	} while (false);
}

void CFormViewDefectReview::ClearThumbnailView()
{
	CRavidThumbnailView * pThum = nullptr;

	do
	{
		pThum = DYNAMICCAST_FINDVIEW(CRavidThumbnailView, EViewType_FormView_DefectThumbnail);

		if (pThum != nullptr)
		{
			if (pThum->GetImageCount() > 0)
				pThum->ClearImage();
		}
	} while (false);
}

bool CFormViewDefectReview::SelectRowDefectInfo(IN CRavidSheet& sheetParam, IN const int& nRow, IN const map<CString, stUnitReport>& mapData)
{
	bool	bRet = false;
	CString		stDate = _T(""), stTime = _T(""), stDateTime = _T(""), stPart = _T("");
	CString		stGlsID = _T(""), stLotID = _T("");
	CString stClient = _T("");
	int		nClientID = 0;
	bool bIsGlsA = false;
	
	do
	{
		stDate = sheetParam.GetItemText(nRow, EDF_ReviewCollum_Date);
		stTime = sheetParam.GetItemText(nRow, EDF_ReviewCollum_Time);
		stPart = sheetParam.GetItemText(nRow, EDF_ReviewCollum_Type);

		stGlsID = sheetParam.GetItemText(nRow, EDF_ReviewCollum_GlsID);
		stLotID = sheetParam.GetItemText(nRow, EDF_ReviewCollum_LotID);
		stDateTime.Format(_T("%s_%s"), stDate, stTime);

		auto itr = mapData.find(stDateTime);
		if ((itr == mapData.end()))
		{
			DBGPRINT(_T("map Data Find 실패 (Date_Time : %s, Part Name : %s)\r\n"), stDateTime, stPart);
			break;
		}
		else
		{
			DBGPRINT(_T("map Data Select Info (Date : %s, Time : %06d, Part Name : %s, GlsID : %s, LotID : %s)\r\n"), 
				from_str_to_CString((*itr).second.strDate), 
				from_str_to_long((*itr).second.strTime),
				from_str_to_CString((*itr).second.strClientType),
				from_str_to_CString((*itr).second.strGlsID),
				from_str_to_CString((*itr).second.strLotID));

			stClient = from_str_to_CString((*itr).second.strClientType);
			nClientID = ((strType[EChannel_SOCKET::EChannel_Short].Compare(stClient) == 0) ? EChannel_SOCKET::EChannel_Short : EChannel_SOCKET::EChannel_Long);

			stGlsID = from_str_to_CString((*itr).second.strGlsID);
			bIsGlsA = IsGlassA(stGlsID);

			ClearThumbnailView();
			UpdateDefectInfo((*itr).second, nClientID, m_bSelDefectType, bIsGlsA);

			if (EChannel_SOCKET::EChannel_Long)
			{
				UpdateCcutInfo((*itr).second, nClientID, m_bSelDefectType, bIsGlsA);
				UpdateGrindDistInfo((*itr).second, nClientID, m_bSelDefectType, bIsGlsA);
			}
		}

		bRet = true;
	} while (false);

	return bRet;
}

void CFormViewDefectReview::OnNMClickList(NMHDR* pNMHDR, LRESULT* pResult)
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CString stItemName = _T("");
	DWORD cur_pos = ::GetMessagePos();
	CPoint point(LOWORD(cur_pos), HIWORD(cur_pos));
	UINT	nFlag = 0;
	HTREEITEM	current_item;
	HTREEITEM	hNode;
	bool bCheck = false;


	m_tcList.ScreenToClient(&point);
	current_item = m_tcList.HitTest(point, &nFlag);

	if (current_item != NULL && (nFlag & TVHT_ONITEMSTATEICON) != 0)
	{
		//서브 아이템
		if (m_tcList.ItemHasChildren(current_item) == FALSE)
		{
			m_tcList.Select(current_item, TVGN_CARET);

			hNode = m_tcList.GetNextItem(NULL, TVGN_CARET);
			stItemName = m_tcList.GetItemText(hNode);

			UpdateData(FALSE);

			bCheck = m_tcList.GetCheck(current_item);

			for (int i = 0; i < EDefectType_MAX; i++)
			{
				if (stItemName.Compare(strDefectName[i]) == 0)
				{
					m_bSelDefectType[i] = !bCheck;
					break;
				}
			}


			//스트링 비교 해서 체크 확인
			//
		}
		else if(current_item == m_tcList.GetRootItem())
		{
			UpdateData(TRUE);

			bCheck = m_tcList.GetCheck(current_item);

			if (bCheck == true)
			{
				CheckChildItems(false, &m_tcList, current_item);

			}
			else
			{
				CheckChildItems(true, &m_tcList, current_item);

			}
		}
		else
		{
			CLogManager::Write(0, _T("Error"));
		}
	}
	*pResult = 0;
}
	
void CFormViewDefectReview::CheckChildItems(bool bCheck, CTreeCtrl* pTcList, HTREEITEM hItem)
{
	HTREEITEM hChildItem = pTcList->GetChildItem(hItem);
	CString stItemName = _T("");

	while (hChildItem != NULL)
	{
		pTcList->SetCheck(hChildItem, bCheck);
		stItemName = m_tcList.GetItemText(hChildItem);
		for (int i = 0; i < EDefectType_MAX; i++)
		{
			if (stItemName.Compare(strDefectName[i]) == 0)
			{
				m_bSelDefectType[i] = bCheck;
				break;
			}
		}

		if (pTcList->ItemHasChildren(hChildItem) == false)
		{
			CheckChildItems(bCheck, pTcList, hChildItem);
		}


		hChildItem = pTcList->GetNextItem(hChildItem, TVGN_NEXT);
	}
}

bool CFormViewDefectReview::RunSearchDefectReview()
{
	bool bReturn = false;
	int nSize = 0;
	CString	stStartDate = _T("");
	CString	stStartTime = _T("");
	CString	stEndDate = _T("");
	CString	stEndTime = _T("");
	CString stGlsID = _T("");
	CString stLotID = _T("");

	int	nSearchMode = 0;

	do
	{
		//Get GlassID String
		m_edtGlsID.GetWindowText(stGlsID);
		//Get LotID String
		m_edtLotID.GetWindowText(stLotID);

		//검색 기간 설정
		m_dtStartDate.GetWindowText(stStartDate);
		m_dtStartTime.GetWindowText(stStartTime);
		m_dtEndDate.GetWindowText(stEndDate);
		m_dtEndTime.GetWindowText(stEndTime);

		CMVTime StartDateTime(stStartDate, stStartTime);
		CMVTime EndDateTime(stEndDate, stEndTime);

#if 1
		CString	stMsg = _T("");
		stMsg.Format(_T("%04d.%02d.%02d %02d:%02d:%02d"),
			StartDateTime.GetYear(), StartDateTime.GetMonth(), StartDateTime.GetDay(), StartDateTime.GetHour(), StartDateTime.GetMinute(), StartDateTime.GetSecond());
		stMsg.Format(_T("%04d.%02d.%02d %02d:%02d:%02d"),
			EndDateTime.GetYear(), EndDateTime.GetMonth(), EndDateTime.GetDay(), EndDateTime.GetHour(), EndDateTime.GetMinute(), EndDateTime.GetSecond());
#endif // 1

		nSearchMode = m_cmbJudgeType.GetCurSel();

		m_mapDefectReview.clear();
		LoadMap_ReportString(m_mapDefectReview, DF_PATH_REPORT_DB, StartDateTime, EndDateTime, nSearchMode, m_bSelDefectType, stGlsID, stLotID);
		FillSheetDefectReviewData(m_sheetReview, m_mapDefectReview);

		bReturn = true;
	} while (false);

	return bReturn;
}

bool CFormViewDefectReview::FillSheetDefectReviewData(OUT CRavidSheet & sheetParam, IN const map<CString, stUnitReport>& mapDefectReview)
{
	bool	bRet = false;
	int		nSize = 0;
	//int		nIndex = 0;
	int		nCount = 0;
	int		nRowCnt = 0;
	CString	stTmp = _T("");

	do
	{
		//if (sheetParam.GetRowCount() > 0)
		//	sheetParam.DeleteAllItems();

		nSize = (int)mapDefectReview.size();
		if (nSize == 0)
			break;

		for (auto it = mapDefectReview.begin(); it != mapDefectReview.end(); it++)
		{
			//sheetParam.SetRowCount(nIndex);
			nRowCnt = sheetParam.GetRowCount();
			sheetParam.SetRowCount(nRowCnt + 1);
			for (int nCol = 0; nCol < ETop_ReviewCollum_MAX; nCol++)
			{
				switch (nCol)
				{
				case EDF_ReviewCollum_No:
				{
					stTmp.Format(_T("%d"), nRowCnt);
					break;
				}
				case EDF_ReviewCollum_Date:
				{
					stTmp.Format(_T("%s"), from_str_to_CString((*it).second.strDate));
					break;
				}
				case EDF_ReviewCollum_Time:
				{
					stTmp.Format(_T("%s"), from_str_to_CString((*it).second.strTime));
					break;
				}
				case EDF_ReviewCollum_GlsID:
				{
					stTmp.Format(_T("%s"), from_str_to_CString((*it).second.strGlsID));
					break;
				}
				case EDF_ReviewCollum_LotID:
				{
					stTmp.Format(_T("%s"), from_str_to_CString((*it).second.strLotID));
					break;
				}
				case EDF_ReviewCollum_Type:		//장변 불량인지, 단변 불량인지 정의
				{
					stTmp.Format(_T("%s"), from_str_to_CString((*it).second.strClientType));
					break;
				}
				case EDF_ReviewCollum_Comment:
				{
					stTmp.Format(_T("%s"), from_str_to_CString((*it).second.strComment));
					break;
				}
				case EDF_ReviewCollum_Crack:		//크랙
				{
					nCount = (*it).second.stCrack[CRACK_LEFT].lCrackCnt + (*it).second.stCrack[CRACK_RIGHT].lCrackCnt;
					stTmp.Format(_T("%d"), nCount);
					break;
				}
				case EDF_ReviewCollum_Chipping:	//칩핑
				{
					nCount = (*it).second.stCrack[CRACK_LEFT].lChippingCnt + (*it).second.stCrack[CRACK_RIGHT].lChippingCnt;
					stTmp.Format(_T("%d"), nCount);
					break;
				}
				case EDF_ReviewCollum_Screach:	//스크래치
				{
					nCount = (*it).second.stCrack[CRACK_LEFT].lScreachCnt + (*it).second.stCrack[CRACK_RIGHT].lScreachCnt;
					stTmp.Format(_T("%d"), nCount);
					break;
				}
				case EDF_ReviewCollum_Particle:	//이물
				{
					nCount = (*it).second.stCrack[CRACK_LEFT].lParticleCnt + (*it).second.stCrack[CRACK_RIGHT].lParticleCnt;
					stTmp.Format(_T("%d"), nCount);
					break;
				}
				case EDF_ReviewCollum_Ccut:		//Ccut
				{
					nCount = (*it).second.stGrind[eTop].lCcutTopNgCnt + (*it).second.stGrind[eTop].lCcutBtmNgCnt +
						(*it).second.stGrind[eBtm].lCcutTopNgCnt + (*it).second.stGrind[eBtm].lCcutBtmNgCnt;
					stTmp.Format(_T("%d"), nCount);
					break;
				}
				case EDF_ReviewCollum_G_Distance:	//면취량
				{
					nCount = (*it).second.stGrind[eTop].lGrindNgCnt + (*it).second.stGrind[eBtm].lGrindNgCnt;
					stTmp.Format(_T("%d"), nCount);
					break;
				}

				default:
					break;
				}
				sheetParam.SetItemText(nRowCnt, (int)nCol, stTmp);
			}
			//nIndex++;
		}
		bRet = true;
	} while (false);

	return bRet;
}

void CFormViewDefectReview::InitResultSheet(CRavidSheet & sheetParam, int nColCount, double dblFontSize)
{
	if (sheetParam.GetRowCount() > 0)
		sheetParam.DeleteAllItems();

	sheetParam.SetRowResize(FALSE);
	sheetParam.SetColumnResize(TRUE);
	sheetParam.SetFixedColumnSelection(FALSE);
	sheetParam.SetColumnCount(nColCount);
	sheetParam.SetDefCellHeight(35);
	sheetParam.SetFixedRowCount(1);
	sheetParam.UsingScrollBars(GVL_BOTH, true);
	sheetParam.EnableSelection(true);
	sheetParam.SetEditable(false);
	//sheetParam.SetFixedRowSelection(true);
	//sheetParam.EnableMultiSelectionCell(false);


	SetSheetFontSize(sheetParam, dblFontSize/*15.*/);
}

void CFormViewDefectReview::SetSheetFontSize(CRavidSheet & sheet, double dSize)
{
	CFont	newFont;
	CFont	*font = nullptr;
	LOGFONT	lf;

	memset(&lf, 0, sizeof(LOGFONT));
	font = sheet.GetFont();
	font->GetLogFont(&lf);
	lf.lfHeight = dSize;// 20;
	newFont.CreateFontIndirect(&lf);
	sheet.SetFont(&newFont);
	newFont.Detach();
}

void CFormViewDefectReview::InitDateTimeCtrl(LOGFONT & lf)
{
	do
	{
		m_dtStartDate.InitInstance(FALSE);
		m_dtEndDate.InitInstance(FALSE);
		m_dtStartTime.InitInstance(TRUE, MV_ALLTIME_START);
		m_dtEndTime.InitInstance(TRUE, MV_ALLTIME_END);

		m_dtStartDate.SetFont(lf);
		m_dtEndDate.SetFont(lf);
		m_dtStartTime.SetFont(lf);
		m_dtEndTime.SetFont(lf);

	} while (false);
}

void CFormViewDefectReview::InitEditCtrl()
{
	LOGFONT	lf;
	ZeroMemory(&lf, sizeof(LOGFONT));
	lf.lfWeight = FW_BOLD;
	wsprintf(lf.lfFaceName, _T("Arial"));
	lf.lfHeight = 140;

	m_edtGlsID.SetFont(lf);
	m_edtGlsID.SetBackColor(WHITE);
	m_edtLotID.SetFont(lf);
	m_edtLotID.SetBackColor(WHITE);
}

void CFormViewDefectReview::InitTitle()
{
	for (int i = 0; i < ETitle_Max_Count; i++)
	{
		m_lbTitle[i].SetFontSize(20);

		m_lbTitle[i].SetFontBold(true);
		m_lbTitle[i].SetTextColor(WHITE);
		m_lbTitle[i].SetBkColor(DEEPDARKGRAY);
		m_lbTitle[i].Invalidate();
	}
}

void CFormViewDefectReview::InitComboBoxCtrl()
{
	CFont	font;
	font.CreatePointFont(160, _T("Arial"));
	m_cmbJudgeType.SetFont(&font);
	m_cmbJudgeType.SetCurSel(0);
}

void CFormViewDefectReview::InitButtonCtrl()
{
	for (int i = 0; i < EBtn_Count; ++i)
	{
		m_btn[i].SetNormalGradient(GRAY);
	}
}

void CFormViewDefectReview::DoDataExchange(CDataExchange * pDX)
{
	CRavidFormViewBase::DoDataExchange(pDX);

	DDX_Control(pDX, TXT_DATETIME, m_lbTitle[ETitle_DateTime]);
	DDX_Control(pDX, TXT_TILDE1, m_lbTitle[ETitle_Tilde]);
	DDX_Control(pDX, TXT_GLS_ID, m_lbTitle[ETitle_GLS_ID]);
	DDX_Control(pDX, TXT_LOT_ID, m_lbTitle[ETitle_LOT_ID]);
	DDX_Control(pDX, TXT_JUDGE_TYPE, m_lbTitle[ETitle_JUDGE_TYPE]);

	DDX_Control(pDX, IDC_DATETIMEPICKER_DATE_START, m_dtStartDate);
	DDX_Control(pDX, IDC_DATETIMEPICKER_DATE_END, m_dtEndDate);
	DDX_Control(pDX, IDC_DATETIMEPICKER_TIME_START, m_dtStartTime);
	DDX_Control(pDX, IDC_DATETIMEPICKER_TIME_END, m_dtEndTime);

	DDX_Control(pDX, EDT_GLS_ID, m_edtGlsID);
	DDX_Control(pDX, EDT_LOT_ID, m_edtLotID);

	DDX_Control(pDX, IDC_SHEET_REVIEW, m_sheetReview);

	DDX_Control(pDX, CMB_JUDGE_TYPE, m_cmbJudgeType);

	DDX_Control(pDX, TC_DEFECT_TYPE, m_tcList);

	DDX_Control(pDX, BTN_SEARCH_RESULT, m_btn[EBtnSearch]);
}

void CFormViewDefectReview::OnSize(UINT nType, int cx, int cy)
{
	CFormView::OnSize(nType, cx, cy);

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
}

void CFormViewDefectReview::OnInitialUpdate()
{

	CRavidFormViewBase::OnInitialUpdate();

	LOGFONT 		lf;

	ZeroMemory(&lf, sizeof(lf));
	lf.lfHeight = 150;
	lf.lfWeight = FW_BOLD;
	wsprintf(lf.lfFaceName, _T("Arial"));

	m_fontLabel2.CreateFont(
		15,						// 글자높이
		6,						// 글자너비
		0,						// 출력각도
		0,						// 기준 선에서의각도
		FW_NORMAL,				// 글자굵기
		FALSE,					// Italic 적용여부
		FALSE,                  // 밑줄적용여부
		FALSE,					// 취소선적용여부
		DEFAULT_CHARSET,		// 문자셋종류
		OUT_DEFAULT_PRECIS,		// 출력정밀도
		CLIP_DEFAULT_PRECIS,	// 클리핑정밀도
		DEFAULT_QUALITY,		// 출력문자품질
		DEFAULT_PITCH,			// 글꼴Pitch
		_T("Century Gothic")		// 글꼴
	);

	InitTitle();

	InitEditCtrl();

	//Button
	InitButtonCtrl();

	InitDateTimeCtrl(lf);

	InitComboBoxCtrl();

	InitTreeCtrl(&m_tcList);
	FillMapPathTree(&m_tcList);


	InitSheetTitle(EDefectReview);
	InitSheetMode(EDefectReview);

	for (int i = 0; i < EDefectType_MAX; i++)
	{
		m_bSelDefectType[i] = false;
	}
	
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
}

void CFormViewDefectReview::OnDestroy()
{
	CRavidFormViewBase::OnDestroy();
}

void CFormViewDefectReview::InitTreeCtrl(CTreeCtrl* pTcList)
{
	if (pTcList->GetCount() > 0)
		pTcList->DeleteAllItems();

	long style = ::GetWindowLong(pTcList->GetSafeHwnd(), GWL_STYLE) | TVS_CHECKBOXES | TVS_HASBUTTONS | TVS_HASLINES | TVS_SHOWSELALWAYS | TVS_LINESATROOT;
	::SetWindowLong(pTcList->GetSafeHwnd(), GWL_STYLE, style);

	pTcList->SetFont(&m_fontLabel2);
}

void CFormViewDefectReview::FillMapPathTree(CTreeCtrl* pTcList)
{
	CString cst_LevelID;
	CString	stDate, stTimeGlsID;

	HTREEITEM	h_root;
	HTREEITEM	h_Entry1;

	if (pTcList->GetCount() > 0)
	{
		pTcList->DeleteAllItems();
	}

	if (pTcList->GetCount() == 0)
	{
		cst_LevelID.Format(_T("ALL"), 1);
		h_root = pTcList->InsertItem(cst_LevelID, NULL, NULL);
	}

	for (int i = ETreeCrl_Item_Crack; i < ETreeCrl_Item_MAX; i++)
	{
		stDate.Format(_T("%s"), strDefectName[i]);
		h_Entry1 = pTcList->InsertItem(stDate, h_root, NULL);
	}

	ExpandTreeCtrl(pTcList);
}

void CFormViewDefectReview::ExpandTreeCtrl(CTreeCtrl* pTcList)
{
	HTREEITEM hNode;

	hNode = pTcList->GetFirstVisibleItem();

	while (hNode != NULL) {
		pTcList->Expand(hNode, TVE_EXPAND);
		hNode = pTcList->GetNextItem(hNode, TVGN_NEXTVISIBLE);
	}
}

BOOL CFormViewDefectReview::OnCommand(WPARAM wParam, LPARAM lParam)
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
	DWORD		cmdID, notiMsg;

	cmdID = LOWORD(wParam);
	notiMsg = HIWORD(wParam);

	if (notiMsg == BN_CLICKED)
	{
		switch (cmdID)
		{
		case BTN_SEARCH_RESULT:
		{
			InitSheetMode(EDefectReview);
			RunSearchDefectReview();
			/*CRavidThumbnailView * pThum = DYNAMICCAST_FINDVIEW(CRavidThumbnailView, EViewType_FormView_DefectThumbnail);
			CRavidThumbnailViewLayer* pIdxLayer = nullptr;

			if (pThum != nullptr)
			{
				CRavidImage*	pImg[8];
				CString			stFileName = _T("");
				CString strMsg = _T("Test");

				if (pThum->GetImageCount() > 0)
					pThum->ClearImage();

				for (int i = 0; i < 8; i++)
				{
					pImg[i] = new CRavidImage;
					stFileName.Format(_T("D:\\Image\\2024-01-14\\11\\Align\\E2EX2D39033M9\\OK\\Mark_%d.jpg"), i);

					pImg[i]->Load(stFileName);

					pThum->AddImage(pImg[i]);
					delete pImg[i];
					pImg[i] = nullptr;
				}

				CRavidImage	*pImgObj = pThum->GetImageInfo(0);

				pIdxLayer = pThum->GetLayer(0);
				pIdxLayer->DrawText(0, CRavidPoint<double>(100, 100), strMsg, VIOLET, BLACK, 18);

				pIdxLayer->DrawShape(1,
					CRavidRect<double>((pImgObj->GetSizeX() / 2) - 200., (pImgObj->GetSizeY() / 2) - 200., (pImgObj->GetSizeX() / 2) + 200., (pImgObj->GetSizeY() / 2) + 200.),
					RED, 4);

				pThum->Invalidate();
			}*/
			break;
		}
		}
	}

	return CRavidFormViewBase::OnCommand(wParam, lParam);
}
