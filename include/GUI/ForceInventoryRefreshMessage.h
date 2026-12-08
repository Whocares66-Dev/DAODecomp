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
    virtual Messages::ClassInfo *GetType() const;
    virtual Messages::Message *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *stream);
    virtual ECBase::ECString *GetName();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
    static Messages::Message *Create();
};
} // namespace GUI
