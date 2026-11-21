#include <windows.h>
#include "Math/VectorUA4f.h"  // verified class header (tools/adopt.py)

namespace Math {

}

struct TreeNode {
    TreeNode* left;
    TreeNode* parent;
    TreeNode* right;
    char pad0[0x15];
    unsigned char isnil;
};

namespace std {
template<class K, class V> struct _Tmap_traits { };
template<class T> class _Tree {
public:
    int unk0;
    TreeNode* head;
    int size;
    void* _Buynode();
    _Tree() {
        head = (TreeNode*)_Buynode();
        head->isnil = 1;
        head->parent = head;
        head->left = head;
        head->right = head;
        size = 0;
    }
    ~_Tree();
};
}

void* operator_new(unsigned int size);

class GuiMovieEntry {
public:
    char pad0[0x14];
    GuiMovieEntry(const GuiMovieEntry& other);
    ~GuiMovieEntry();
};

class DefaultSet : public std::_Tree<std::_Tmap_traits<unsigned int, Math::VectorUA4f> > {
public:
    GuiMovieEntry* entry;
    DefaultSet(GuiMovieEntry e);
};

// FUNCTION: 0x0052A8D0
DefaultSet::DefaultSet(GuiMovieEntry e)
{
    entry = new GuiMovieEntry(e);
}
