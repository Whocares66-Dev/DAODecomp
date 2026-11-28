#pragma once
#include "GUI/GUIMessage.h"
#include <windows.h>
#include "VC8StringOperations.h"
namespace GUI
{
class PrintToLogMessage : public GUIMessage
{
  public:
    PrintToLogMessage(const std::wstring &text, short level);
    PrintToLogMessage(const PrintToLogMessage &other);
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    virtual ~PrintToLogMessage()
    {
    }
    virtual void Read(void *ar);
    static void *Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
    std::wstring PrintToLogMessage_data;
    short level;
};
} // namespace GUI
