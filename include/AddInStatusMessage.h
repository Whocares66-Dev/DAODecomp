#pragma once
#include "ECBase/ECString.h"
#include "Messages/Message.h"
#include "VC8StringOperations.h"
namespace Messages { struct ClassInfo; }
class AddInStatusMessage : public Messages::Message
{
  public:
    struct GetType
    {
        static unsigned int s_guard;
    };
    AddInStatusMessage();
    AddInStatusMessage(const AddInStatusMessage &other);
    virtual Messages::ClassInfo *GetType() const;
    virtual Messages::Message *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *stream);
    virtual ECBase::ECString *GetName();
    ECBase::ECString name;
    static Messages::Message *Create();
    static Messages::ClassInfo s_classInfo;
};
