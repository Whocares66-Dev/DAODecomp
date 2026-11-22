#include <windows.h>

// Use the shared string declaration with the narrow-string constructor.
#define std InputModesStd
#include "InputModes.h"
#undef std
#define STDWSTRING_GS_BUFFER
#include "StdWString.h"

class GuiFSCommand {
public:
    static void BlockGameStatesByDefault(int unused, const char* text);
};

// FUNCTION: 0x0051C120
void GuiFSCommand::BlockGameStatesByDefault(int unused, const char* text)
{
    std::wstring local(text);
    // The caller pushes Group's argument before calling Get.
    typedef void* (__stdcall *GetWithPendingName)(const std::wstring&);
    typedef unsigned char* (InputModes::*GroupResult)();
    InputModes* modes = static_cast<InputModes*>(
        reinterpret_cast<GetWithPendingName>(&InputModes::Get)(local));
    (modes->*reinterpret_cast<GroupResult>(&InputModes::Group))()[1] = 1;
}
