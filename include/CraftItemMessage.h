#pragma once
#include "Messages/Message.h"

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
    static void *Create();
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
    unsigned int recipeId;
    unsigned int objectId;
};
