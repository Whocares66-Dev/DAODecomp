#include <string.h>

namespace std {
struct TreeNode {
    TreeNode* left;
    TreeNode* parent;
    TreeNode* right;
    char pad0[9];
    char isNil;
};

class _Tree {
public:
    __forceinline _Tree();
    ~_Tree();
    char pad0[4];
    TreeNode* head;
    int size;
    int unkC;
    int unk10;
    TreeNode* _Buynode();
};

class wstring {
public:
    wstring(const wchar_t* s);
    ~wstring();
    int pad[7];
};

template<class T> class vector {
public:
    vector();
    ~vector();
    char pad[0x10];
};
}

struct LodOwner {
    char pad[0x150];
    int level;
};

class AnimModelLod;
class AnimModelBase;

class AnimModelLods {
public:
    AnimModelLods(LodOwner* o);
    LodOwner* owner;
    AnimModelBase* currentModel;
    AnimModelBase* pendingModel;
    std::_Tree mapA;
    std::_Tree mapB;
    std::vector<std::wstring> vecA[4];
    std::vector<unsigned int> vecB[4];
    int ownerLodLevel;
    AnimModelLod* lodSlots[4];
};

// FUNCTION: 0x00A68220
AnimModelLods::AnimModelLods(LodOwner* o) : owner(o), currentModel(0), pendingModel(0)
{
    ownerLodLevel = -1;
    memset(lodSlots, 0, sizeof(lodSlots));
}

__forceinline std::_Tree::_Tree()
{
    head = _Buynode();
    head->isNil = 1;
    head->parent = head;
    head->left = head;
    head->right = head;
    size = 0;
    unk10 = 0;
}
