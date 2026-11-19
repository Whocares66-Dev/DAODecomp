#include <windows.h>

extern void* g_inputModes;

class InputModeGroup {
public:
    InputModeGroup();
    InputModeGroup(const InputModeGroup& o);
    InputModeGroup& operator=(const InputModeGroup& o);
    ~InputModeGroup();
    int pad0[0x22];
};

class InputModes {
public:
    class GroupByName {
    public:
        GroupByName(InputModeGroup g);
        ~GroupByName();
        int pad0[0x2c];
    };

    InputModes();

    static void* Get();

    GroupByName groupByName;
    int unkB0;
    int unkB4;
    int unkB8;
    int pad1[0x2c / 4];
};

// FUNCTION: 0x00891010
void* InputModes::Get()
{
    if (g_inputModes == 0) {
        g_inputModes = new InputModes();
    }
    return g_inputModes;
}
