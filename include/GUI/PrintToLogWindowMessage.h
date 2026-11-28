#pragma once
#include "GUI/GUIMessage.h"
#include <xstring>
namespace GUI
{
class PrintToLogWindowMessage : public GUIMessage
{
  public:
    PrintToLogWindowMessage(const std::wstring &text, const std::wstring &logType, bool flag);
    PrintToLogWindowMessage(const PrintToLogWindowMessage &other);
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    virtual ~PrintToLogWindowMessage();
    virtual void Read(void *archive);
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
    static void *Create();
    std::wstring text4;
    std::wstring text20;
    bool unk3C;
};
} // namespace GUI
