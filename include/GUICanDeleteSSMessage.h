#pragma once
#include <new>
#include "Messages/Message.h"
namespace Messages
{
struct ClassInfo;
}
class GUICanDeleteSSMessage : public Messages::Message
{
  public:
    GUICanDeleteSSMessage() : Messages::Message()
    {
        confirmed = 0;
    }
    GUICanDeleteSSMessage(const GUICanDeleteSSMessage &other) : Messages::Message(other)
    {
        confirmed = other.confirmed;
    }
    static Messages::Message *Create();
    virtual ECBase::ECString *GetName();
    virtual Messages::ClassInfo *GetType() const;
    virtual Messages::Message *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *stream);
    bool confirmed;
    DAO_DECLARE_CLASS_INFO_FORCED(Messages::Message::StaticClassInfo())
};
