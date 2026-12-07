#pragma once
#include "Messages/Message.h"
#include "VC8StringOperations.h"
#include "ECBase/ECString.h"
class AddInDetailsMessage : public Messages::Message
{
  public:
    AddInDetailsMessage();
    AddInDetailsMessage(const AddInDetailsMessage &other);
    virtual void *GetName();
    virtual void *GetType() const;
    virtual void *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *stream);

    ECBase::ECString name;
    static Messages::ClassInfo s_classInfo;
    static void *Create();
    struct GetType
    {
        static unsigned int s_guard;
    };
};
