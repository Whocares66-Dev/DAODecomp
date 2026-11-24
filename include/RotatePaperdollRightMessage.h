#pragma once
#include "Messages/Message.h"


class RotatePaperdollRightMessage : public Messages::Message {
public:
    RotatePaperdollRightMessage() : Messages::Message() { unk4 = 0.0f; }
    virtual void * GetType();
    virtual void* Clone();
    virtual void InitType();
    virtual void Read(void* stream);
    virtual void * GetName();
    static void * Create();
    float unk4;
};
