#pragma once
#include "Messages/GameMessage.h"
#include "VC8StringOperations.h"
class SetActiveQuestMessage : public Messages::GameMessage
{
  public:
    SetActiveQuestMessage();
    SetActiveQuestMessage(const SetActiveQuestMessage &other);
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    virtual void vf0C();
    virtual ~SetActiveQuestMessage()
    {
    }
    virtual void Read(void *);
    virtual void *GetName();
    virtual void vf1C(int, int);
    virtual void vf20(int, int, int, int);
    virtual void vf24(int, int);
    virtual void vf28(int);
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
    static void *Create();
    std::wstring name;
};
