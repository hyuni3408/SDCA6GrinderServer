#include "stdafx.h"
#include "FormViewDefectReview.h"

bool CFormViewDefectReview::LoadGrindDistInfo(
	OUT map<double, FindPairPoint>& mapGrindDist, OUT map<int, CRavidImage*>& mapImg, 
	IN const int& nClientID, IN const eChamferType& eType, IN const bool* bSelDefectType, 
	IN const stUnitReport& stReport)
{
	bool bRet = false;
	CString strPath = _T("");
	CString stFindPathName = _T("");
	CString stPathName = _T("");
	CString	strRootImg = _T("");
	CString			strLoadImgPath = _T("");
	map<double, FindPairPoint> mapGrindInfo;
	int		nID = 0;
	int		nImgPathCh = 0;

	do
	{
		if (mapGrindDist.size() > 0)
			mapGrindDist.clear();

		if (mapImg.size())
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
		nID = ((int)ELineCamSel::LINE_LEFT) + (int)eType;
		nImgPathCh = (nID == (int)ELineCamSel::LINE_LEFT) ? eTop_Distance_NG: eBtm_Distance_NG;

		//파일 경로 및 이름 정의
		GetFilePath_ClientData(strPath, nClientID, stReport, _T("GrindData"));
		GetFilePath_ClientImage(strRootImg, nClientID, stReport);

		switch (eType)
		{
		case eChamferType::TOP:
		{
			stFindPathName.Format(_T("%s\\Grind_Top_*.csv"), strPath);
			break;
		}
		case eChamferType::BOTTOM:
		{
			stFindPathName.Format(_T("%s\\Grind_Bottom_*.csv"), strPath);
			break;
		}
		default:
			break;
		}

		if (stFindPathName == _T(""))
			break;

		stPathName = _T("");
		CMVTime fileTime;
		if ((strPath != _T("")) && FindLastFileName(stPathName, stFindPathName, &fileTime) == true)
		{
			if (ReadGrindPairPointData(mapGrindInfo, stPathName) == true)
			{
				//Fill Data
				if ((bSelDefectType[(int)EDefectType_G_Distance] == true) &&
					(stReport.stGrind[(int)eType].lGrindNgCnt > 0))
				{
					//이미지 경로 얻어오기
					if (fileTime < theApp.m_NewImgPathTime)
						GetFilePath_GrindNgImage(strLoadImgPath, strRootImg, nImgPathCh);
					else
						GetFilePath_GrindNgImageAddPath(strLoadImgPath, strRootImg, nImgPathCh);

					//Image Load
					CRavidImage*	ri;

					for (int i = 0; i < DF_GRIND_DATA_COUNT; i++)
					{
						auto it = mapGrindInfo.find((double)(i + 1));

						if (it != mapGrindInfo.end())
						{
							ri = new CRavidImage;
							if (((*it).second.bGrindNG == true) &&
								(strLoadImgPath != _T("")) &&
								(GrindDistImageLoad(ri, (*it).first, strLoadImgPath) == true))
							{
								mapGrindDist.insert((*it));
								mapImg.insert(make_pair((*it).first, ri));
							}
						}
					}
					mapGrindInfo.clear();

					//if (ri != nullptr)
					//{
					//	delete ri;
					//	ri = nullptr;
					//}
				}
			}
		}

		bRet = true;
	} while (false);

	return bRet;
}

bool CFormViewDefectReview::ComputeGrinderPosition(
	OUT CRavidPoint<double>& dblPt, 
	IN const int& nClientID, 
	IN const eChamferType& eType, 
	IN const int& nID,
	IN const bool& bIsGlsA,
	IN const stGrindReport& stData)
{
	bool bRet = false;
	CRavidPoint<double>	dblPos;
	double	dIntervalDist = 0.;

	do
	{
		dblPt = CRavidPoint<double>(0., 0.);
		dblPos = CRavidPoint<double>(0., 0.);
		dIntervalDist = (DF_POSITION_P_Y * 2.) / DF_GRIND_DATA_COUNT;

		switch (nClientID)
		{
		case EChannel_SOCKET::EChannel_Long:
		{
			if (bIsGlsA == true)
			{
				dblPt.x = DF_POSITION_N_Y
					+ (nID * dIntervalDist);
				dblPt.y = DF_POSITION_ZERO;
			}
			else
			{
				dblPt.x = DF_POSITION_P_Y
					- (nID * dIntervalDist);
				dblPt.y = DF_POSITION_ZERO;
			}
		}
		default:
			break;
		}
		bRet = true;
	} while (false);

	return bRet;
}

bool CFormViewDefectReview::DisplayGrindDistInfo(
	IN const int& nClientID, IN const eChamferType& eType, 
	IN const stUnitReport& stReport, IN const bool& bIsGlsA, 
	IN map<double, FindPairPoint>& mapGrindDist, IN map<int, CRavidImage*>& vecImg)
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
			auto it2 = mapGrindDist.begin();
			for (auto it = vecImg.begin(); it != vecImg.end(); ++it, ++it2)
			{
				nLine = 0;
				nImgCnt = pThum->GetImageCount();
				//이미지 출력
				pThum->AddImage((*it).second);

				//Grind 위치 계산
				nID = (int)((*it2).first);
				ComputeGrinderPosition(dblPt, nClientID, eType, nID, bIsGlsA, stReport.stGrind[nClientID]);

				//Layer Get
				pIdxLayer = pThum->GetLayer(0);
				//Grind 위치 출력
				switch (eType)
				{
				case eChamferType::TOP:
				{
					strMsg.Format(_T("상면"));
					break;
				}
				case eChamferType::BOTTOM:
				{
					strMsg.Format(_T("하면"));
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

				//Grind 면취량 출력
				strMsg.Format(_T("면취량 : %.03f"), (*it2).second.dDistance);
				pIdxLayer->DrawText(nImgCnt, CRavidPoint<double>(10, 40 + (70 * nLine)), strMsg, LIME, BLACK, 18);
			}

		}
		bRet = true;
	} while (false);

	return bRet;
}


bool CFormViewDefectReview::UpdateGrindDistInfo(
	IN const stUnitReport& stReport, IN const int& nClientID, 
	IN const bool* bSelDefectType, IN const bool& bIsGlsA)
{
	bool bRet = false;

	do
	{
		for (int nCam = 0; nCam < (int)eChamferType::COUNT; nCam++)
		{
			LoadGrindDistInfo(m_mapGrindDistInfo[nCam], m_mapGrindDistImg[nCam], nClientID, (eChamferType)nCam, bSelDefectType, stReport);
			DisplayGrindDistInfo(nClientID, (eChamferType)nCam, stReport, bIsGlsA, m_mapGrindDistInfo[nCam], m_mapGrindDistImg[nCam]);
		}
		bRet = true;
	} while (false);

	return bRet;
}