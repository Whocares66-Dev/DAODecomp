#include "Resources.h"
#include "AnimModelLod.h"

// From src/Animation/0x00A6CB00_AnimModelLod_Entry_PollResources.cpp
// FUNCTION: 0x00A6CB00
bool AnimModelLod::Entry::PollResources()
{
    if (!unk50) {
        unsigned count = resources.size();
        while (unk4C < count) {
            if (resources.GetOrDefault(unk4C)->State() == 1)
                return false;
            ++unk4C;
        }
        unk50 = true;
    }
    return unk50;
}

// From src/Animation/0x00A6CC60_AnimModelLod_Entry_Entry.cpp
// FUNCTION: 0x00A6CC60
AnimModelLod::Entry::~Entry() { }

// From src/Animation/0x00A6D960_AnimModelLod_Entry_Entry.cpp
// FUNCTION: 0x00A6D960
AnimModelLod::Entry::Entry(const ECBase::ECString& name)
    : name(name)
    , resources(0)
    , ptrs(0)
    , ptrA(0)
    , ptrB(0)
{
    unk4C = 0;
    unk50 = false;
    RequestResources();
}
