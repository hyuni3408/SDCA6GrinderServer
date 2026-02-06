#include "stdafx.h"
#include "FormViewDefectReview.h"


bool CFormViewDefectReview::LoadDefectInfo(
	OUT vector<sDefectInfo_s>& vecDefect, OUT vector<CRavidImage*>& vecImg, 
	IN const int& nClientID, IN const Crack_Cam& eCam, IN const bool* bSelDefectType, IN const stUnitReport& stReport)
{
	bool bRet = false;
	CString strPath = _T("");
	CString stPathName = _T("");
	CString stFindPathName = _T("");
	CString strDefectName = _T("");
	CString strImgPath = _T("");
	sDefectInfo	sDefect;
	int		nDefectCnt = 0;
	int		nRow = 0;
	std::string filename;
	VecString vec_token;


	do
	{
		if(vecDefect.size() > 0)
			vecDefect.clear();

		if (vecImg.size() > 0)
		{
			int nSize = vecImg.size();
			for (auto it = vecImg.begin(); it != vecImg.end() ; ++it)
			{
				if ((*it) != nullptr)
				{
					delete (*it);
					(*it) = nullptr;
				}
			}
			vecImg.clear();
		}
		//파일 경로 및 이름 정의
		GetFilePath_ClientData(strPath, nClientID, stReport, _T("CurvedData"));
		stFindPathName.Format(_T("%s\\CrackDefect_%s_*.csv"), strPath, GetCrackSideName(eCam));

		CMVTime fileTime;
		if ((strPath != _T("")) &&  (FindLastFileName(stPathName, stFindPathName, &fileTime) == true))
		{
			if ((stReport.stCrack[eCam].lCrackCnt > 0) ||
				(stReport.stCrack[eCam].lChippingCnt > 0) ||
				(stReport.stCrack[eCam].lScreachCnt > 0) ||
				(stReport.stCrack[eCam].lParticleCnt > 0))
			{
				//이미지 경로 얻어오기
				if (fileTime < theApp.m_NewImgPathTime)
					GetFilePath_ClientDefectImage(strImgPath, nClientID, eCam, stReport);
				else
					GetFilePath_ClientDefectImageAddPath(strImgPath, nClientID, eCam, stReport);

				filename = CT2A(stPathName);
				vec_token.clear();
				CMVCsvRead csvRead(filename);

				//file Read
				csvRead.GetLine(vec_token);			//Title
				vec_token.clear();

				//Data
				while (csvRead.GetLine(vec_token))
				{
					//Data Fill
					Fill_DefectInfoData(nDefectCnt, strDefectName, sDefect, nRow, vec_token);

					if (bSelDefectType[sDefect.eType] == true)
					{
						//Image Load
						CRavidImage*	ri;
						ri = new CRavidImage;

						if ((strImgPath != _T("")) && (DefectImageLoad(ri, eCam, strImgPath, strDefectName, nRow, nDefectCnt) == true))
						{
							vecDefect.push_back(sDefect);
							vecImg.push_back(ri);
						}
						else
						{
							CLogManager::Write(0, _T("Image Load Fail : Ch(%d), ImgPath(%s), DefectName(%s), Row(%d), DefectCnt(%d)"), eCam, strImgPath, strDefectName, nRow, nDefectCnt);
						}

						//if (ri != nullptr)
						//{
						//	delete ri;
						//	ri = nullptr;
						//}
					}
					vec_token.clear();
				}
			}

		}

		bRet = true;
	} while (false);

	return bRet;
}

bool CFormViewDefectReview::ComputeDefectPostion(
	OUT CRavidPoint<double>& dblPt, 
	IN const int& nClientID, 
	IN const Crack_Cam& eType, 
	IN const bool& bIsGlsA,
	IN const stCrackReport& stData,
	IN sDefectInfo_s stDefect)
{
	bool bRet = false;
	CRavidPoint<double>	dblPos;
	do
	{
		dblPt = CRavidPoint<double>(0., 0.);
		dblPos = CRavidPoint<double>(0., 0.);
		stDefect.rrDefectArea.GetCenter(dblPos);

		switch (nClientID)
		{
		case EChannel_SOCKET::EChannel_Short:
		{
			if (bIsGlsA == true)
			{
				switch (eType)
				{
				case CRACK_LEFT:
				{
					dblPt.y = DF_POSITION_P_X
						- (Pixel2Real((stDefect.nSizeY * stDefect.nShotNum) + dblPos.y, PXL_RESOLUTION_CRACK)
						- Pixel2Real(stData.dblStartPos, PXL_RESOLUTION_CRACK));
					dblPt.x = DF_POSITION_N_Y;
					break;
				}
				case CRACK_RIGHT:
				{
					dblPt.y = DF_POSITION_P_X
						- (Pixel2Real((stDefect.nSizeY * stDefect.nShotNum) + dblPos.y, PXL_RESOLUTION_CRACK)
						- Pixel2Real(stData.dblStartPos, PXL_RESOLUTION_CRACK));
					dblPt.x = DF_POSITION_P_Y;
					break;
				}
				default:
					break;
				}
			}
			else
			{
				switch (eType)
				{
				case CRACK_LEFT:
				{
					dblPt.y = DF_POSITION_N_X
						+ (Pixel2Real(dblPos.y, PXL_RESOLUTION_CRACK)
						- Pixel2Real(stData.dblStartPos, PXL_RESOLUTION_CRACK));
					dblPt.x = DF_POSITION_P_Y;
					break;
				}
				case CRACK_RIGHT:
				{
					dblPt.y = DF_POSITION_N_X
						+ (Pixel2Real(dblPos.y, PXL_RESOLUTION_CRACK)
						- Pixel2Real(stData.dblStartPos, PXL_RESOLUTION_CRACK));
					dblPt.x = DF_POSITION_N_Y;
					break;
				}
				}
			}
			break;
		}
		case EChannel_SOCKET::EChannel_Long:
		{
			if (bIsGlsA == true)
			{
				switch (eType)
				{
				case CRACK_LEFT:
				{
					dblPt.x = DF_POSITION_N_Y
						+ (Pixel2Real(dblPos.y, PXL_RESOLUTION_CRACK)
						- Pixel2Real(stData.dblStartPos, PXL_RESOLUTION_CRACK));
					dblPt.y = DF_POSITION_ZERO;
					break;
				}
				case CRACK_RIGHT:
				{
					dblPt.x = DF_POSITION_N_Y
						+ (Pixel2Real(dblPos.y, PXL_RESOLUTION_CRACK)
						- Pixel2Real(stData.dblStartPos, PXL_RESOLUTION_CRACK));
					dblPt.y = DF_POSITION_P_X;
					break;
				}
				default:
					break;
				}
			}
			else
			{
				switch (eType)
				{
				case CRACK_LEFT:
				{
					dblPt.x = DF_POSITION_P_Y
						- (Pixel2Real(dblPos.y, PXL_RESOLUTION_CRACK)
						+ Pixel2Real(stData.dblStartPos, PXL_RESOLUTION_CRACK));
					dblPt.y = DF_POSITION_ZERO;
					break;
				}
				case CRACK_RIGHT:
				{
					dblPt.x = DF_POSITION_P_Y
						- (Pixel2Real(dblPos.y, PXL_RESOLUTION_CRACK)
						+ Pixel2Real(stData.dblStartPos, PXL_RESOLUTION_CRACK));
					dblPt.y = DF_POSITION_N_X;
					break;
				}
				}
			}
			break;
		}
		default:
			break;
		}
		bRet = true;
	} while (false);

	return bRet;
}

bool CFormViewDefectReview::DisplayDefectInfo(
	IN const int& nClientID, IN const Crack_Cam& eType ,
	IN const stUnitReport& stReport, IN const bool& bIsGlsA, 
	IN vector<sDefectInfo_s>& vecDefect, IN const vector<CRavidImage*>& vecImg)
{
	bool bRet = false;
	CRavidThumbnailView * pThum = nullptr;
	CRavidThumbnailViewLayer* pIdxLayer = nullptr;
	CRavidPoint<double>		dblPt;
	CString		strMsg = _T("");
	int			nImgCnt = 0;
	int			nLine = 0;
	int			nIntervalY = 35;
	CString		stType = _T("");
	
	do
	{
		pThum = DYNAMICCAST_FINDVIEW(CRavidThumbnailView, EViewType_FormView_DefectThumbnail);
		if (pThum != nullptr)
		{
			auto it2 = vecDefect.begin();
			for (auto it = vecImg.begin(); it != vecImg.end() ; ++it, ++it2)
			{
				nLine = 0;
				nImgCnt = pThum->GetImageCount();
				//이미지 출력
				pThum->AddImage((*it));

				//Defect 위치 계산
				ComputeDefectPostion(dblPt, nClientID, eType, bIsGlsA, stReport.stCrack[eType], (*it2));
				
				//Layer Get
				pIdxLayer = pThum->GetLayer(0);

				stType = GetDefectName((*it2).eType);
				//Grind 위치 출력
				switch (eType)
				{
				case Crack_Cam::CRACK_LEFT:
				{
					strMsg.Format(_T("Left (%s)"), stType);
					break;
				}
				case Crack_Cam::CRACK_RIGHT:
				{
					strMsg.Format(_T("Right (%s)"), stType);
					break;
				}
				default:
					break;
				}

				if ((*it2).eType == EDefectType_Crack)
				{
					nIntervalY = 70;
				}
				else
				{
					nIntervalY = 35;
				}
				pIdxLayer->DrawText(nImgCnt, CRavidPoint<double>(10, 10 + (nIntervalY * nLine)), strMsg, LIME, BLACK, 18);
				nLine++;


				//Defect 위치 출력
				strMsg.Format(_T("X : %.03f"), dblPt.x);
				pIdxLayer->DrawText(nImgCnt, CRavidPoint<double>(10, 10 + (nIntervalY * nLine)), strMsg, LIME, BLACK, 18);
				nLine++;
			
				strMsg.Format(_T("Y : %.03f"), dblPt.y);
				pIdxLayer->DrawText(nImgCnt, CRavidPoint<double>(10, 10 + (nIntervalY * nLine)), strMsg, LIME, BLACK, 18);
				nLine++;
				
				//Defect 사이즈 출력
				strMsg.Format(_T("폭 : %.03f"), (*it2).rrDefectArea.GetWidth());
				pIdxLayer->DrawText(nImgCnt, CRavidPoint<double>(10, 10 + (nIntervalY * nLine)), strMsg, LIME, BLACK, 18);
				nLine++;

				strMsg.Format(_T("높이 : %.03f"), (*it2).rrDefectArea.GetHeight());
				pIdxLayer->DrawText(nImgCnt, CRavidPoint<double>(10, 10 + (nIntervalY * nLine)), strMsg, LIME, BLACK, 18);
				nLine++;

			}

		}
		bRet = true;
	} while (false);

	return bRet;
}

bool CFormViewDefectReview::UpdateDefectInfo(
	IN const stUnitReport& stReport, IN const int& nClientID, 
	IN const bool* bSelDefectType, IN const bool& bIsGlsA)
{
	bool bRet = false;
	int nSize = 0;

	do
	{
		for (int nCam = 0; nCam < Crack_Cam::CRACK_MAX; nCam++)
		{
			LoadDefectInfo(m_vecDefectInfo[nCam], m_vecDefectImg[nCam], nClientID, (Crack_Cam)nCam, bSelDefectType, stReport);
			DisplayDefectInfo(nClientID, (Crack_Cam)nCam, stReport, bIsGlsA, m_vecDefectInfo[nCam], m_vecDefectImg[nCam]);
		}
		bRet = true;
	} while (false);

	return bRet;
}