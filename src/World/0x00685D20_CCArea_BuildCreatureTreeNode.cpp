#include <windows.h>

class KDCreatureBranch;

class KDCreatureList {
public:
    void* head;
    void* node;
    unsigned int count;
    static void SplitAtMiddle(KDCreatureList* list, int flag, KDCreatureList* left, KDCreatureList* right);
    static void PartitionAt(KDCreatureList* list, int flag, float split, int count, KDCreatureList* lo, KDCreatureList* hi);
};

class KDCreatureBranch {
public:
    void Set(void* p1, void* p2, int p3, float p4);
};

class CCArea {
public:
    KDCreatureBranch* AllocCreatureTreeNode(int kind);
    static KDCreatureBranch* BuildCreatureTreeNode(CCArea* self, KDCreatureList* a, KDCreatureList* b, int flag);
};

// FUNCTION: 0x00685D20
KDCreatureBranch* CCArea::BuildCreatureTreeNode(CCArea* self, KDCreatureList* a, KDCreatureList* b, int flag)
{
    KDCreatureList* list = !flag ? b : a;
    if (list->count == 1) {
        return (KDCreatureBranch*)list->head;
    }
    if (list->count > 1) {
        KDCreatureList L1;
        KDCreatureList L2;
        KDCreatureList L3;
        KDCreatureList L4;
        KDCreatureList L5;
        KDCreatureList L6;
        KDCreatureList::SplitAtMiddle(list, flag, &L1, &L2);
        void* c1;
        void* c2;
        float fv;
        if (flag == 1) {
            fv = *(float*)((char*)*(void**)((char*)L1.node + 4) + 0x124);
            KDCreatureList::PartitionAt(b, flag, fv, L1.count, &L3, &L4);
            c1 = BuildCreatureTreeNode(self, &L1, &L3, 0);
            c2 = BuildCreatureTreeNode(self, &L2, &L4, 0);
        } else {
            fv = *(float*)((char*)*(void**)((char*)L1.node + 4) + 0x120);
            KDCreatureList::PartitionAt(a, flag, fv, L1.count, &L5, &L6);
            c1 = BuildCreatureTreeNode(self, &L5, &L1, 1);
            c2 = BuildCreatureTreeNode(self, &L6, &L2, 1);
        }
        KDCreatureBranch* n = self->AllocCreatureTreeNode(1);
        n->Set(c1, c2, flag, fv);
        return n;
    }
    return 0;
}
