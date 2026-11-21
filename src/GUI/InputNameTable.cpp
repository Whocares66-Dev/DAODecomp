#include "../../include/Input/InputNameTable.h"
void __cdecl _invalid_parameter_noinfo();
#define nameMap map.nameMap
#define unk30 map.unk30
// FUNCTION: 0x005206A0
int Input::InputNameTable::GetId(void* name)
{
    int target = unk30;
    int iter[2];
    int* p = (int*)nameMap.find(iter, name);
    if (*p == 0 || *p != (int)&nameMap)
        _invalid_parameter_noinfo();
    if (p[1] == target)
        return 0;
    return *(int*)nameMap.operator[](name);
}
#undef nameMap
#undef unk30
// FUNCTION: 0x00521760
Input::InputNameTable::InputNameTable()
    : Online::TextTable(std::wstring()), map(0)
{
}
// FUNCTION: 0x005217D0
void* Input::InputNameTable::Get()
{
    static InputNameTable s_instance;
    return &s_instance;
}
