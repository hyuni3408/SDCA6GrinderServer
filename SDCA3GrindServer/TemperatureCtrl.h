#pragma once
class CTemperatureCtrl :public CDeviceRS232C
{

public:
	CTemperatureCtrl();
	CTemperatureCtrl(const CTemperatureCtrl&) {};
	virtual ~CTemperatureCtrl();

	enum eRS232Error
	{
		eRS232Error_Unconnected,
		eRS232CError_IsInitialized,
	};

	enum eStrobe
	{
		eStrobe_default =	1234,	// 개별
		eStrobe_signal13 =	1133,	// [1 => 1,2], [3 => 3,4]
		eStrobe_signal134 = 1134,	// [1 => 1,2], [3 => 3], [4 => 4]
		eStrobe_signal4 =	1114,	// [1 => 1.2.3], [4 => 4]
		eStrobe_signal1	=	1111,	// [1 => 1,2,3,4]
	};

	typedef struct sPageData
	{
		int nLightValue[4] = { 0, };
		int nOntime[4] = { 0, };
	}PageData, *pPageData;


private:
	CCriticalSection m_csSendpacket;
	bool SendData(CPacket &packet);

	PageData sData = { 0, };

public:
	bool InitDeviceTemperature();
	bool TerminateDviceTemperature();

	bool UseRTS_DTR();
	bool RequestCurrentTemperature();


	// 오류 처리
	void ErrorProcess(eRS232Error error);
};

