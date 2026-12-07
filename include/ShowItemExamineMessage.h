#pragma once
#include "ECBase/ECString.h"
#include "Messages/Message.h"
#include "VC8StringOperations.h"
class ShowItemExamineMessage : public Messages::Message
{
  public:
    ShowItemExamineMessage();
    ShowItemExamineMessage(const ShowItemExamineMessage &other);
    virtual void *GetType() const;
    virtual void *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *stream);
    virtual void *GetName();
    static void *Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
    ECBase::ECString name;
    bool flag20;
    bool flag21;
};
