#pragma once
#include "ECBase/ECString.h"
#include "Messages/Message.h"
#include "VC8StringOperations.h"
namespace Messages { struct ClassInfo; }
class ShowItemExamineMessage : public Messages::Message
{
  public:
    ShowItemExamineMessage();
    ShowItemExamineMessage(const ShowItemExamineMessage &other);
    virtual Messages::ClassInfo *GetType() const;
    virtual Messages::Message *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *stream);
    virtual ECBase::ECString *GetName();
    static Messages::Message *Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
    ECBase::ECString name;
    bool flag20;
    bool flag21;
};
