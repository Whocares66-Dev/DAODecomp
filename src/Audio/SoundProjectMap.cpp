#include "../../include/SoundProjectMap.h"

// SoundProjectMap.h reserves std::wstring as the map key's class tag.
// Give the standard typedef a separate spelling while loading ECString.
#define wstring SoundProjectWideString
#include "ECBase/ECString.h"
#undef wstring

namespace std {
class wstring : public basic_string<wchar_t> {
public:
    wstring& operator=(const basic_string<wchar_t>&);
};
}

class SoundProject;

struct Node { char pad[0x28]; SoundProject* value; };

struct Head { int pad; Node* head; };

struct Iter {
    Head* cont;
    Node* node;
    __forceinline SoundProject* get() const {
        if (cont == 0) {
            _invalid_parameter_noinfo();
        }
        if (node == cont->head) {
            _invalid_parameter_noinfo();
        }
        return node->value;
    }
};

struct FindResult {
    Iter it;
    unsigned char found;
};

class SoundProject {
public:
    virtual ~SoundProject();
    virtual bool vf04();
    virtual void vf08();
    virtual bool vf0C(bool precache);
    std::wstring name;
    int unk20;
};

class SoundFactory {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual SoundProject* CreateProject();
};

class SoundManager {
public:
    char pad0[0x56];
    unsigned char unk56;
    char pad1[0x90 - 0x57];
    SoundFactory* factory;

    static SoundManager* Get();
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
    FindResult r;
    map.find(&r, name);
    if (r.found != 0) {
        it.cont = ((volatile Iter&)r.it).cont;
        if (!it.cont) _invalid_parameter_noinfo();
        it.node = ((volatile Iter&)r.it).node;
        if (it.node == it.cont->head) _invalid_parameter_noinfo();
        SoundProject* o = it.node->value;
        o->unk20 += 1;
        return 1;
    }
    SoundProject* p = SoundManager::Get()->factory->CreateProject();
    if (p == 0) {
        return 0;
    }
    p->name = *n;
    if (!p->vf04()) {
        delete p;
        return 0;
    }
    int* slot = map.operator[](name);
    *slot = (int)p;
    if (precache != 0) {
        if (!p->vf0C(true)) {
            return 0;
        }
    }
    return 1;
}



