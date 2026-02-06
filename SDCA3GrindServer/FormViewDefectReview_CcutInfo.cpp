#include "stdafx.h"
#include "FormViewDefectReview.h"


bool CFormViewDefectReview::LoadCcutInfo(
	OUT map<int, CcutPairPtInfo>& mapCcutInfo, OUT map<int, CRavidImage*>& mapImg, 
	IN const int& nClientID, IN const bool* bSelDefectType, IN const stUnitReport& stReport)
{
	bool bRet = false;
	CString strPath = _T("");
	CString stPathName = _T("");
	CString strDefectName = _T("");
	CString	strRootImg = _T("");
	CString stFindPathName = _T("");
	CString			strLoadImgPath = _T("");
	std::string filename;
	VecString vec_token;
	CcutPairPtInfo	sCcutData[ePosition_MAX];
	CcutPairPtInfo*	ptCcutInfo = nullptr;
	int				nIndex = 0;
	bool			bPush[ePosition_MAX] = { false, };
	int		nImgPathCh = 0;
	int		nID = 0;

	do
	{		
		if (mapCcutInfo.size() > 0)
			mapCcutInfo.clear();

		if (mapImg.size() > 0)
		{
			for (auto it = mapImg.begin(); it != mapImg.end(); ++it)
			{
				if (it->second != nullptr)
				{
					delete it->second;
					it->second = nullptr;
				}
			}
			mapImg.clear();
		}

		//파일 경로 및 이름 정의
		GetFilePath_ClientData(strPath, nClientID, stReport, _T("GrindData"));

		for (int nCam = 0; nCam < (int)eChamferType::COUNT; nCam++)
		{
			nID = ((int)ELineCamSel::LINE_LEFT) + nCam;
			nImgPathCh = (nID == (int)ELineCamSel::LINE_LEFT) ? eTop_Ccut_NG : eBtm_Ccut_NG;

			GetFilePath_ClientImage(strRootImg, nClientID, stReport);

			//기준 Time Check 함수 추가


			sCcutData[ePosition_Top].clear();
			sCcutData[ePosition_Btm].clear();

			switch ((eChamferType)nCam)
			{
			case eChamferType::TOP:
			{
				stFindPathName.Format(_T("%s\\Grind_TopCcut_*.csv"), strPath);
				break;
			}
			case eChamferType::BOTTOM:
			{
				stFindPathName.Format(_T("%s\\Grind_BottomCcut_*.csv"), strPath);
				break;
			}
			default:
				break;
			}

			CMVTime fileTime;
			stPathName = _T("");
			if ((strPath != _T("")) && (FindLastFileName(stPathName, stFindPathName, &fileTime) == true))
			{
				if (ReadCcutData(sCcutData, stPathName) == true)
				{
					if (stReport.stGrind[nCam].lCcutTopNgCnt > 0)
					{
						nIndex = (nCam * (int)eChamferType::COUNT);
						bPush[ePosition_Top] = true;
					}
					if (stReport.stGrind[nCam].lCcutBtmNgCnt > 0)
					{
						nIndex = (nCam * (int)eChamferType::COUNT) + 1;
						bPush[ePosition_Btm] = true;
					}

					if (bSelDefectType[(int)EDefectType_Ccut] == true)
					{
						//이미지 경로 얻어오기
						if (fileTime < theApp.m_NewImgPathTime)
							GetFilePath_GrindNgImage(strLoadImgPath, strRootImg, nImgPathCh);
						else
							GetFilePath_GrindNgImageAddPath(strLoadImgPath, strRootImg, nImgPathCh);

						//Image Load
						CRavidImage* ri;
						ri = new CRavidImage;

						for (int nPos = 0; nPos < ePosition_MAX; nPos++)
						{
							if ((bPush[nPos] == true) && (strLoadImgPath != _T("")) && (CcutImageLoad(ri, nPos, strLoadImgPath) == true))
							{
								mapCcutInfo.insert(make_pair(nIndex, sCcutData[nPos]));
								mapImg.insert(make_pair(nIndex, ri));
							}
						}

						//if (ri != nullptr)
						//{
						//	delete ri;
						//	ri = nullptr;
						//}
					}
				}
			}

		}


		bRet = true;
	} while (false);

	return bRet;
}

bool CFormViewDefectReview::ComputeCcutPosition(
	OUT CRavidPoint<double>& dblPt, 
	IN const int& nClientID, 
	IN const int& nID, 
	IN const bool& bIsGlsA,
	IN const stGrindReport& stData)
{
	bool bRet = false;
	CRavidPoint<double>	dblPos;

	do
	{
		dblPt = CRavidPoint<double>(0., 0.);
		dblPos = CRavidPoint<double>(0., 0.);

		switch (nClientID)
		{
		case EChannel_SOCKET::EChannel_Long:
		{
			if (bIsGlsA == true)
			{
				switch (nID)
				{
				case 0:		//상면 상부
				case 2:		//하면 상부
				{
					dblPt.x = DF_POSITION_N_Y;
						//+ Pixel2Real(stCcut.rrCornerPt.y, PXL_RESOLUTION_GRIND)
						//- Pixel2Real(stData.dblStartPos, PXL_RESOLUTION_GRIND);
					dblPt.y = DF_POSITION_ZERO;
					break;
				}
				case 1:		//상면 하부
				case 3:		//하면 하부
				{
					dblPt.x = DF_POSITION_P_Y;
						//+ Pixel2Real(stCcut.rrCornerPt.y, PXL_RESOLUTION_GRIND)
						//- Pixel2Real(stData.dblStartPos, PXL_RESOLUTION_GRIND);
					dblPt.y = DF_POSITION_ZERO;
					break;
				}
				default:
					break;
				}
			}
			else
			{
				switch (nID)
				{
				case 0:
				case 2:
				{
					dblPt.x = DF_POSITION_P_Y;
					//+ Pixel2Real(stCcut.rrCornerPt.y, PXL_RESOLUTION_GRIND)
					//- Pixel2Real(stData.dblStartPos, PXL_RESOLUTION_GRIND);
					dblPt.y = DF_POSITION_ZERO;
					break;
				}
				case 1:
				case 3:
				{
					dblPt.y = DF_POSITION_N_Y;
					//+ Pixel2Real(stCcut.rrCornerPt.y, PXL_RESOLUTION_GRIND)
					//- Pixel2Real(stData.dblStartPos, PXL_RESOLUTION_GRIND);
					dblPt.x = DF_POSITION_ZERO;
					break;
				}
				default:
					break;
				}
			}
		}
		default:
			break;
		}
		bRet = true;
	} while (false);

	return bRet;
}

bool CFormViewDefectReview::DisplayCcutInfo(
	IN const int& nClientID, IN const stUnitReport& stReport, 
	IN const bool& bIsGlsA, IN const map<int, CcutPairPtInfo>& mapCcutInfo, IN const map<int, CRavidImage*>& vecImg)
{
	bool bRet = false;
	CRavidThumbnailView * pThum = nullptr;
	CRavidThumbnailViewLayer* pIdxLayer = nullptr;
	CRavidPoint<double>		dblPt;
	int						nID = 0;
	CString		strMsg = _T("");
	int			nImgCnt = 0;
	int			nLine = 0;

	do
	{
		pThum = DYNAMICCAST_FINDVIEW(CRavidThumbnailView, EViewType_FormView_DefectThumbnail);
		if (pThum != nullptr)
		{
			auto it2 = mapCcutInfo.begin();
			for (auto it = vecImg.begin(); it != vecImg.end(); ++it, ++it2)
			{
				nLine = 0;
				nImgCnt = pThum->GetImageCount();
				//이미지 출력
				pThum->AddImage((*it).second);

				//Ccut 위치 계산
				nID = (*it2).first;
				ComputeCcutPosition(dblPt, nClientID, nID, bIsGlsA, stReport.stGrind[nClientID]);
				
				//Layer Get
				pIdxLayer = pThum->GetLayer(0);
				
				//Ccut 위치 출력
				switch (nID)
				{
				case 0:
				{
					strMsg.Format(_T("상면 상부"));
					break;
				}
				case 2:
				{
					strMsg.Format(_T("하면 상부"));
					break;
				}
				case 1:
				{
					strMsg.Format(_T("상면 하부"));
					break;
				}
				case 3:
				{
					strMsg.Format(_T("하면 하부"));
					break;
				}
				default:
					break;
				}
				pIdxLayer->DrawText(nImgCnt, CRavidPoint<double>(10, 40 + (70 * nLine)), strMsg, LIME, BLACK, 18);
				nLine++;

				//Defect 위치 출력
				strMsg.Format(_T("X : %.03f"), dblPt.x);
				pIdxLayer->DrawText(nImgCnt, CRavidPoint<double>(10, 40 + (70 * nLine)), strMsg, LIME, BLACK, 18);
				nLine++;

				strMsg.Format(_T("Y : %.03f"), dblPt.y);
				pIdxLayer->DrawText(nImgCnt, CRavidPoint<double>(10, 40 + (70 * nLine)), strMsg, LIME, BLACK, 18);
				nLine++;

				//Ccut 오류량 출력
				strMsg.Format(_T("C-cut 길이(HxVxC)"));
				pIdxLayer->DrawText(nImgCnt, CRavidPoint<double>(10, 40 + (70 * nLine)), strMsg, LIME, BLACK, 18);
				nLine++;

				strMsg.Format(_T("%.03f x %.03f x %.03f"),
					(*it2).second.dHorizontalDist, 
					(*it2).second.dVerticalDist,
					(*it2).second.dCornerDist);
				pIdxLayer->DrawText(nImgCnt, CRavidPoint<double>(10, 40 + (70 * nLine)), strMsg, LIME, BLACK, 18);
			}
		}
		bRet = true;
	} while (false);
	return bRet;
}

bool CFormViewDefectReview::UpdateCcutInfo(
	IN const stUnitReport& stReport, IN const int& nClientID, 
	IN const bool* bSelDefectType, IN const bool& bIsGlsA)
{
	bool bRet = false;


	do
	{
		LoadCcutInfo(m_mapCcutInfo, m_mapCcutImg, nClientID, bSelDefectType, stReport);
		DisplayCcutInfo(nClientID, stReport, bIsGlsA, m_mapCcutInfo, m_mapCcutImg);
		bRet = true;
	} while (false);

	return bRet;
}
