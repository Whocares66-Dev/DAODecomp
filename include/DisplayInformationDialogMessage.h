#pragma once
#include "Messages/Message.h"
#include <new>
namespace Messages { struct ClassInfo; }
class DisplayInformationDialogMessage : public Messages::Message
{
  public:
    DisplayInformationDialogMessage() : Messages::Message()
    {
        dialogId = 0;
    }
    virtual Messages::ClassInfo *GetType() const;
    virtual Messages::Message *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *stream);
    virtual ECBase::ECString *GetName();
    DAO_DECLARE_CLASS_INFO_FORCED(Messages::Message::StaticClassInfo())
    static Messages::Message *Create();
    int dialogId;
};
