#pragma once
#include "Messages/Message.h"
#include "ECBase/ECString.h"
class StopMovieMessage : public Messages::Message
{
  public:
    StopMovieMessage(const ECBase::ECString &source);
    StopMovieMessage(const StopMovieMessage &source);
    virtual void *GetName();
    virtual void *GetType() const;
    virtual void *Clone();
    virtual void InitType();

    virtual void Read(Messages::DataStream *stream);
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
    ECBase::ECString text;
};
