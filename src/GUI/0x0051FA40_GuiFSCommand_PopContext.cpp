// Supply the narrow-string constructor used by both GUI context commands.
#define cap cap; wstring(const char*)
#include "InputModes.h"  // verified class header (tools/adopt.py)
#undef cap
namespace std {
template <class T>
class vector {
public:
    T* back();
    int pad[4];
};
}

class Core {
public:
    int VectorIndexOf(std::wstring* name);
};

class GuiFSCommand {
public:
    static void PopContext(int unused, const char* text);
    void EraseVectorRange(unsigned int index, int count);
};

extern std::vector<std::wstring> g_guiContextStack;
extern std::wstring* DAT_00c315c0;
extern std::wstring* DAT_00c315c4;

#pragma strict_gs_check(on)
// FUNCTION: 0x0051FA40
void GuiFSCommand::PopContext(int unused, const char* text)
{
    std::wstring name(text);
    int index;
    {
        std::wstring key(text);
        index = ((Core*)&g_guiContextStack)->VectorIndexOf(&key);
    }
    if (index >= 0) {
        int count = (DAT_00c315c0 == 0) ? 0 : (DAT_00c315c4 - DAT_00c315c0);
        ((GuiFSCommand*)&g_guiContextStack)->EraseVectorRange(index, count - index);
        if (DAT_00c315c0 == 0 ||
            (DAT_00c315c4 - DAT_00c315c0) == 0) {
            char flag[4];
            *(int*)flag = 1;
            ((InputModes*)InputModes::Get())->Deactivate((int*)flag, &name);
        } else {
            char flag[4];
            *(int*)flag = 1;
            std::wstring* top = g_guiContextStack.back();
            ((InputModes*)InputModes::Get())->Activate((int*)flag, top);
        }
    }
}

