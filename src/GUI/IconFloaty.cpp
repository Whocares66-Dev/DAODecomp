#include "../../include/IconFloaty.h"

__declspec(noinline) Floaty::Floaty() {}

namespace std {
template<class T> struct vector {
    void push_back(const T& value);
};
}

namespace std {
template<> struct vector<void*> {
    void push_back(void* value);
};
}

extern std::vector<void*> g_floatyBatchUpdateIconIDs;

extern std::vector<std::wstring> g_floatyBatchUpdateIconNames;

// From src/GUI/0x00764610_IconFloaty_IconFloaty.cpp
// FUNCTION: 0x00764610
IconFloaty::IconFloaty()
{
}

// From src/GUI/0x00764620_IconFloaty_IsKind.cpp
// FUNCTION: 0x00764620
bool IconFloaty::IsKind(int kind)
{
    return kind == 3;
}

// From src/GUI/0x00764AB0_IconFloaty_Init.cpp
// FUNCTION: 0x00764AB0
void IconFloaty::Init(bool announce, void* obj, unsigned int id)
{
    Floaty::Init(announce, obj, id);
    if (announce) {
        Floaty::QueueCreate(2);
    }
}

// From src/GUI/0x007651F0_IconFloaty_SetIcon.cpp
// FUNCTION: 0x007651F0
void IconFloaty::SetIcon(const std::wstring* name)
{
    g_floatyBatchUpdateIconIDs.push_back(&this->unk14);
    g_floatyBatchUpdateIconNames.push_back(*name);
}

