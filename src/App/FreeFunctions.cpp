#include <windows.h>
#include "ECBase/ECString.h" // verified class header (tools/adopt.py)

// FUNCTION: 0x004796B0
bool __stdcall OpenWebPage(ECBase::ECString url)
{
    if (url.Find(L"http", 0) >= 0)
    {
        const wchar_t *file = url.c_str();
        if ((unsigned)ShellExecuteW(0, L"open", file, 0, 0, 5) > 0x20)
        {
            return true;
        }
        else
        {
            return false;
        }
    }
    return false;
}
