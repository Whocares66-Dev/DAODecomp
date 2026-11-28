#pragma once
#include "Floaty.h"
#include <xmmintrin.h>

class MessageFloaty : public Floaty
{
  public:
    MessageFloaty();
    virtual void Init(bool announce, void *obj, unsigned int id);
    virtual bool IsKind(int kind);
    virtual bool HasStyle(int style);
    virtual void SetMessage();
    void SetMessage(std::wstring *text, int style, unsigned int colour, float duration);
    int unk4C;
    union {
        int unk50;
        int style50;
    };

    __forceinline float &GetDuration()
    {
        return unk1C;
    }
    __forceinline void SetDuration(float value)
    {
        unk1C = value;
    }
    __declspec(property(get = GetDuration, put = SetDuration)) float duration;
    __forceinline void *&GetTarget()
    {
        return unk10;
    }
    __declspec(property(get = GetTarget)) void *target;
    __forceinline int &GetMessageId()
    {
        return reinterpret_cast<int &>(unk14);
    }
    __declspec(property(get = GetMessageId)) int messageId;
    __forceinline void SetFlag22(unsigned char value)
    {
        reinterpret_cast<unsigned char &>(unk22) = value;
    }
    __forceinline unsigned char &GetFlag22()
    {
        return reinterpret_cast<unsigned char &>(unk22);
    }
    __declspec(property(get = GetFlag22, put = SetFlag22)) unsigned char flag22;
    __forceinline float &GetHeight()
    {
        return Floaty::unk30.z;
    }
    __forceinline void SetHeight(float value)
    {
        Floaty::unk30.z = value;
    }
    __declspec(property(get = GetHeight, put = SetHeight)) float unk38;
    __forceinline float *GetPosition()
    {
        return &Floaty::unk30.x;
    }
    __declspec(property(get = GetPosition)) float *unk30;
};
