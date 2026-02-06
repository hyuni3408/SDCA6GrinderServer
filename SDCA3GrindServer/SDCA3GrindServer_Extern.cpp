#include "stdafx.h"
#include "SDCA3GrindServer_Extern.h"

void GetFilePath_ServerReport(OUT CString& stFilePath, OUT CString& stDate, OUT CString& stTime, IN const int& nType)
{
	CUtilCommFuncFile commfile;
	CString strFile = _T("");
	CString strPath1 = _T(""), strPath2 = _T("");
	CString stYearMonth = _T("");
	//CTime tm = CTime::GetCurrentTime();

	do
	{
		strPath1.Format(DF_PATH_REPORT_DB);
		if (!commfile.IsFolderExist(strPath1))
			commfile.MakeFolder(strPath1);

		stDate = theApp.GetEvtMain()->GetLogDate(nType);
		stTime = theApp.GetEvtMain()->GetLogTime(nType);
		stYearMonth = theApp.GetEvtMain()->GetLogYearMonth(nType);

		strPath2 = strPath1 + _T("\\") + stYearMonth;
		if (!commfile.IsFolderExist(strPath2))
			commfile.MakeDirectoryFullPath(strPath2);

		stFilePath = strPath2;

	} while (false);

}

bool SaveReport(IN const EChannel_SOCKET& eType, IN const CString& strGlass, IN const CString& strLot, IN const CString& strComment, IN GLASS_DATA& nData)
{
	bool bRet = false;
	CString		strClientType = _T("");
	CString		strPath = _T(""), strDate = _T(""), strTime = _T("");
	CString		strPathName = _T("");
	std::string filename;
	CString	strLine = _T("");
	CString	strTmp = _T("");

	do
	{
		GetFilePath_ServerReport(strPath, strDate, strTime, eType);

		strPathName.Format(_T("%s\\%s_Report.csv"), strPath, strDate);

		switch (eType)
		{
		case EChannel_SOCKET::EChannel_Short:
		case EChannel_SOCKET::EChannel_Long:
		{
			strClientType = strType[eType];
			break;
		}
		default:
			strClientType = _T("None");
			break;
		}

		filename = CT2A(strPathName);
		CMVCsvWrite	csvWrite(filename);

		//Date, Time, GlassID, LotID, 장.단변, 크랙캠 시작 종료 좌표[0, 1] 크랙 수량[0, 1], 칩핑 수량[0, 1], SC 수량[0, 1], 이물 수량[0, 1], Ccut 수량, 면취 수량
		SaveLine_ReportString(strLine, strDate, strTime, strClientType, strGlass, strLot, nData);

		// 황준하 프로 Comment 추가 요청 Add. 25.02.14
		if (strComment.Compare(_T("")) != 0)
		{
			strLine.Append(strComment);
			strLine.Append(_T(", "));
		}

		csvWrite.SetLine(strLine);

	} while (false);

	return bRet;
}

bool SaveLine_ReportString(OUT CString& strLine, IN const CString& strDate, IN const CString& strTime, IN const CString& strClientType, IN const CString& strGlass, IN const CString& strLot, IN GLASS_DATA& nData)
{
	bool bRet = false;
	CString strTmp = _T("");

	do
	{
		strLine = _T("");
		for (int i = 0; i <= eReportCol_Btm_Cnt_Grind ; i++)
		{
			switch (i)
			{
			case eReportCol_Date:
			{	strTmp.Format(_T("%s, "), strDate);	break;	}
			case eReportCol_Time:
			{	strTmp.Format(_T("%s, "), strTime);	break;	}
			case eReportCol_GlassID:
			{	strTmp.Format(_T("%s, "), strGlass);	break;	}
			case eReportCol_LotID:
			{	strTmp.Format(_T("%s, "), strLot);	break;	}
			case eReportCol_ClientType:
			{	strTmp.Format(_T("%s, "), strClientType);	break;	}
			case eReportCol_Left_Start:
			{	strTmp.Format(_T("%.03f, "), nData.sCrack_Data[CRACK_LEFT].dblStartPos);	break;	}
			case eReportCol_Left_End:
			{	strTmp.Format(_T("%.03f, "), nData.sCrack_Data[CRACK_LEFT].dblEndtPos);		break;	}
			case eReportCol_Right_Start:
			{	strTmp.Format(_T("%.03f, "), nData.sCrack_Data[CRACK_RIGHT].dblStartPos);	break;	}
			case eReportCol_Right_End:
			{	strTmp.Format(_T("%.03f, "), nData.sCrack_Data[CRACK_RIGHT].dblEndtPos);	break;	}
			case eReportCol_Left_Cnt_Crack:
			{	strTmp.Format(_T("%d, "), nData.sCrack_Data[CRACK_LEFT].lCrackCnt);	break;	}
			case eReportCol_Left_Cnt_Chipping:
			{	strTmp.Format(_T("%d, "), nData.sCrack_Data[CRACK_LEFT].lChippingCnt);	break;	}
			case eReportCol_Left_Cnt_Screach:
			{	strTmp.Format(_T("%d, "), nData.sCrack_Data[CRACK_LEFT].lScreachCnt);	break;	}
			case eReportCol_Left_Cnt_Particle:
			{	strTmp.Format(_T("%d, "), nData.sCrack_Data[CRACK_LEFT].lParticleCnt);	break;	}
			case eReportCol_Right_Cnt_Crack:
			{	strTmp.Format(_T("%d, "), nData.sCrack_Data[CRACK_RIGHT].lCrackCnt);	break;	}
			case eReportCol_Right_Cnt_Chipping:
			{	strTmp.Format(_T("%d, "), nData.sCrack_Data[CRACK_RIGHT].lChippingCnt);	break;	}
			case eReportCol_Right_Cnt_Screach:
			{	strTmp.Format(_T("%d, "), nData.sCrack_Data[CRACK_RIGHT].lScreachCnt);	break;	}
			case eReportCol_Right_Cnt_Particle:
			{	strTmp.Format(_T("%d, "), nData.sCrack_Data[CRACK_RIGHT].lParticleCnt);	break;	}
			case eReportCol_Top_Start:
			{	strTmp.Format(_T("%.03f, "), nData.sChamfer_Data[eTop].dblStartPos);	break;	}
			case eReportCol_Top_End:
			{	strTmp.Format(_T("%.03f, "), nData.sChamfer_Data[eTop].dblEndtPos);		break;	}
			case eReportCol_Btm_Start:
			{	strTmp.Format(_T("%.03f, "), nData.sChamfer_Data[eBtm].dblStartPos);	break;	}
			case eReportCol_Btm_End:
			{	strTmp.Format(_T("%.03f, "), nData.sChamfer_Data[eBtm].dblEndtPos);		break;	}
			case eReportCol_Top_Cnt_CcutTop:
			{	strTmp.Format(_T("%d, "), nData.sChamfer_Data[eTop].lCcutTopNgCnt);		break;	}
			case eReportCol_Top_Cnt_CcutBtm:
			{	strTmp.Format(_T("%d, "), nData.sChamfer_Data[eTop].lCcutBtmNgCnt);		break;	}
			case eReportCol_Btm_Cnt_CcutTop:
			{	strTmp.Format(_T("%d, "), nData.sChamfer_Data[eBtm].lCcutTopNgCnt);		break;	}
			case eReportCol_Btm_Cnt_CcutBtm:
			{	strTmp.Format(_T("%d, "), nData.sChamfer_Data[eBtm].lCcutBtmNgCnt);		break;	}
			case eReportCol_Top_Cnt_Grind:
			{	strTmp.Format(_T("%d, "), nData.sChamfer_Data[eTop].lGrindNgCnt);		break;	}
			case eReportCol_Btm_Cnt_Grind:
			{	strTmp.Format(_T("%d, "), nData.sChamfer_Data[eBtm].lGrindNgCnt);		break;	}
			}

			strLine.Append(strTmp);
		}
		bRet = true;
	} while (false);

	return bRet;
}

bool LoadMap_ReportString(OUT map<CString, stUnitReport>& mapDefectReview, IN const CString & stRootPath, IN CMVTime& tmStartTime, IN CMVTime& tmEndTime, IN const int& nSearchMode, IN const bool* bSelDefectType, IN const CString& stGlsID, IN const CString& stLotID)
{
	bool bRet = false;
	CFileFind	cfile;
	CMVTime		curTime;
	CMVTime		tmCreate;
	CMVTime		tmLastWrite;
	CMVTime		tmStartDate;
	CMVTime		tmEndDate;

	CString	stDate = _T("");
	CString stFilePath = _T("");
	CString	stFileName = _T("");
	bool bLoop = false;
	MSG		msg;
	int		nYear = 0;
	int		nMonth = 0;


	do
	{
		mapDefectReview.clear();
		curTime = tmStartTime;
		tmStartDate.SetTime(tmStartTime.GetYear(), tmStartTime.GetMonth(), tmStartTime.GetDay(), tmStartTime.GetHour(), tmStartTime.GetMinute(), tmStartTime.GetSecond());
		tmEndDate.SetTime(tmEndTime.GetYear(), tmEndTime.GetMonth(), tmEndTime.GetDay(), tmEndTime.GetHour(), tmEndTime.GetMinute(), tmEndTime.GetSecond());

		if (tmStartDate == tmEndDate)
		{
			tmEndDate.Add(1, 0, 0, 0);
			tmEndDate.Subtract(0, 0, 0, 1);

		}

		while (true)
		{
			nYear = curTime.GetYear();
			nMonth = curTime.GetMonth();
			stDate.Format(_T("%d%02d"), nYear, nMonth);
			stFilePath.Format(_T("%s\\%s\\*.*"), stRootPath, stDate);

			bLoop = cfile.FindFile(stFilePath);

			if (tmStartTime > tmEndTime)
				break;

			while (bLoop)
			{
				while (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE))
				{
					TranslateMessage(&msg);
					DispatchMessage(&msg);
				}

				bLoop = cfile.FindNextFile();

				if (cfile.IsDots())
					continue;

				//if (cfile.IsDirectory() == false)
				//	continue;

				stFileName = cfile.GetFileName();

				cfile.GetCreationTime(tmCreate);
				cfile.GetLastWriteTime(tmLastWrite);

				if (tmCreate != tmLastWrite)
					tmCreate = tmLastWrite;

				if (RANGE_IN(tmCreate, tmStartDate, tmEndDate) == false)
					continue;

				stFilePath = cfile.GetFilePath();

				//시간 체크 구문 추가 예정
				Read_DefectReviewFile(mapDefectReview, tmStartTime, tmEndTime, stFilePath, nSearchMode, bSelDefectType, stGlsID, stLotID);
			}

			while (nMonth == curTime.GetMonth())
				curTime.Add(1, 0, 0, 0);

			if (curTime > tmEndTime)
				break;
		}

		bRet = true;
	} while (false);

	return bRet;
}

bool Read_DefectReviewFile(OUT map<CString, stUnitReport>& mapDayDefectReview, IN CMVTime& tmStartTime, IN CMVTime& tmEndTime, IN const CString& stPathName, IN const int& nSearchMode, IN const bool* bSelDefectType, IN const CString& stGlsID, IN const CString& stLotID)
{
	bool bRet = false;
	std::string filename;
	std::string stTmp;
	VecString vec_token;
	double		dIndex = 0.;
	double		dValue = 0.;
	stUnitReport	unitReport;
	CString		stDate;
	CString		stTime;
	CString		stDateTime;
	CMVTime		tmDateTime;
	int AllCnt = 0;
	int nDefectCnt[EDefectType_MAX];
	int nTknSize = 0;

	do
	{
		filename = CT2A(stPathName);
		CMVCsvRead csvRead(filename);
		unitReport.clear();
		vec_token.clear();
		while (csvRead.GetLine(vec_token))
		{
			nTknSize = (int)vec_token.size();
			if (nTknSize == eReportCol_MAX || nTknSize == eReportCol_Empty)	//eReportCol_Empty : 일 경우는 기존 구조, eReportCol_MAX : 신규 구조
			{
				++dIndex;
				for (int i = 0; i < EDefectType_MAX; i++)
				{
					nDefectCnt[i] = 0;
				}

				for (int i = 0; i < nTknSize - 1; i++)
				{
					stTmp = from_str_remove_blank(vec_token[i]);

					switch (i)
					{
					case eReportCol_Date:
					{	unitReport.strDate = stTmp;	break;	}
					case eReportCol_Time:
					{	unitReport.strTime = stTmp;	break;	}
					case eReportCol_GlassID:
					{	unitReport.strGlsID = stTmp;	break;	}
					case eReportCol_LotID:
					{	unitReport.strLotID = stTmp;	break;	}
					case eReportCol_ClientType:
					{	unitReport.strClientType = stTmp;	break;	}
					case eReportCol_Left_Start:
					{	unitReport.stCrack[CRACK_LEFT].dblStartPos = from_str_to_double(stTmp);	break;	}
					case eReportCol_Left_End:
					{	unitReport.stCrack[CRACK_LEFT].dblEndPos = from_str_to_double(stTmp);	break;	}
					case eReportCol_Right_Start:
					{	unitReport.stCrack[CRACK_RIGHT].dblStartPos = from_str_to_double(stTmp);	break;	}
					case eReportCol_Right_End:
					{	unitReport.stCrack[CRACK_RIGHT].dblEndPos = from_str_to_double(stTmp);	break;	}
					case eReportCol_Left_Cnt_Crack:
					{
						unitReport.stCrack[CRACK_LEFT].lCrackCnt = from_str_to_long(stTmp);
						nDefectCnt[EDefectType_Crack] += unitReport.stCrack[CRACK_LEFT].lCrackCnt;
						AllCnt += unitReport.stCrack[CRACK_LEFT].lCrackCnt;
						break;
					}
					case eReportCol_Left_Cnt_Chipping:
					{
						unitReport.stCrack[CRACK_LEFT].lChippingCnt = from_str_to_long(stTmp);
						nDefectCnt[EDefectType_Chipping] += unitReport.stCrack[CRACK_LEFT].lChippingCnt;
						AllCnt += unitReport.stCrack[CRACK_LEFT].lChippingCnt;
						break;
					}
					case eReportCol_Left_Cnt_Screach:
					{
						unitReport.stCrack[CRACK_LEFT].lScreachCnt = from_str_to_long(stTmp);
						nDefectCnt[EDefectType_Screach] += unitReport.stCrack[CRACK_LEFT].lScreachCnt;
						AllCnt += unitReport.stCrack[CRACK_LEFT].lScreachCnt;
						break;
					}
					case eReportCol_Left_Cnt_Particle:
					{
						unitReport.stCrack[CRACK_LEFT].lParticleCnt = from_str_to_long(stTmp);
						nDefectCnt[EDefectType_Particle] += unitReport.stCrack[CRACK_LEFT].lParticleCnt;
						AllCnt += unitReport.stCrack[CRACK_LEFT].lParticleCnt;
						break;
					}
					case eReportCol_Right_Cnt_Crack:
					{
						unitReport.stCrack[CRACK_RIGHT].lCrackCnt = from_str_to_long(stTmp);
						nDefectCnt[EDefectType_Crack] += unitReport.stCrack[CRACK_RIGHT].lCrackCnt;
						AllCnt += unitReport.stCrack[CRACK_RIGHT].lCrackCnt;
						break;
					}
					case eReportCol_Right_Cnt_Chipping:
					{
						unitReport.stCrack[CRACK_RIGHT].lChippingCnt = from_str_to_long(stTmp);
						nDefectCnt[EDefectType_Chipping] += unitReport.stCrack[CRACK_RIGHT].lChippingCnt;
						AllCnt += unitReport.stCrack[CRACK_RIGHT].lChippingCnt;
						break;
					}
					case eReportCol_Right_Cnt_Screach:
					{
						unitReport.stCrack[CRACK_RIGHT].lScreachCnt = from_str_to_long(stTmp);
						nDefectCnt[EDefectType_Screach] += unitReport.stCrack[CRACK_RIGHT].lScreachCnt;
						AllCnt += unitReport.stCrack[CRACK_RIGHT].lScreachCnt;
						break;
					}
					case eReportCol_Right_Cnt_Particle:
					{
						unitReport.stCrack[CRACK_RIGHT].lParticleCnt = from_str_to_long(stTmp);
						nDefectCnt[EDefectType_Particle] += unitReport.stCrack[CRACK_RIGHT].lParticleCnt;
						AllCnt += unitReport.stCrack[CRACK_RIGHT].lParticleCnt;
						break;
					}
					case eReportCol_Top_Start:
					{	unitReport.stGrind[eTop].dblStartPos = from_str_to_double(stTmp);	break;	}
					case eReportCol_Top_End:
					{	unitReport.stGrind[eTop].dblEndPos = from_str_to_double(stTmp);	break;	}
					case eReportCol_Btm_Start:
					{	unitReport.stGrind[eBtm].dblStartPos = from_str_to_double(stTmp);	break;	}
					case eReportCol_Btm_End:
					{	unitReport.stGrind[eBtm].dblEndPos = from_str_to_double(stTmp);	break;	}
					case eReportCol_Top_Cnt_CcutTop:
					{
						unitReport.stGrind[eTop].lCcutTopNgCnt = from_str_to_long(stTmp);
						nDefectCnt[EDefectType_Ccut] += unitReport.stGrind[eTop].lCcutTopNgCnt;
						AllCnt += unitReport.stGrind[eTop].lCcutTopNgCnt;
						break;
					}
					case eReportCol_Top_Cnt_CcutBtm:
					{
						unitReport.stGrind[eTop].lCcutBtmNgCnt = from_str_to_long(stTmp);
						nDefectCnt[EDefectType_Ccut] += unitReport.stGrind[eTop].lCcutBtmNgCnt;
						AllCnt += unitReport.stGrind[eTop].lCcutBtmNgCnt;
						break;
					}
					case eReportCol_Btm_Cnt_CcutTop:
					{
						unitReport.stGrind[eBtm].lCcutTopNgCnt = from_str_to_long(stTmp);
						nDefectCnt[EDefectType_Ccut] += unitReport.stGrind[eBtm].lCcutTopNgCnt;
						AllCnt += unitReport.stGrind[eBtm].lCcutTopNgCnt;
						break;
					}
					case eReportCol_Btm_Cnt_CcutBtm:
					{
						unitReport.stGrind[eBtm].lCcutBtmNgCnt = from_str_to_long(stTmp);
						nDefectCnt[EDefectType_Ccut] += unitReport.stGrind[eBtm].lCcutBtmNgCnt;
						AllCnt += unitReport.stGrind[eBtm].lCcutBtmNgCnt;
						break;
					}
					case eReportCol_Top_Cnt_Grind:
					{
						unitReport.stGrind[eTop].lGrindNgCnt = from_str_to_long(stTmp);
						nDefectCnt[EDefectType_G_Distance] += unitReport.stGrind[eTop].lGrindNgCnt;
						AllCnt += unitReport.stGrind[eTop].lGrindNgCnt;
						break;
					}
					case eReportCol_Btm_Cnt_Grind:
					{
						unitReport.stGrind[eBtm].lGrindNgCnt = from_str_to_long(stTmp);
						nDefectCnt[EDefectType_G_Distance] += unitReport.stGrind[eBtm].lGrindNgCnt;
						AllCnt += unitReport.stGrind[eBtm].lGrindNgCnt;
						break;
					}
					case eReportCol_Comment:
					{	unitReport.strComment = stTmp;	break;	}
					default:
						break;
					}
				}
			}
			else
			{
				CLogManager::Write(0, _T("Data Match Fail........."));
			}

			stDate.Format(_T("%s"), from_str_to_CString(unitReport.strDate));
			stTime.Format(_T("%06d"), from_str_to_long(unitReport.strTime));


			//Time Check 조건문 추가
			tmDateTime.SetTime2(stDate, stTime);
#if 1
			CString	stMsg = _T("");
			stMsg.Format(_T("%04d.%02d.%02d %02d:%02d:%02d"),
				tmDateTime.GetYear(), tmDateTime.GetMonth(), tmDateTime.GetDay(), tmDateTime.GetHour(), tmDateTime.GetMinute(), tmDateTime.GetSecond());
#endif // 1

			if (RANGE_IN(tmDateTime, tmStartTime, tmEndTime))
			{
				bool bCheck = false;

				stDateTime.Format(_T("%s_%s"), stDate, stTime);
				switch (nSearchMode)
				{
				case EReport_All:
				{
					if (CheckGlassLotID(unitReport, stGlsID, stLotID) == true)
						bCheck = true;
					//mapDayDefectReview.insert(make_pair(stDateTime, unitReport));
					break;
				}
				case EReport_OK:
				{
					if (AllCnt == 0)
					{
						if (CheckGlassLotID(unitReport, stGlsID, stLotID) == true)
							bCheck = true;
						//mapDayDefectReview.insert(make_pair(stDateTime, unitReport));
					}
					break;
				}
				case EReport_NG:
				{
					for (int i = 0; i < EDefectType_MAX; i++)
					{
						if ((bSelDefectType[i] == true) && (nDefectCnt[i] > 0))
						{
							if (CheckGlassLotID(unitReport, stGlsID, stLotID) == true)
							{
								bCheck = true;
								//mapDayDefectReview.insert(make_pair(stDateTime, unitReport));
								break;
							}
						}
					}
					break;
				}
				default:
					break;
				}

				if (bCheck == true)
					mapDayDefectReview.insert(make_pair(stDateTime, unitReport));
			}
			AllCnt = 0;
			unitReport.clear();
			vec_token.clear();
		}
		if (dIndex == 0)
			break;

		bRet = true;
	} while (false);

	return bRet;
}

bool CheckGlassLotID(IN stUnitReport& unitReport, IN CString stGlsID, IN CString stLotID)
{
	bool bRet = true;
	int nCompGls = 0;
	int nCompLot = 0;
	CString stTmpGls = from_str_to_CString(unitReport.strGlsID);
	CString stTmpLot = from_str_to_CString(unitReport.strLotID);

	stGlsID.MakeUpper();
	stLotID.MakeUpper();
	stGlsID = stGlsID.Trim(_T(' '));
	stLotID = stLotID.Trim(_T(' '));
	stTmpGls = stTmpGls.Trim(_T(' '));
	stTmpLot = stTmpLot.Trim(_T(' '));
	nCompGls = stGlsID.Compare(stTmpGls);
	nCompLot = stLotID.Compare(stTmpLot);

	do
	{
		if ((stGlsID.Compare(_T("")) == 0) && (stLotID.Compare(_T("")) == 0))
		{
			break;
		}
		else if ((stGlsID.Compare(_T("")) != 0) && (stLotID.Compare(_T("")) != 0))
		{
			if ((nCompGls == 0) && (nCompLot == 0))
			{
				break;
			}
		}
		else
		{
			if ((stLotID.Compare(_T("")) == 0) && (nCompGls == 0))
			{
				break;
			}
			else if ((stGlsID.Compare(_T("")) == 0) && (nCompLot == 0))
			{
				break;
			}
		}
		bRet = false;
	} while (false);

	return bRet;
}
