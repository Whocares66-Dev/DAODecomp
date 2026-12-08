#pragma once
#include "ECBase/ECString.h"
#include "GUI/GUIMessage.h"
#include <windows.h>
#include "VC8StringOperations.h"
namespace Messages { struct ClassInfo; }
namespace GUI
{
class PrintToLogMessage : public GUIMessage
{
  public:
    PrintToLogMessage(const ECBase::ECString &text, short level);
    PrintToLogMessage(const PrintToLogMessage &other);
    virtual Messages::ClassInfo *GetType() const;
    virtual Messages::Message *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *ar);
    static Messages::Message *Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
    ECBase::ECString PrintToLogMessage_data;
    short level;
};
} // namespace GUI
