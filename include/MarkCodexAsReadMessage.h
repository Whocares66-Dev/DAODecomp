#pragma once
#include "Messages/GameMessage.h"
#include "VC8StringOperations.h"
class MarkCodexAsReadMessage : public Messages::GameMessage
{
  public:
    MarkCodexAsReadMessage();
    MarkCodexAsReadMessage(const MarkCodexAsReadMessage &other);
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    virtual void vf0C();
    virtual ~MarkCodexAsReadMessage()
    {
    }
    virtual void Read(void *stream);
    virtual void *GetName();
    virtual void vf1C(int, int);
    virtual void vf20(int, int, int, int);
    virtual void vf24(int, int);
    virtual void vf28(int);
    std::wstring name;
    static void *Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
};
