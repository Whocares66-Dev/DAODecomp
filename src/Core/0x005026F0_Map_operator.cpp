#include "Math/VectorUA4f.h"  // verified class header (tools/adopt.py)
struct Map;

namespace ECBase {
template<class T> struct ECDynArray {
    int pad0[4];
    ECDynArray& operator=(const ECDynArray& other);
};
}

namespace Math {

}

struct TreeIter {
    Map* tree;
    void* node;
    TreeIter(Map* t, void* n) : tree(t), node(n) {}
};

struct Map {
    int unk0;
    void* head;
    int size;
    unsigned defaultKey;
    ECBase::ECDynArray<Math::VectorUA4f> defaultValue;
    TreeIter erase(TreeIter first, TreeIter last);
    void _Copy(Map* src);
    Map& operator=(const Map& source);
};

// FUNCTION: 0x005026F0
Map& Map::operator=(const Map& source)
{
    if (this != &source) {
        erase(TreeIter(this, *(void**)head), TreeIter(this, head));
        _Copy(const_cast<Map*>(&source));
        defaultKey = source.defaultKey;
        defaultValue = source.defaultValue;
    }
    return *this;
}
