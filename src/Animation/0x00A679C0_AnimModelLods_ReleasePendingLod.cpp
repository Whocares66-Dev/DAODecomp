class AnimModelLod {
public:
    char pad0[0x18];
    unsigned int flags18;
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
    void ReleasePendingLod(unsigned int level);
};

// FUNCTION: 0x00A679C0
void AnimModelLods::ReleasePendingLod(unsigned int level)
{
    AnimModelLod* m = lodSlots[level];
    if (m != 0) {
        bool a = ((m->flags18 >> 2) & 1) != 0;
        if (a) {
            bool b = ((m->flags18 >> 1) & 1) != 0;
            if (!b) {
                m->~AnimModelLod();
                ECMemory::operator_delete(m);
                lodSlots[level] = 0;
                return;
            }
            *(volatile unsigned int*)&m->flags18 ^= 4;
        }
    }
}
