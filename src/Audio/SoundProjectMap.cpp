#include "SoundProjectMap.h"
#include "SoundManager.h"
#include "EclipsePrivate/CContentBank.h"
#include "EclipsePrivate/CContentRenderer.h"

typedef EclipsePrivate::CContentBank SoundProject;

struct Node { char pad[0x28]; SoundProject* value; };

struct Head { int pad; Node* head; };

struct Iter {
    Head* cont;
    Node* node;
};

#include <stddef.h>
namespace {
typedef SoundProjectMap StdLayoutClass0;
typedef char StdOffset0_map[offsetof(StdLayoutClass0, map) == 0x0 ? 1 : -1];
}

// From src/Audio/0x005B8B40_SoundProjectMap_SoundProjectMap.cpp
// FUNCTION: 0x005B8B40
SoundProjectMap::SoundProjectMap() : map(0) {
}

// From src/Audio/0x005B8B50_SoundProjectMap_SoundProjectMap.cpp
// FUNCTION: 0x005B8B50
SoundProjectMap::~SoundProjectMap() {
    map.ClearAndDeleteValues();
}

// From src/Audio/0x005B9620_SoundProjectMap_LoadProject.cpp
// FUNCTION: 0x005B9620
unsigned char SoundProjectMap::LoadProject(void* name, unsigned char precache)
{
    Iter it;
    ECBase::ECString* n = (ECBase::ECString*)name;
    if (n->size() == 0) {
        return 0;
    }
    if (n->operator==(L"music")) {
        if (SoundManager::Get()->unk56 == 0) {
            return 0;
        }
    }
    WStringMap<EclipsePrivate::CContentBank*>::FindResult r = map.Find(*n);
    if (r.found != 0) {
        it.cont = ((volatile Iter&)r.it).cont;
        if (!it.cont) _invalid_parameter_noinfo();
        it.node = ((volatile Iter&)r.it).node;
        if (it.node == it.cont->head) _invalid_parameter_noinfo();
        SoundProject* o = it.node->value;
        o->users += 1;
        return 1;
    }
    SoundProject* p = SoundManager::Get()->renderer->CreateContentBank();
    if (p == 0) {
        return 0;
    }
    p->name = *n;
    if (!p->Load()) {
        delete p;
        return 0;
    }
    map.map[*n] = p;
    if (precache != 0) {
        if (!p->Precache(true)) {
            return 0;
        }
    }
    return 1;
}



