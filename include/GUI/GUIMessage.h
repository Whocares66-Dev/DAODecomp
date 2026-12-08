#pragma once
#include "Messages/Message.h"

namespace GUI
{

// Base of the GUI system's text messages (PrintToLog, PrintToLogWindow,
// PrintToConsole, RunConsoleCommand, RunClientScript, RunScript). From the exe:
// typeinfo 0x00BF6E5C, no vftable of its own (the derived constructors call
// Message's and store only their own table), class info 0x00BF6EA8 whose parent
// is Message's, linked once by its StaticClassInfo(), which each derived
// GetType/InitType expands.
class __declspec(novtable) GUIMessage : public Messages::Message
{
  public:
    GUIMessage()
    {
    }
    GUIMessage(const GUIMessage &other) : Messages::Message(other)
    {
    }
    DAO_DECLARE_CLASS_INFO_FORCED(Messages::Message::StaticClassInfo()) // s_classInfo 0x00BF6EA8
};

} // namespace GUI
