#pragma once
#include "GUI/GUIMessage.h"
#include "VC8StringOperations.h"
namespace GUI
{
class RunClientScriptMessage : public GUIMessage
{
  public:
    RunClientScriptMessage();
    RunClientScriptMessage(const RunClientScriptMessage &other);
    virtual void *GetType();
    struct GetType
    {
        static unsigned int s_guard;
    };
    virtual void *Clone();
    virtual void InitType();
    virtual ~RunClientScriptMessage()
    {
    }
    virtual void Read(void *stream);
    static void *Create();
    static Messages::ClassInfo s_classInfo;
    std::wstring name;
};
} // namespace GUI
