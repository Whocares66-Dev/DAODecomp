#include "PCH/AudioPCH.h"
#include "SoundProjectMap.h"
#include "SoundManager.h"
#include "EclipsePrivate/CContentBank.h"
#include "EclipsePrivate/CContentRenderer.h"

typedef EclipsePrivate::CContentBank SoundProject;

#include <stddef.h>
namespace
{
typedef SoundProjectMap StdLayoutClass0;
typedef char StdOffset0_map[offsetof(StdLayoutClass0, map) == 0x0 ? 1 : -1];
} // namespace

// The exe keeps this body for the sound code's pointer-valued maps at 0x005B7BC0 and reaches it from the project
// map's destructor through the jmp at 0x005B8120.
// FUNCTION: 0x005B7BC0
template <> inline __declspec(noinline) void WStringMap<SoundProject *>::ClearAndDeleteValues()
{
    Map &entries = map;
    for (Map::iterator it = entries.begin(); it != entries.end(); ++it)
    {
        delete it->second;
    }
    entries.clear();
}

extern __declspec(selectany) void (WStringMap<SoundProject *>::*const g_emitSoundProjectClearAndDeleteValues)() =
    &WStringMap<SoundProject *>::ClearAndDeleteValues;
