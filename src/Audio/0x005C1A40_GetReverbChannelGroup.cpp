#include <vector>
#include <intrin.h>
namespace EclipsePrivate { extern std::vector<void*> g_reverbChannelGroups; }
// FUNCTION: 0x005C1A40
void* __cdecl GetReverbChannelGroup(unsigned int index) {
if (index < EclipsePrivate::g_reverbChannelGroups.size()) { void** p = &EclipsePrivate::g_reverbChannelGroups[index]; _ReadWriteBarrier(); return *p; } return 0;
}
