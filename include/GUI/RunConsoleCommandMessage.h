#pragma once
#include "ECBase/ECString.h"
#include "GUI/GUIMessage.h"
#include "VC8StringOperations.h"
namespace Messages { struct ClassInfo; }
namespace GUI
{
class RunConsoleCommandMessage : public GUIMessage
{
  public:
    RunConsoleCommandMessage();
    RunConsoleCommandMessage(const RunConsoleCommandMessage &other);
    virtual Messages::ClassInfo *GetType() const;
    virtual Messages::Message *Clone();
    virtual void InitType();
    virtual ~RunConsoleCommandMessage();
    virtual void Read(Messages::DataStream *ar);
    static Messages::Message *Create();
    ECBase::ECString text;
    DAO_DECLARE_CLASS_INFO_FORCED(GUI::GUIMessage::StaticClassInfo())
};
} // namespace GUI
