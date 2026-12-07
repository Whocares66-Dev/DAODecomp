#pragma once
#include <new>
#include "Messages/Message.h"
namespace Messages { struct ClassInfo; }
class GUICanDeleteSSMessage : public Messages::Message
{
  public:
    GUICanDeleteSSMessage() : Messages::Message()
    {
        flag4 = 0;
    }
    GUICanDeleteSSMessage(const GUICanDeleteSSMessage &other) : Messages::Message(other)
    {
        flag4 = other.flag4;
    }
    static void *Create();
    virtual void *GetName();
    virtual Messages::ClassInfo *GetType() const;
    virtual void *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *stream);
    unsigned char flag4;
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
};
