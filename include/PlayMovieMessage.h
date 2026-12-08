#pragma once
#include "Messages/Message.h"
#include "ECBase/ECString.h"
namespace Messages { struct ClassInfo; }

class PlayMovieMessage : public Messages::Message
{
  public:
    PlayMovieMessage(const ECBase::ECString &text);
    PlayMovieMessage(const PlayMovieMessage &other);
    virtual ECBase::ECString *GetName();
    virtual Messages::ClassInfo *GetType() const;
    virtual Messages::Message *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *stream);
    DAO_DECLARE_CLASS_INFO_FORCED(Messages::Message::StaticClassInfo())
    ECBase::ECString movieName;
};
