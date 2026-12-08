#pragma once
#include "ECBase/ECString.h"
#include "GUI/GUIMessage.h"
#include "VC8StringOperations.h"
namespace Messages { struct ClassInfo; }
namespace GUI
{
class RunClientScriptMessage : public GUIMessage
{
  public:
    RunClientScriptMessage();
    RunClientScriptMessage(const RunClientScriptMessage &other);
    virtual Messages::ClassInfo *GetType() const;
    struct GetType
    {
        static unsigned int s_guard;
    };
    virtual Messages::Message *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *stream);
    static Messages::Message *Create();
    static Messages::ClassInfo s_classInfo;
    ECBase::ECString name;
};
} // namespace GUI
