struct KDCreature {
    int pad0[0x48];
    float f120;
    float f124;
};

class KDCreatureNode {
public:
    virtual void vf0();
    virtual int IsBranch();
    void GetEntry(unsigned int* out);
    KDCreatureNode* left;
    KDCreatureNode* right;
};

class KDCreatureBranch : public KDCreatureNode {
public:
    void GetSplit(int* outAxis, float* outSplit) const;
};

class KDCreatureTree {
public:
    static void __stdcall RemoveCreature(KDCreatureNode* node, void* creature);
};

// FUNCTION: 0x0067B4F0
void __stdcall KDCreatureTree::RemoveCreature(KDCreatureNode* node, void* creature)
{
    unsigned int entry[2];
    int branch = node->IsBranch();
    KDCreature* c = (KDCreature*)creature;
    if (branch) {
        do {
            float split;
            ((KDCreatureBranch*)node)->GetSplit((int*)&creature, &split);
            if (split >= (creature == 0 ? (double)c->f120 : (double)c->f124))
                node = node->left;
            else
                node = node->right;
        } while (node->IsBranch());
    }
    node->GetEntry(entry);
    if (entry[0] == (unsigned int)c)
        node->left = 0;
}

