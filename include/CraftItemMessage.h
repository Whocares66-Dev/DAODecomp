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
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
    int recipeId;
    unsigned int objectId;
};
