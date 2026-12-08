#pragma once

#include "Messages/GameMessage.h"
namespace Messages { struct ClassInfo; }

class GUICursorMiddleButtonDblClickMessage : public Messages::GameMessage
{
  public:
    GUICursorMiddleButtonDblClickMessage()
    {
    }
    virtual Messages::ClassInfo *GetType() const;
    virtual Messages::Message *Clone();
    virtual void InitType();
    virtual ECBase::ECString *GetName();
    virtual void vf1C(int, int);
    virtual void vf20(int, int, int, int);
    virtual void vf24(int, int);
    virtual void vf28(int);
    static Messages::Message *Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
};
