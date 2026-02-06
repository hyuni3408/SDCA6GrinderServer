#pragma once
class CInspector_Crack
{
public:
	CInspector_Crack();
	virtual ~CInspector_Crack();


	bool InspectCrack(Ravid::Algorithms::CRavidImage * pImgInfo, int nChannel, SInspectData& sData);

protected:

	CCriticalSection m_csCcut;


private:


};				
