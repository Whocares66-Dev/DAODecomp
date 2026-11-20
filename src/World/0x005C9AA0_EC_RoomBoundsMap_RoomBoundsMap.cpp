// Candidate for 0x005C9AA0 EC::RoomBoundsMap::RoomBoundsMap.

void __cdecl operator_delete(void* p);

namespace std {
struct wstring {
    int pad[7];
    wstring(const wchar_t* s);
    wstring& operator=(const wstring& o);
    ~wstring();
};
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
    _Tree() {
        _Init();
    }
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
struct RoomBounds {
    float minX, minY, minZ, maxX, maxY, maxZ;
    std::wstring label;
    RoomBounds() : minX(0.0f), minY(0.0f), minZ(0.0f), maxX(0.0f), maxY(0.0f), maxZ(0.0f), label(L"") {}
};

class RoomBoundsMap : public std::map<int, RoomBounds> {
public:
    RoomBoundsMap(float a0, float a1, float a2, float a3, float a4, float a5, std::wstring s);
    int unkC;
    RoomBounds bounds;
};
}

// FUNCTION: 0x005C9AA0
EC::RoomBoundsMap::RoomBoundsMap(float a0, float a1, float a2, float a3, float a4, float a5, std::wstring s)
{
    bounds.minX = a0;
    bounds.minY = a1;
    bounds.minZ = a2;
    bounds.maxX = a3;
    bounds.maxY = a4;
    bounds.maxZ = a5;
    bounds.label = s;
}
