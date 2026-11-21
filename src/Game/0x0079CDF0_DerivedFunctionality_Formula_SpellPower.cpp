extern "C" void __cdecl _invalid_parameter_noinfo();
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
    int unk0;
    T* begin;
    T* end;
    static T const s_default;
    unsigned size() const { return begin == 0 ? 0 : (unsigned)(end - begin); }
    T& operator[](unsigned n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return *(begin + n);
    }
    T const* Ptr(unsigned n) {
        if (n < size()) return &(*this)[n];
        return &s_default;
    }
};
template<class T> T const ECDynArray<T>::s_default = 0;
}
class CreatureProperties : public ECBase::ECDynArray<CreatureProperty*> {
public:
    CreatureProperty** GetProperty(unsigned n);
};
__forceinline void LookupValue(CreatureProperties& props, unsigned id, volatile float& out) {
    CreatureProperty* const* entry = props.Ptr(id);
    if (*entry) out = (*props.GetProperty(id))->GetTotal();
    else out = 0.0f;
}
__forceinline float value(CreatureProperties* cp, volatile float& v) {
    LookupValue(*cp, 4, v);
    return v;
}
class DerivedFunctionality {
public:
    static float __cdecl Formula_SpellPower(CreatureProperties* volatile properties);
};
// FUNCTION: 0x0079CDF0
float __cdecl DerivedFunctionality::Formula_SpellPower(CreatureProperties* volatile properties) {
    volatile float v;
    v = (value(properties, v)-10.0) > 0.0 ? (value((CreatureProperties*&)properties, v)-10.0) : 0.0;
    return v;
}
