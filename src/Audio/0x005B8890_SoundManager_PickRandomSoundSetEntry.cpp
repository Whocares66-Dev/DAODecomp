#include <windows.h>
#include <stdlib.h>

namespace std {
template<class K, class V> class map {
public:
    V& operator[](const K& key);
};
template<class T, class A = int> class vector {
public:
    void _Tidy() throw();
};
}

void __cdecl operator_delete(void* p);

struct TreeIter {
    int spare;
    void* node;
    char found;
};

class Map {
public:
    char unk0[0x14];
    void TryFind(TreeIter* out, const int* key);
    void** ValueOrDefault(const TreeIter& it) const;
    void FUN_005B8130(TreeIter* it);
};

namespace ECBase {
template<class T> class ECDynArray {
public:
    int unk0;
    T* begin;
    T* end;
    T* At(unsigned int index);
    void RemoveAt(unsigned int index);
};
}

typedef ECBase::ECDynArray<unsigned int> SetList;

class ProjectEntry {
public:
    char pad0[0x24];
    Map sets;
    std::map<int, void*> played;
};

template<class V> class WStringMap {
public:
    V* Find(void* name);
};
typedef WStringMap<ProjectEntry> SoundProjectMap;

class SoundManager {
public:
    char pad0[0x94];
    SoundProjectMap* projects;

    int PickRandomSoundSetEntry(void* name, int key);
};

// FUNCTION: 0x005B8890
int SoundManager::PickRandomSoundSetEntry(void* name, int key)
{
    if (projects == 0) {
        return -1;
    }
    ProjectEntry* e = projects->Find(name);
    if (e == 0) {
        return -1;
    }
    TreeIter it;
    e->sets.TryFind(&it, &key);
    if (!it.found) {
        return -1;
    }
    SetList* list = (SetList*)*e->sets.ValueOrDefault(it);
    if (list->begin != 0) {
        unsigned int count = (unsigned int)(list->end - list->begin);
        if (count != 0) {
            unsigned int idx = (unsigned int)rand() % count;
            unsigned int value = *list->At(idx);
            list->RemoveAt(idx);
            e->played[key] = (void*)value;
            return (int)value;
        }
    }
    e->sets.FUN_005B8130(&it);
    ((std::vector<void*>*)(void*)list)->_Tidy();
    operator_delete(list);
    return -1;
}
