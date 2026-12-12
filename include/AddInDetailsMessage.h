#pragma once
#include "Messages/Message.h"
#include "ECBase/ECString.h"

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
