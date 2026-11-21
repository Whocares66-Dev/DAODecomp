#include <windows.h>
extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ECBase { template<class T> class ECDynArray { public: static T s_default; }; }
namespace std {
template<class T> class vector {
public:
    int pad0;
    int* first;
    int* last;
    int pad1;
    vector(unsigned int n);
    unsigned int size();
    __forceinline unsigned int Count() const { return first == 0 ? 0 : (unsigned int)(last-first); }
    __forceinline int& ElementAt(unsigned int i) {
        if (!(i < Count())) _invalid_parameter_noinfo();
        return first[i];
    }
    __forceinline int* At(unsigned int i) {
        if (i < Count()) return &ElementAt(i);
        return &ECBase::ECDynArray<int>::s_default;
    }
    void push_back(const unsigned int& v);
};
template<class K, class V> class map {
public:
    V& operator[](const K& k);
};
}

void* operator_new(unsigned int size);

struct TreeIter {
    int spare;
    void* node;
    char found;
};

class Map {
public:
    char unk0[0x14];
    void TryFind(TreeIter* out, const int* key);
    int* ValueOrDefault(const TreeIter& it) const;
};

class SoundProject {
public:
    char pad0[0x24];
    Map sets;
    Map setIndex;
};

template<class V> class WStringMap {
public:
    V* Find(void* name);
};

typedef WStringMap<SoundProject> SoundProjectMap;

class SoundManager {
public:
    char pad0[0x94];
    SoundProjectMap* projects;

    unsigned char AddSoundSetEntries(void* name, int key, std::vector<unsigned int>* list);
};

// FUNCTION: 0x005B8970
unsigned char SoundManager::AddSoundSetEntries(void* name, int key, std::vector<unsigned int>* list)
{
    std::vector<unsigned int>* v = 0;
    if (projects == 0) {
        return 0;
    }
    SoundProject* p = projects->Find(name);
    if (p == 0) {
        return 0;
    }
    TreeIter r;
    p->sets.TryFind(&r, &key);
    if (r.found) {
        return 0;
    }
    v = new std::vector<unsigned int>(0);
    int iVar6 = -1;
    ((std::map<int, std::vector<unsigned int>*>*)&p->sets)->operator[](key) = v;
    p->setIndex.TryFind(&r, &key);
    if (r.found) {
        iVar6 = *p->setIndex.ValueOrDefault(r);
    }
    unsigned int i = 0;
    if (list->size() > 0) {
        do {
            key = *list->At(i);
            if (key != iVar6) {
                v->push_back((unsigned int&)key);
            }
            i = i + 1;
        } while (i < list->size());
    }
    return 1;
}
