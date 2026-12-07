#pragma once
#include "Messages/Message.h"
#include "ECBase/ECString.h"
namespace Messages { struct ClassInfo; }

class PlayMovieMessage : public Messages::Message
{
  public:
    PlayMovieMessage(const ECBase::ECString &text);
    PlayMovieMessage(const PlayMovieMessage &other);
    virtual void *GetName();
    virtual Messages::ClassInfo *GetType() const;
    virtual void *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *stream);
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
    ECBase::ECString movieName;
};
