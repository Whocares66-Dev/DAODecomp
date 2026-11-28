#pragma once
#include "GUI/GUIMessage.h"
#include "ECBase/ECString.h"
#include <windows.h>

namespace GUI
{
class PrintToConsoleMessage : public GUIMessage
{
  public:
    PrintToConsoleMessage(const ECBase::ECString &text, int kind, float seconds);
    PrintToConsoleMessage(const PrintToConsoleMessage &other);
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    virtual ~PrintToConsoleMessage()
    {
    }
    virtual void Read(void *ar);
    static void *Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
    ECBase::ECString text;
    int kind;
    float seconds;
};
} // namespace GUI
