#pragma once

class AnimClip;
#ifndef DAO_ANIMBASE_CLASS_DECLARED
namespace AnimBase { class ClipEventsEntry; }
#endif
namespace ECMemory { void operator_delete(void* p); }

namespace std {
struct _Tree_node {
    _Tree_node* left;
    _Tree_node* parent;
    _Tree_node* right;
    char pad[9];
    char isNil;
};
struct _Tree { _Tree_node* _Buynode(); };
template<class K, class V>
struct map {
    map() {
        head = ((_Tree*)this)->_Buynode();
        head->isNil = 1;
        head->parent = head;
        head->left = head;
        head->right = head;
        size = 0;
        pad2 = 0;
    }
    void clear();
    struct iterator { map* owner; _Tree_node* node; };
    iterator FUN_006804E0(iterator a, iterator b);
    ~map() {
        _Tree_node* l = head->left;
        void* tmp[2];
        iterator a = {this, l}; iterator b = {this, head}; FUN_006804E0(a,b);
        void* p = head;
        ECMemory::operator_delete(p);
        head = 0;
        size = 0;
    }
    int pad0;
    _Tree_node* head;
    int size;
    int pad1;
    int pad2;
};
}
#ifdef DAO_ANIMBASE_CLASS_DECLARED
class AnimBase::TreeClipCache {
#else
namespace AnimBase {
class TreeClipCache {
#endif
public:
    TreeClipCache();
    ~TreeClipCache();
    int refCount;
    std::map<int, AnimClip*> gadByRow;
    std::map<int, ClipEventsEntry*> eventsByRow;
};
#ifndef DAO_ANIMBASE_CLASS_DECLARED
}
#endif
