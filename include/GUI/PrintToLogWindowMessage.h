#pragma once
#include "ECBase/ECString.h"
#include "GUI/GUIMessage.h"
#include <xstring>
namespace Messages { struct ClassInfo; }
namespace GUI
{
class PrintToLogWindowMessage : public GUIMessage
{
  public:
    PrintToLogWindowMessage(const ECBase::ECString &text, const ECBase::ECString &logType, bool flag);
    PrintToLogWindowMessage(const PrintToLogWindowMessage &other);
    virtual Messages::ClassInfo *GetType() const;
    virtual Messages::Message *Clone();
    virtual void InitType();
    virtual ~PrintToLogWindowMessage();
    virtual void Read(Messages::DataStream *archive);
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
    static Messages::Message *Create();
    ECBase::ECString text4;
    ECBase::ECString text20;
    bool flag;
};
} // namespace GUI
