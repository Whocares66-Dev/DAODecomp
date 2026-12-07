#pragma once
#include "ECBase/ECString.h"
#include "GUI/GUIMessage.h"
#include "VC8StringOperations.h"
namespace GUI
{
class RunScriptMessage : public GUIMessage
{
  public:
    RunScriptMessage();
    RunScriptMessage(const RunScriptMessage &other);
    virtual void *GetType() const;
    virtual void *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *stream);
    static void *Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
    ECBase::ECString scriptText;
};
} // namespace GUI
