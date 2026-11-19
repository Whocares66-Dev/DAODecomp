struct LodMapTraits {};

struct LodKey {
    unsigned int a, b, c, d;
    unsigned int e;
};

struct LodEntry {
    unsigned int id;
    unsigned int count;
    unsigned int weightBits;
    union {
        unsigned int costBits;
        float cost;
    };
};

namespace std {
template<class T>
class _Tree {
public:
    int unk0;
    void** head;
    int unk8;
    int unkC;
    void FUN_006180F0(void* out, void* key);
};
}

class LodBand {
public:
    float f0;
    float f4;
    float f8;
    float fC;
    float f10;
    int unk14;
    int unk18;
    std::_Tree<LodMapTraits> tree;
    void EvictOverBudget();
    void Add(const void* entry);
};

// FUNCTION: 0x00618950
void LodBand::Add(const void* entry)
{
    const LodEntry* e = (const LodEntry*)entry;
    unsigned int out[3];
    LodKey key;
    struct P { unsigned first; LodEntry second; } p = { e->id, *e };
    LodKey& k2 = *(LodKey*)&p;
    (void)key;
    tree.FUN_006180F0(out, &k2);
    f10 = e->cost + f10;
    EvictOverBudget();
}
