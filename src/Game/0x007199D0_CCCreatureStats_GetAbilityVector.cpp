namespace ECBase {
    template<class T> class ECDynArray {
    public:
        T* data;
        int count;
        int capacity;
        int unk0C;
    };
}

class CCCreatureStats {
public:
    char pad0[0x150];
    ECBase::ECDynArray<unsigned int> talents;
    void* GetAbilityVector(int abilityType);
};

// FUNCTION: 0x007199D0
void* CCCreatureStats::GetAbilityVector(int abilityType) {
    unsigned idx = abilityType - 1;
    if (idx < 4) {
        return (char*)this + (idx + 0x15) * 16;
    }
    return &talents;
}
