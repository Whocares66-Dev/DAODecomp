#pragma once
#include "Messages/Message.h"
#include "VC8StringOperations.h"
#include "ECBase/ECString.h"
namespace Messages { struct ClassInfo; }
namespace GUI
{
// vftable 0x00AF6940 (slots 0-5); slot 5 is GoToCodexMessage::Read 0x006092D0,
// folded.
class SetCursorMessage : public Messages::Message
{
  public:
    SetCursorMessage();
    SetCursorMessage(const SetCursorMessage &other);
    virtual Messages::ClassInfo *GetType() const;
    virtual Messages::Message *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *stream);
    ECBase::ECString text; // +0x04
    static Messages::Message *Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
};
} // namespace GUI
