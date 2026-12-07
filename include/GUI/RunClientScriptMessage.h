#pragma once
#include "ECBase/ECString.h"
#include "GUI/GUIMessage.h"
#include "VC8StringOperations.h"
namespace GUI
{
class RunClientScriptMessage : public GUIMessage
{
  public:
    RunClientScriptMessage();
    RunClientScriptMessage(const RunClientScriptMessage &other);
    virtual void *GetType() const;
    struct GetType
    {
        static unsigned int s_guard;
    };
    virtual void *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *stream);
    static void *Create();
    static Messages::ClassInfo s_classInfo;
    ECBase::ECString name;
};
} // namespace GUI
