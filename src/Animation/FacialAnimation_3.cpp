#include <string>
#include "Multithreading/ScopedLock.h"  // verified class header (tools/adopt.py)

extern "C" void __cdecl _invalid_parameter_noinfo();
namespace stdext {
template<class K, class V> class hash_map {
public:
    struct Value { K first; V second; };
    struct Node { Node* next; Node* prev; Value value; };
    struct List { int unk0; Node* head; unsigned size; };
    int unk0;
    List list;
    int pad10[13];
    struct const_iterator {
        const List* container;
        Node* node;
        const_iterator() : container(0), node(0) {}
        const_iterator(Node* n, const List* c) : node(n) { container = c; }
        __forceinline const_iterator& operator=(const const_iterator& rhs) { node=rhs.node; container=rhs.container; return *this; }
        __forceinline Value* operator->() const {
            if (!container) _invalid_parameter_noinfo();
            if (node == container->head) _invalid_parameter_noinfo();
            return &node->value;
        }
        __forceinline void operator++() {
            if (!container) _invalid_parameter_noinfo();
            if (node == container->head) _invalid_parameter_noinfo();
            node = node->next;
        }
        __forceinline bool operator!=(const const_iterator& rhs) const {
            if (!container || container != rhs.container) _invalid_parameter_noinfo();
            return node != rhs.node;
        }
    };
    __forceinline bool empty() const { return list.size == 0; }
    __forceinline static Node*& nextnode(Node* n) { return n->next; }
    __forceinline const_iterator begin() { return const_iterator(nextnode(list.head), &list); }
    __forceinline const_iterator end() { return const_iterator(list.head, &list); }
};
}
namespace Multithreading {

}
namespace FacialAnimation {
class FacialAnimationBlueprint;
class IFacialAnimationManager { public: };
class FacialAnimationManager : public IFacialAnimationManager {
public:
    virtual ~FacialAnimationManager();
    virtual void GetMemoryFootprint();
    virtual bool Initialize();
    virtual bool Shutdown();
    virtual void* GetBlueprint(void* name, bool create);
    virtual bool UnloadBlueprintsOf(void* blueprint);
    virtual bool UnloadBlueprint(const std::wstring& name);
    char pad4;
    unsigned char flag5;
    char pad6[0x5a];
    stdext::hash_map<std::wstring, FacialAnimationBlueprint*> blueprints;
    char pad88[0xa8 - 0x60 - sizeof(stdext::hash_map<std::wstring, FacialAnimationBlueprint*>)];
    int mutexA8;
};
}

namespace FacialAnimation {
struct Elem { int d[22]; };
class FacialAnimationPlayer {
public:
    char pad0[0x14];
    Elem* unk14;
    Elem* first;
    Elem* last;
    int Count() { return !first ? (int)first : (int)(last - first); }
    void GetMemoryFootprint(int* size, int unused);
};
}

// From src/Animation/0x0084CC50_FacialAnimation_FacialAnimationManager_UnloadBlueprintsOf.cpp
// FUNCTION: 0x0084CC50
bool FacialAnimation::FacialAnimationManager::UnloadBlueprintsOf(void* blueprint)
{
    Multithreading::ScopedLock lock(&mutexA8, false);
    lock.Lock(-1);
    if (blueprint == 0) return false;
    bool found = false;
    if (!blueprints.empty()) {
    stdext::hash_map<std::wstring, FacialAnimationBlueprint*>::const_iterator it;
    it = blueprints.begin();
    do {
        if (it->second == blueprint) {
            if (!UnloadBlueprint(it->first)) return false;
            found = true;
        }
        ++it;
    } while (it != blueprints.end());
    }
    if (!found) return false;
    return true;
}

// From src/Animation/0x0084EE40_FacialAnimation_FacialAnimationPlayer_GetMemoryFootprint.cpp
// FUNCTION: 0x0084EE40
void FacialAnimation::FacialAnimationPlayer::GetMemoryFootprint(int* size, int unused)
{
    *size = *size + Count() * 0x58 + 0xf8;
}
