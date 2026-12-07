#pragma once
#include "ECBase/ECString.h"
#include "Messages/Message.h"
#include <xstring>
class ErrorResultMessage : public Messages::Message
{
  public:
    ErrorResultMessage();
    ErrorResultMessage(const ErrorResultMessage &other);
    virtual void *GetName();
    virtual void *GetType() const;
    virtual void *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *stream);
    static void *Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
    int errorCode;
    ECBase::ECString text;
};
