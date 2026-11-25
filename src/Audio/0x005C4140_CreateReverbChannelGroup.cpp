#include <vector>
#include "ECBase/ECString.h"
#include "EclipsePrivate/ReverbChannelGroup.h"
// Candidate for 0x005C4140 CreateReverbChannelGroup.

namespace EclipsePrivate {
    extern std::vector<ReverbChannelGroup*> g_reverbChannelGroups;
}

// FUNCTION: 0x005C4140
EclipsePrivate::ReverbChannelGroup* __cdecl CreateReverbChannelGroup(ECBase::ECString* name, int index, EclipsePrivate::ReverbChannelGroup* parent, bool withDsp)
{
    EclipsePrivate::ReverbChannelGroup* group = new EclipsePrivate::ReverbChannelGroup();
    {
        EclipsePrivate::ReverbChannelGroup* entry = group;
        ECBase::PoolCharString s = name->ToNarrow();
        if (group->CreateGroupAndDSP(s.c_str(), index, parent, 0)) {
            EclipsePrivate::g_reverbChannelGroups.push_back(entry);
            return group;
        }
        delete group;
        return 0;
    }
}
