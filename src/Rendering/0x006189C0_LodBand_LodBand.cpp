struct LodMapTraits {};

namespace std {
template<class T>
class _Tree {
public:
    struct iterator { void* tree; void* node; };
    int unk0;
    void** head;
    int unk8;
    int unkC;
    void FUN_006181B0(void* buf, iterator a, iterator b);
};
}

struct ECMemory {
    static void operator_delete(void* p);
};

class LodBand {
public:
    ~LodBand();
    float f0;
    float f4;
    float f8;
    float fC;
    int unk10;
    int unk14;
    int unk18;
    std::_Tree<LodMapTraits> tree;
};

// FUNCTION: 0x006189C0
LodBand::~LodBand()
{
    int buf[2];
    std::_Tree<LodMapTraits>* t = &tree;
    std::_Tree<LodMapTraits>::iterator f = { t, *t->head };
    std::_Tree<LodMapTraits>::iterator l = { t, t->head };
    t->FUN_006181B0(buf, f, l);
    ECMemory::operator_delete(t->head);
    t->head = 0;
    t->unk8 = 0;
}
