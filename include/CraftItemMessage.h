#pragma once
#include "Messages/Message.h"
namespace Messages { struct ClassInfo; }

class CraftItemMessage : public Messages::Message
{
  public:
    CraftItemMessage() : Messages::Message()
    {
        recipeId = 0;
        objectId = 0;
    }
    CraftItemMessage(const CraftItemMessage &other) : Messages::Message(other)
    {
        recipeId = other.recipeId;
        objectId = other.objectId;
    }
    static Messages::Message *Create();
    virtual ECBase::ECString *GetName();
    virtual Messages::ClassInfo *GetType() const;
    virtual Messages::Message *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *stream);
    DAO_DECLARE_CLASS_INFO_FORCED(Messages::Message::StaticClassInfo())
    int recipeId;
    unsigned int objectId;
};
