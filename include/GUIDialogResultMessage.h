#pragma once
#include "ECBase/ECString.h"
#include "Messages/Message.h"
#include <xstring>
class GUIDialogResultMessage : public Messages::Message
{
  public:
    GUIDialogResultMessage();
    GUIDialogResultMessage(const GUIDialogResultMessage &other);
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
    virtual ECBase::ECString *GetName();
    virtual Messages::ClassInfo *GetType() const;
    virtual Messages::Message *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *stream);
    static Messages::Message *Create();
    int result;
    ECBase::ECString text;
};
