#include <windows.h>

namespace std {
class wstring {
public:
    wchar_t pad[14];
    wstring();
    ~wstring();
};
}

class LocString {
public:
    int unk0;
    int unk4;
    std::wstring text;
    int unk24;
    LocString(unsigned int stringId);
    void* GetText();
};

class CVirtualMachine {
public:
    int StackPopInteger(int* value);
    int StackPushString(std::wstring* s);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int GETSTRINGBYSTRID(int, int);
};

// FUNCTION: 0x00650680
int ScriptCommand::GETSTRINGBYSTRID(int, int)
{
    int id = 0;
    if (g_pVirtualMachine->StackPopInteger(&id) == 0)
        return -639;
    LocString s(id);
    void* text = s.GetText();
    if (g_pVirtualMachine->StackPushString((std::wstring*)text) == 0)
        return -638;
    return 0;
}
