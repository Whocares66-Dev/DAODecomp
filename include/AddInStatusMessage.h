#pragma once
#include "ECBase/ECString.h"
#include "Messages/Message.h"
#include "VC8StringOperations.h"
class AddInStatusMessage : public Messages::Message
{
  public:
    struct GetType
    {
        static unsigned int s_guard;
    };
    AddInStatusMessage();
    AddInStatusMessage(const AddInStatusMessage &other);
    virtual void *GetType() const;
    virtual void *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *stream);
    virtual void *GetName();
    ECBase::ECString name;
    static void *Create();
    static Messages::ClassInfo s_classInfo;
};
