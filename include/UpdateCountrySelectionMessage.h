#pragma once
#include "Messages/Message.h"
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
    virtual void *GetName();
    virtual void *GetType() const;
    virtual void *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *stream);
    static void *Create();
    static Messages::ClassInfo s_classInfo;
    int countryIndex;
    struct GetType
    {
        static unsigned int s_guard;
    };
};
