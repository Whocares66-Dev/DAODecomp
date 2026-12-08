#pragma once
#include "Messages/Message.h"
#include "ECBase/ECString.h"
namespace Messages { struct ClassInfo; }
class StopMovieMessage : public Messages::Message
{
  public:
    StopMovieMessage(const ECBase::ECString &source);
    StopMovieMessage(const StopMovieMessage &source);
    virtual ECBase::ECString *GetName();
    virtual Messages::ClassInfo *GetType() const;
    virtual Messages::Message *Clone();
    virtual void InitType();

    virtual void Read(Messages::DataStream *stream);
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
    ECBase::ECString text;
};
