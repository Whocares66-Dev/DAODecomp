#include "EC/Cutscene/Actor/ClipRecord.h"

// The executable folds this with the default constructor for a pair of strings.
// FUNCTION: 0x005B6E30
EC::Cutscene::Actor::ClipRecord::ClipRecord()
{
}

// From src/Conversation/0x007CCD70_EC_Cutscene_Actor_ClipRecord_ClipRecord.cpp
// FUNCTION: 0x007CCD70
EC::Cutscene::Actor::ClipRecord::ClipRecord(const ECBase::ECString &n, const ECBase::ECString &clipName, float start,
                                            float stop, void *action)
    : name(n), desc(clipName)
{
    f38 = start;
    i40 = (int)action;
    f3c = stop;
}

// From src/Conversation/0x007CD7F0_EC_Cutscene_Actor_ClipRecord_ClipRecord.cpp
// FUNCTION: 0x007CD7F0
EC::Cutscene::Actor::ClipRecord::ClipRecord(const ClipRecord &src) : name(src.name), desc(src.desc)
{
    f38 = src.f38;
    f3c = src.f3c;
    i40 = src.i40;
}
