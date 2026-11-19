class AnimModelLod {
public:
    char pad0[0x18];
    unsigned int flags;
    bool IsFlag1() const { return ((flags >> 1) & 1) != 0; }
    bool IsFlag2() const { return ((flags >> 2) & 1) != 0; }
    ~AnimModelLod();
};

class ECMemory {
public:
    static void operator_delete(void* p);
};

class AnimModelLods {
public:
    char pad0[0xb8];
    AnimModelLod* lodSlots[4];
    void ReleaseCurrentLodsInMask(unsigned int levelMask);
};

// FUNCTION: 0x00A67A20
void AnimModelLods::ReleaseCurrentLodsInMask(unsigned int levelMask)
{
    AnimModelLod** p = lodSlots;
    for (int i = 0; i < 4; ++i) {
        if ((levelMask & (1u << i)) != 0 && *p != 0 && (*p)->IsFlag1()) {
            goto found;
        }
        ++p;
    }
    return;
found:
    if (!(*p)->IsFlag2()) {
        AnimModelLod* m = *p;
        if (m != 0) {
            m->~AnimModelLod();
            ECMemory::operator_delete(m);
        }
        *p = 0;
    } else {
        (*p)->flags ^= 2;
    }
}
