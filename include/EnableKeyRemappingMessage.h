#pragma once
#include "Messages/GameMessage.h"

#include <xstring>


class EnableKeyRemappingMessage : public Messages::GameMessage {
public:
    EnableKeyRemappingMessage();
    EnableKeyRemappingMessage(const EnableKeyRemappingMessage& other);
    virtual void* GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void* GetType();
    virtual void* Clone();
    virtual void InitType();
    virtual ~EnableKeyRemappingMessage();
    virtual void Read(void* stream);
    static Messages::ClassInfo s_classInfo;
    std::wstring name;
    int unk20;
    static void* Create();
    struct GetType {
        static unsigned int s_guard;
    };
};
