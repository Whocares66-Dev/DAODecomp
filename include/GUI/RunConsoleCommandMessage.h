#pragma once
#include "GUI/GUIMessage.h"
#include "VC8StringOperations.h"
namespace GUI
{
class RunConsoleCommandMessage : public GUIMessage
{
  public:
    RunConsoleCommandMessage();
    RunConsoleCommandMessage(const RunConsoleCommandMessage &other);
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    virtual ~RunConsoleCommandMessage();
    virtual void Read(void *ar);
    static void *Create();
    std::wstring text;
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
};
} // namespace GUI
