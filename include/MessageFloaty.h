#pragma once
#include "Floaty.h"
#include <xmmintrin.h>

class CCObject;
namespace ECBase
{
class ECString;
}

class MessageFloaty : public Floaty
{
  public:
    MessageFloaty();
    virtual void Init(bool announce, void *obj, unsigned int id);
    virtual bool IsKind(int kind);
    virtual bool HasStyle(int style);
    virtual void SetMessage();
    void SetMessage(ECBase::ECString *text, int style, unsigned int colour, float duration);
    int unk4C;
    int messageStyle;

    __forceinline float &GetDuration()
    {
        return secondsRemaining;
    }
    __forceinline void SetDuration(float value)
    {
        secondsRemaining = value;
    }
    __declspec(property(get = GetDuration, put = SetDuration)) float duration;
    __forceinline CCObject *GetTarget()
    {
        return static_cast<CCObject *>(targetObject);
    }
    __declspec(property(get = GetTarget)) CCObject *target;
    __forceinline int &GetMessageId()
    {
        return reinterpret_cast<int &>(floatyId);
    }
    __declspec(property(get = GetMessageId)) int messageId;
    __forceinline void SetUseFixedPosition(bool value)
    {
        useFixedWorldPosition = value;
    }
    __forceinline bool GetUseFixedPosition()
    {
        return useFixedWorldPosition;
    }
    __declspec(property(get = GetUseFixedPosition, put = SetUseFixedPosition)) bool useFixedPosition;
    __forceinline float &GetFixedPositionZ()
    {
        return Floaty::fixedWorldPosition.z;
    }
    __forceinline void SetFixedPositionZ(float value)
    {
        Floaty::fixedWorldPosition.z = value;
    }
    __declspec(property(get = GetFixedPositionZ, put = SetFixedPositionZ)) float fixedPositionZ;
    __forceinline float *GetFixedPosition()
    {
        return &Floaty::fixedWorldPosition.x;
    }
    __declspec(property(get = GetFixedPosition)) float *fixedPosition;
};
