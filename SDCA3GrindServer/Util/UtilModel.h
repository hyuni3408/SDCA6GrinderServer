#pragma once

using namespace Ravid::Framework;

class CUtilModel
{
public:
	CUtilModel();
	virtual ~CUtilModel();

	CModelInfo*		GetOpenedModelInfo();
	int				GetOpenedModelNumber();
	CString			GetOpenedModelName();

	bool			SaveLastModel(int nModel);
	bool			OpenLastModel();


protected:
	CString			m_strFilePath;
};

