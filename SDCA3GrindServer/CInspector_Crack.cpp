#include "stdafx.h"
#include "CInspector_Crack.h"

CInspector_Crack::CInspector_Crack()
{

}

CInspector_Crack::~CInspector_Crack()
{
	
}

bool CInspector_Crack::InspectCrack(Ravid::Algorithms::CRavidImage * pImgInfo, int nChannel, SInspectData& sData)
{

	bool bReturn = false;

	CString strResult;

	do
	{	

		bReturn = true;
	}
	while(false);

	strResult.Format(_T("Crack Inspect End"));
	CLogManager::Write(0,strResult);
	
	return bReturn;
}