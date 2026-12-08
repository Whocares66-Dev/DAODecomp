#pragma once
#include "ECBase/ECString.h"
#include "Messages/Message.h"
#include <xstring>
namespace Messages { struct ClassInfo; }
class ErrorResultMessage : public Messages::Message
{
  public:
    ErrorResultMessage();
    ErrorResultMessage(const ErrorResultMessage &other);
    virtual ECBase::ECString *GetName();
    virtual Messages::ClassInfo *GetType() const;
    virtual Messages::Message *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *stream);
    static Messages::Message *Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
    int errorCode;
    ECBase::ECString text;
};
