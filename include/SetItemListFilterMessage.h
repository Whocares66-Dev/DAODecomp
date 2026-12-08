#pragma once
#include "Messages/Message.h"
namespace Messages { struct ClassInfo; }
class SetItemListFilterMessage : public Messages::Message
{
  public:
    struct GetType
    {
        static unsigned int s_guard;
    };
    typedef struct GetType GetTypeGuard;
    virtual Messages::ClassInfo *GetType() const;
    virtual Messages::Message *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *stream);
    virtual ECBase::ECString *GetName();
    SetItemListFilterMessage() : Messages::Message()
    {
        filterKey = 0;
    }
    SetItemListFilterMessage(const SetItemListFilterMessage &other) : Messages::Message(other)
    {
        filterKey = other.filterKey;
    }
    static Messages::Message *Create();
    static Messages::ClassInfo s_classInfo;
    unsigned int filterKey;
};
