#pragma once
#include "Messages/Message.h"

namespace GUI
{

// Base of the GUI system's text messages (PrintToLog, PrintToLogWindow,
// PrintToConsole, RunConsoleCommand, RunClientScript, RunScript). From the exe:
// typeinfo 0x00BF6E5C, no vftable of its own (the derived constructors call
// Message's and store only their own table), class info 0x00BF6EA8 whose parent
// is Message's, linked once under GetType::s_guard by each derived
// GetType/InitType.
class __declspec(novtable) GUIMessage : public Messages::Message
{
  public:
    GUIMessage()
    {
    }
    GUIMessage(const GUIMessage &other) : Messages::Message(other)
    {
    }
    static Messages::ClassInfo s_classInfo; // 0x00BF6EA8
    struct GetType
    {
        static unsigned int s_guard;
    };
};

} // namespace GUI
