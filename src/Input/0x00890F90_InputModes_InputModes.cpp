#include <windows.h>
#include "NamedWStringMap.h"  // verified class header (tools/adopt.py)

class InputModeGroup {
public:
    InputModeGroup();
    InputModeGroup(const InputModeGroup& o);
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

    GroupByName groupByName;
    int unkB0;
    int unkB4;
    int unkB8;
    NamedWStringMap map;
};

// FUNCTION: 0x00890F90
InputModes::InputModes()
    : groupByName(InputModeGroup()), map(0)
{
    unkB0 = 0;
    unkB4 = 0;
    unkB8 = 0;
}
