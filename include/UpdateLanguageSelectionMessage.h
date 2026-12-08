#pragma once
#include "Messages/Message.h"
namespace Messages { struct ClassInfo; }
class UpdateLanguageSelectionMessage : public Messages::Message
{
  public:
    UpdateLanguageSelectionMessage() : Messages::Message()
    {
        languageIndex = 0;
    }
    UpdateLanguageSelectionMessage(const UpdateLanguageSelectionMessage &other) : Messages::Message(other)
    {
        languageIndex = other.languageIndex;
    }
    virtual Messages::ClassInfo *GetType() const;
    virtual Messages::Message *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *stream);
    virtual ECBase::ECString *GetName();
    void *GetType2();
    static Messages::Message *Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
    int languageIndex;
};
