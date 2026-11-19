class AnimModelLod {
public:
    char pad0[0x18];
    unsigned int flags;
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
    void ReleaseCurrentLod();
};

// FUNCTION: 0x00A67960
void AnimModelLods::ReleaseCurrentLod()
{
    AnimModelLod** p = lodSlots;
    for (int i = 0; i < 4; ++i, ++p) {
        if (*p != 0) {
            bool active = (((*p)->flags >> 1) & 1) != 0;
            if (active) {
                AnimModelLod* cur = *p;
                bool keep = (((cur->flags) >> 2) & 1) != 0;
                if (!keep) {
                    if (*p != 0) {
                        cur->~AnimModelLod();
                        ECMemory::operator_delete(cur);
                    }
                    *p = 0;
                } else {
                    *(volatile unsigned int*)&cur->flags ^= 2;
                }
                return;
            }
        }
    }
}
