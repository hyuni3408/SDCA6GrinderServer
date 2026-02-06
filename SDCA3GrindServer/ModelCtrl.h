#pragma once


class CModelCtrl 
{

public:
	CModelCtrl();
	virtual ~CModelCtrl();



public:
	
	CModelInfo * GetOpenedModelInfo();

	bool SaveLastModel();
	bool OpenLastModel();

	bool SaveModelParam(SModelModelParam sParam);
	bool GetModelParam(SModelModelParam &sParam);

};

