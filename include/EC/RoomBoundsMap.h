#pragma once
#include "EC/RoomBounds.h"
void __cdecl operator_delete(void* p);
namespace std {
template<class K, class V> struct _Tree {
    int unk0;
    void* head;
    int size;
    void* _Buynode();
    void _Init() {
        head = _Buynode();
        ((char*)head)[0x45] = 1;
        ((void**)head)[1] = head;
        ((void**)head)[0] = head;
        ((void**)head)[2] = head;
        size = 0;
    }
    _Tree() { _Init(); }
};
template<class K, class V> struct map : public _Tree<K, V> {
    struct TreeIter {
        void* tree;
        void* node;
        TreeIter(void* t, void* n) : tree(t), node(n) {}
    };
    TreeIter FUN_005C95C0(TreeIter first, TreeIter last);
    map() : _Tree<K, V>() {}
    ~map() {
        FUN_005C95C0(TreeIter(this, *(void**)this->head), TreeIter(this, this->head));
        operator_delete(this->head);
        this->head = 0;
        this->size = 0;
    }
};
}
namespace EC {

inline RoomBounds::RoomBounds()
    : minX(0.0f), minY(0.0f), minZ(0.0f),
      maxX(0.0f), maxY(0.0f), maxZ(0.0f), name(L"") {}

class RoomBoundsMap : public std::map<int, RoomBounds> {
public:
    RoomBoundsMap(float a0, float a1, float a2, float a3, float a4, float a5, std::wstring s);
    ~RoomBoundsMap();
    int unkC;
    struct Bounds : RoomBounds {
        __forceinline std::wstring& getLabel() { return name; }
        __forceinline const std::wstring& getLabel() const { return name; }
        __forceinline void setLabel(const std::wstring& value) {
            reinterpret_cast<StringAssignment*>(&name)->FUN_004C2AB0(value);
        }
        __declspec(property(get=getLabel, put=setLabel)) std::wstring label;
    private:
        // External std::wstring copy assignment used by the map constructor.
        struct StringAssignment {
            std::wstring& FUN_004C2AB0(const std::wstring&);
        };
    } bounds;
};
}

