#include "CreatureProperty.h" // verified class header (tools/adopt.py)

struct Core
{
    template <class T> bool VectorContains(T *value);
};

class CCParty
{
  public:
    int pad0[0x184 / 4];
    Core selected;
    bool IsSelected(unsigned int id);
};

extern "C" void __cdecl _invalid_parameter_noinfo();

// The script ABI consumes the integer result of slot zero (vf00 in the header).
__forceinline int GetPropertyType(CreatureProperty *property)
{
    typedef int(__thiscall * PropertyTypeGetter)(CreatureProperty *);
    return (**reinterpret_cast<PropertyTypeGetter **>(property))(property);
}

namespace ECBase
{
template <class T> class ECDynArray
{
  public:
    virtual void vf00();
    T *begin;
    T *end;
    int unkC;
    static T s_default;
    unsigned int size() const
    {
        return begin == 0 ? 0 : (unsigned int)(end - begin);
    }
    T &operator[](unsigned int n)
    {
        if (!(n < size()))
            _invalid_parameter_noinfo();
        return *(begin + n);
    }
    __forceinline T *Ptr(unsigned int index)
    {
        if (index < size())
            return &(*this)[index];
        return &s_default;
    }
};
} // namespace ECBase

typedef ECBase::ECDynArray<CreatureProperty *> PropArray;

class CreatureProperties : public PropArray
{
  public:
    int ForScript_GetCreaturePropertyType(unsigned int id);
    CreatureProperty **GetProperty(unsigned int index);
    PropArray heroicProperties;
    bool dirty;
    static PropArray s_partyProperties;
};

// From src/Scripting/0x006316D0_CCParty_IsSelected.cpp
// FUNCTION: 0x006316D0
bool CCParty::IsSelected(unsigned int id)
{
    if (id != 0xffffffff)
    {
        return selected.VectorContains<unsigned int>(&id);
    }
    return false;
}

// From
// src/Scripting/0x0066C770_CreatureProperties_ForScript_GetCreaturePropertyType.cpp
// FUNCTION: 0x0066C770
int CreatureProperties::ForScript_GetCreaturePropertyType(unsigned int id)
{
    if (id < 1000 && id < size() && *Ptr(id))
    {
        return GetPropertyType(*GetProperty(id));
    }
    else if (id >= 1000 && id < 2000 && id - 1000 < heroicProperties.size() &&
             *((CreatureProperties *)&heroicProperties)->GetProperty(id - 1000))
    {
        return GetPropertyType(*((CreatureProperties *)&heroicProperties)->GetProperty(id - 1000));
    }
    else if (id >= 2000 && id - 2000 < s_partyProperties.size() && *s_partyProperties.Ptr(id - 2000))
    {
        return GetPropertyType(*((CreatureProperties *)&s_partyProperties)->GetProperty(id - 2000));
    }
    return 0;
}
