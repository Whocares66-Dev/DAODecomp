#pragma once
#include "GUI/GUIMessage.h"
#include <windows.h>
#include "VC8StringOperations.h"
namespace GUI {
class PrintToConsoleMessage : public GUIMessage {
public:
    PrintToConsoleMessage(const std::wstring& text, int kind, float seconds);
    PrintToConsoleMessage(const PrintToConsoleMessage& other);
    virtual void* GetType();
    virtual void* Clone();
    virtual void InitType();
    virtual ~PrintToConsoleMessage();
    virtual void Read(void* ar);
    static void* Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType { static unsigned int s_guard; };
    std::wstring text;
    int kind;
    float seconds;
};
}
