#pragma once
#include "Messages/Message.h"
namespace Messages { struct ClassInfo; }

namespace GUI
{
class ForceInventoryRefreshMessage : public Messages::Message
{
  public:
    ForceInventoryRefreshMessage() : Messages::Message()
    {
    }
    virtual Messages::ClassInfo *GetType() const
    {
        return StaticClassInfo();
    }
    virtual Messages::Message *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *stream);
    virtual ECBase::ECString *GetName();
    DAO_DECLARE_CLASS_INFO_FORCED(Messages::Message::StaticClassInfo())
    static Messages::Message *Create();
};
} // namespace GUI
