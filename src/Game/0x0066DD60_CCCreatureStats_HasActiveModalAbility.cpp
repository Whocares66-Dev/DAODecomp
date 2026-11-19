namespace Core {
    class Vector {
    public:
        template<class T> bool VectorContains(T* value);
    };
}

class CCCreatureStats {
public:
    char pad0[0xf8];
    Core::Vector activeModalAbilities;
    bool HasActiveModalAbility(unsigned int ability);
};

// FUNCTION: 0x0066DD60
bool CCCreatureStats::HasActiveModalAbility(unsigned int ability) {
    return activeModalAbilities.VectorContains<unsigned int>(&ability);
}
