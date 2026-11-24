#include <windows.h>
#include "ECBase/ECString.h"

// Use the shared string declaration with the narrow-string constructor.
namespace InputModesStd { using std::pair; }
#define std InputModesStd
#include "InputModes.h"
#undef std
#include "StdWString.h"

class GuiFSCommand {
public:
    static void BlockGameStatesByDefault(int unused, const char* text);
};

// FUNCTION: 0x0051C120
void GuiFSCommand::BlockGameStatesByDefault(int unused, const char* text)
{
    ECBase::ECString local(text);
    // The caller pushes Group's argument before calling Get.
    typedef void* (__stdcall *GetWithPendingName)(const ECBase::ECString&);
    typedef unsigned char* (InputModes::*GroupResult)();
    InputModes* modes = static_cast<InputModes*>(
        reinterpret_cast<GetWithPendingName>(&InputModes::Get)(local));
    (modes->*reinterpret_cast<GroupResult>(&InputModes::Group))()[1] = 1;
}
