#pragma once
#include "Messages/Message.h"
#include "VC8StringOperations.h"
#include "ECBase/ECString.h"
namespace Messages { struct ClassInfo; }
class AddInDetailsMessage : public Messages::Message
{
  public:
    AddInDetailsMessage();
    AddInDetailsMessage(const AddInDetailsMessage &other);
    virtual ECBase::ECString *GetName();
    virtual Messages::ClassInfo *GetType() const;
    virtual Messages::Message *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *stream);

    ECBase::ECString name;
    DAO_DECLARE_CLASS_INFO_FORCED(Messages::Message::StaticClassInfo())
    static Messages::Message *Create();
};
