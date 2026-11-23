#include "../../include/Input/InputNameTable.h"
void __cdecl _invalid_parameter_noinfo();
// FUNCTION: 0x005206A0
int Input::InputNameTable::GetId(void* name)
{
    int target = (int)map.map.head;
    std::map<std::wstring, int>& nameMap =
        reinterpret_cast<std::map<std::wstring, int>&>(map.map);
    int iter[2];
    int* p = (int*)nameMap.find(iter, name);
    if (*p == 0 || *p != (int)&nameMap)
        _invalid_parameter_noinfo();
    if (p[1] == target)
        return 0;
    return *(int*)nameMap.operator[](name);
}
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
