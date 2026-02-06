#pragma once
class CLightHandler :
	public Ravid::Framework::CEventHandlerBase
{
public:
	CLightHandler();
	virtual ~CLightHandler();


	virtual void OnReceivingPacket(_In_ CPacket* pPacket, _In_ Device::CDeviceBase* pDevice);
};

