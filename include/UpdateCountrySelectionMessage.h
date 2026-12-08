#pragma once
#include "Messages/Message.h"
namespace Messages { struct ClassInfo; }
class UpdateCountrySelectionMessage : public Messages::Message
{
  public:
    UpdateCountrySelectionMessage() : Messages::Message()
    {
        countryIndex = 0;
    }
    UpdateCountrySelectionMessage(const UpdateCountrySelectionMessage &other) : Messages::Message(other)
    {
        countryIndex = other.countryIndex;
    }
    virtual ECBase::ECString *GetName();
    virtual Messages::ClassInfo *GetType() const;
    virtual Messages::Message *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *stream);
    static Messages::Message *Create();
    static Messages::ClassInfo s_classInfo;
    int countryIndex;
    struct GetType
    {
        static unsigned int s_guard;
    };
};
