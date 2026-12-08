#pragma once
#include "Messages/GameMessage.h"
namespace Messages { struct ClassInfo; }
class ShowAllGuiLabelsMessage : public Messages::GameMessage
{
  public:
    ShowAllGuiLabelsMessage()
    {
        showLabels = 0;
    }
    static Messages::Message *Create();
    virtual Messages::ClassInfo *GetType() const;
    virtual Messages::Message *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *stream);
    virtual ECBase::ECString *GetName();
    virtual void vf1C(int, int);
    virtual void vf20(int, int, int, int);
    virtual void vf24(int, int);
    virtual void vf28(int);
    int showLabels;
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
};
