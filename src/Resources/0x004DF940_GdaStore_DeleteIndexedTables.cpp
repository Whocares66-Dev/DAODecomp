#include "C2DASource.h"  // verified class header (tools/adopt.py)
namespace ECMemory {
void __cdecl operator_delete(void* p);
}



struct TreeNode {
    TreeNode* left;    // +0
    TreeNode* parent;  // +4
    TreeNode* right;   // +8
    char val[9];       // +0xc
    char isNil;        // +0x15
};

namespace std {
template<class K, class V>
class _Tree {
public:
    void* unk0;        // +0
    TreeNode* head;    // +4
    unsigned int size; // +8
    void _Erase(void* node);
};
}

class GdaStore {
public:
    char pad0[0x14];
    std::_Tree<int, int> tree;   // +0x14
    char pad1[8];
    C2DASource** tableSlots;     // +0x28
    int tableSlotCount;          // +0x2c

    void DeleteIndexedTables();
};

// FUNCTION: 0x004DF940
void GdaStore::DeleteIndexedTables()
{
    int i = 0;
    if (tableSlotCount > 0) {
        do {
            if (tableSlots[i] != 0) {
                C2DASource* s = tableSlots[i];
                if (s != 0) delete s;
                tableSlots[i] = 0;
            }
            ++i;
        } while (i < tableSlotCount);
    }
    std::_Tree<int, int>* t = &tree;
    TreeNode* node = t->head->parent;
    TreeNode* cur = node;
    while (!node->isNil) {
        t->_Erase(cur->right);
        cur = cur->left;
        ECMemory::operator_delete(node);
        node = cur;
    }
    t->head->parent = t->head;
    t->size = 0;
    t->head->left = t->head;
    t->head->right = t->head;
}
