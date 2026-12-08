#pragma once
#include "Messages/Message.h"
namespace Messages { struct ClassInfo; }

class UpdatePaperDollFromSeededCharacterMessage : public Messages::Message
{
  public:
    UpdatePaperDollFromSeededCharacterMessage() : Messages::Message()
    {
        characterIndex = 0;
    }
    UpdatePaperDollFromSeededCharacterMessage(const UpdatePaperDollFromSeededCharacterMessage &other)
        : Messages::Message(other)
    {
        characterIndex = other.characterIndex;
    }
    virtual ECBase::ECString *GetName();
    virtual Messages::ClassInfo *GetType() const;
    virtual Messages::Message *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *stream);
    static Messages::ClassInfo s_classInfo;
    static Messages::Message *Create();
    struct GetType
    {
        static unsigned int s_guard;
    };
    unsigned int characterIndex;
};
