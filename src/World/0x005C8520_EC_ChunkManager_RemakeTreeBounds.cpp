class SpeedTree {
public:
    void RemakeBounds();
};

namespace EC {
class TreeNode {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void* GetTreeA();   // slot 25 (+0x64)
    virtual void* GetTreeB();   // slot 26 (+0x68)
};

class ChunkManager {
public:
    virtual ~ChunkManager();
    virtual int GetCount();                 // +4
    virtual void vf08();                    // +8
    virtual TreeNode* GetNode(int index);   // +0xC
    void RemakeTreeBounds();
};
}

// FUNCTION: 0x005C8520
void EC::ChunkManager::RemakeTreeBounds()
{
    int i = 0;
    int n = GetCount();
    if (0 < n) {
        do {
            EC::TreeNode* node = GetNode(i);
            if (node != 0) {
                void* a = node->GetTreeA();
                if (a != 0) {
                    ((SpeedTree*)a)->RemakeBounds();
                }
                void* b = node->GetTreeB();
                if (b != 0) {
                    ((SpeedTree*)b)->RemakeBounds();
                }
            }
            i = i + 1;
            n = GetCount();
        } while (i < n);
    }
}
