extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ECBase {
template<class T> class ECDynArray {
public:
    int unk0;
    T* begin;
    T* end;
    static T s_default;

    __forceinline unsigned size() const {
        return begin ? static_cast<unsigned>(end - begin) : 0;
    }

    __forceinline T& checked(unsigned index) {
        if (size() <= index)
            _invalid_parameter_noinfo();
        return begin[index];
    }

    __forceinline T& At(unsigned index) {
        if (index < size())
            return checked(index);
        return s_default;
    }
};
}

namespace SmartData {
template<class T> class Attribute {
public:
    T Get();
};
}

class CCreatureAttribute {
public:
    char pad0[0x78];
    SmartData::Attribute<float> total;
};

typedef ECBase::ECDynArray<CCreatureAttribute*> AttributeArray;

class CCCreature {
public:
    char pad0[0x528];
    SmartData::Attribute<AttributeArray&> attributes;
    int GetLevel();
};

// FUNCTION: 0x00630460
int CCCreature::GetLevel()
{
    return static_cast<int>(attributes.Get().At(15)->total.Get());
}