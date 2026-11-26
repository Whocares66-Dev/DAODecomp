#include "../../include/IconFloaty.h"
#include "ECBase/ECString.h"
#include <vector>

__declspec(noinline) Floaty::Floaty() {}

template<> void std::vector<unsigned int>::push_back(const unsigned int& value);
template<> void std::vector<ECBase::ECString>::push_back(const ECBase::ECString& value);

extern std::vector<unsigned int> g_floatyBatchUpdateIconIDs;

extern std::vector<ECBase::ECString> g_floatyBatchUpdateIconNames;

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
    g_floatyBatchUpdateIconIDs.push_back(this->unk14);
    g_floatyBatchUpdateIconNames.push_back(*reinterpret_cast<const ECBase::ECString*>(name));
}
