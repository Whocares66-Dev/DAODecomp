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

// From src/Audio/0x005B8B40_SoundProjectMap_SoundProjectMap.cpp
// FUNCTION: 0x005B8B40
SoundProjectMap::SoundProjectMap() : map(0)
{
}

// The exe keeps this body for the sound code's pointer-valued maps at 0x005B7BC0 and reaches it from the project
// map's destructor through the jmp at 0x005B8120.
// FUNCTION: 0x005B7BC0
template <> void WStringMap<SoundProject *>::ClearAndDeleteValues()
{
    Map &entries = map;
    for (Map::iterator it = entries.begin(); it != entries.end(); ++it)
    {
        delete it->second;
    }
    entries.clear();
}

// From src/Audio/0x005B8B50_SoundProjectMap_SoundProjectMap.cpp
// FUNCTION: 0x005B8B50
SoundProjectMap::~SoundProjectMap()
{
    map.ClearAndDeleteValues();
}

// From src/Audio/0x005B9620_SoundProjectMap_LoadProject.cpp
// FUNCTION: 0x005B9620
unsigned char SoundProjectMap::LoadProject(void *name, unsigned char precache)
{
    ECBase::ECString *n = (ECBase::ECString *)name;
    if (n->size() == 0)
    {
        return 0;
    }
    if (n->operator==(L"music"))
    {
        if (SoundManager::Get()->allowMusicProjectLoad == 0)
        {
            return 0;
        }
    }
    WStringMap<EclipsePrivate::CContentBank *>::FindResult r = map.Find(*n);
    if (r.found != 0)
    {
        r.it->second->users += 1;
        return 1;
    }
    SoundProject *p = SoundManager::Get()->renderer->CreateContentBank();
    if (p == 0)
    {
        return 0;
    }
    p->name = *n;
    if (!p->Load())
    {
        delete p;
        return 0;
    }
    map.map[*n] = p;
    if (precache != 0)
    {
        if (!p->Precache(true))
        {
            return 0;
        }
    }
    return 1;
}

// NONMATCHING: 30 bytes differ; VC8 saves edi before esi and runs the iterator checks after the saves (exe: esi, edi saved between the first test and its branch)
// FUNCTION: 0x005B82A0
unsigned char SoundProjectMap::UnloadProject(void *name, unsigned char force)
{
    ECBase::ECString *n = (ECBase::ECString *)name;
    WStringMap<EclipsePrivate::CContentBank *>::FindResult r = map.Find(*n);
    if (r.found)
    {
        SoundProject *p = r.it->second;
        if (p->users != 1 && !force)
        {
            p->users -= 1;
            return 1;
        }
        map.map.erase(r.it);
        delete p;
        return 1;
    }
    return 0;
}
