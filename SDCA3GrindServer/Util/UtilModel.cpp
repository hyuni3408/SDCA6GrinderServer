#include "stdafx.h"
#include "UtilModel.h"

#include "UtilCommFuncFile.h"

CUtilModel::CUtilModel()
{	

	CString strCurrentPath;
	GetCurrentDirectory(MAX_PATH, strCurrentPath.GetBuffer(MAX_PATH));

	m_strFilePath.Empty();
	m_strFilePath.Format(_T("%s\\LastModel.ini"), strCurrentPath);

}


CUtilModel::~CUtilModel()
{
}



CModelInfo * CUtilModel::GetOpenedModelInfo()
{
	CModelInfo* pResult = nullptr;

	for(int i = 0; i < (int)CModelManager::GetModelInfoCount(); ++i)
	{
		CModelInfo* pModelInfo = CModelManager::GetModelInfo(i);
		if(pModelInfo)
		{
			if(pModelInfo->IsOpen())
			{
				pResult = pModelInfo;
				break;
			}
		}
	}

	return pResult;
}

int CUtilModel::GetOpenedModelNumber()
{
	int nReturn = 0;

	do
	{
		CModelInfo* pOpenedModelInfo = GetOpenedModelInfo();
		if(!pOpenedModelInfo)
			break;

		nReturn = pOpenedModelInfo->GetModelNumber();


	}
	while(false);


	return nReturn;
}

CString CUtilModel::GetOpenedModelName()
{
	CString strReturn;

	do
	{
		CModelInfo* pOpenedModelInfo = GetOpenedModelInfo();
		if(!pOpenedModelInfo)
			break;

		strReturn = pOpenedModelInfo->GetModelName();

	}
	while(false);


	return strReturn;
}

bool CUtilModel::SaveLastModel(int nModel)
{
	bool bReturn = false;
	do
	{

		CUtilCommFuncFile ucff;
		
		if(ucff.IsFileExist(m_strFilePath))
			ucff.FileDelete(m_strFilePath);

		CString strApp;
		CString strKey;
		CString strIni;

		strApp = _T("LAST MODEL");
		strKey = _T("Model Number");

		strIni.Format(_T("%d"), nModel);

		if(!ucff.WriteInIString(strApp, strKey, strIni, m_strFilePath))
			break;


		CModelInfo* pModelInfo = CModelManager::FindModelInfo(nModel);
		if(!pModelInfo)
			break;

		strKey = _T("Model Name");
		strIni.Format(_T("%s"), pModelInfo->GetModelName());
		if(!ucff.WriteInIString(strApp, strKey, strIni, m_strFilePath))
			break;


		bReturn = true;

	}
	while(false);
	return bReturn;
}

bool CUtilModel::OpenLastModel()
{
	bool bReturn = false;
	do
	{
		CUtilCommFuncFile ucff;

		if(!ucff.IsFileExist(m_strFilePath))
		{
			SaveLastModel(1);
		}

		CString strApp;
		CString strKey;

		TCHAR	lpszBuf[256];

		int nModelNumber = 0;

		strApp = _T("LAST MODEL");
		strKey = _T("Model Number");

		ZeroMemory(lpszBuf, sizeof(lpszBuf));
		if(!ucff.ReadInIString(strApp, strKey, m_strFilePath, lpszBuf, sizeof(lpszBuf)))
			break;

		ucff.INI_GetInfoOfString(lpszBuf, &nModelNumber);



		strKey = _T("Model Name");

		ZeroMemory(lpszBuf, sizeof(lpszBuf));
		if(!ucff.ReadInIString(strApp, strKey, m_strFilePath, lpszBuf, sizeof(lpszBuf)))
			break;


		if(!CModelManager::OpenModelInfo(nModelNumber))
			break;
		

		bReturn = true;

	}
	while(false);
	return bReturn;
}

