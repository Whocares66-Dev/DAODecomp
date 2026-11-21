#pragma once
extern "C" void __cdecl _invalid_parameter_noinfo();

class CreatureProperties;

class CreatureProperty {
public:
    virtual void vf00() = 0;
    virtual ~CreatureProperty();
    virtual void* Clone(void* owner) = 0;
    virtual float GetTotal() = 0;
};

namespace ECBase {
template<class T> class ECDynArray {
public:
    virtual void vf00();
    T* begin;
    T* end;
    int unkC;
    static T const s_default;
    unsigned int size() const { return begin == 0 ? 0 : (unsigned int)(end - begin); }
    T& operator[](unsigned int n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return *(begin + n);
    }
    __forceinline T const* Ptr(unsigned int index) {
        if (index < size()) return &(*this)[index];
        return &s_default;
    }
};
}

class CreatureProperties : public ECBase::ECDynArray<CreatureProperty*> {
public:
    CreatureProperty** GetProperty(unsigned int index);
};

class DerivedFunctionality {
public:
    virtual ~DerivedFunctionality();  // slot 0, 0x00795970
    DerivedFunctionality(void *stats, int linkIndex);
    DerivedFunctionality(void *source, void *stats);
    float Evaluate();
    static float Formula_Attack(CreatureProperties* volatile properties);
    static float Formula_Defense(CreatureProperties* volatile properties);
    static float Formula_ApBonus(CreatureProperties* volatile properties);
    static float __cdecl Formula_SpellPower(CreatureProperties* volatile properties);
    static float Formula_Health(CreatureProperties* volatile properties);
    static float Formula_ManaStamina(CreatureProperties* volatile properties);
    static float __cdecl Formula_ResistanceMind(void *properties);
    static float __cdecl Formula_ResistancePhysical(void *properties);
    int engineLink;  // +0x4 own, 16 files
    CreatureProperties * owner;  // +0x8 own, 3 files; also: void* owner (base-of-matched, 11 files), CreatureProperties* owner (base-of-matched, 1 files), void * owner (used, 1 files)
    bool evaluating;  // +0xC own, 13 files; also: int evaluating (base-of-matched, 3 files)
};
