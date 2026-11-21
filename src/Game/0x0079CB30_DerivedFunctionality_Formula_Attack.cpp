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
template<> CreatureProperty* const ECBase::ECDynArray<CreatureProperty*>::s_default = 0;
class CreatureProperties : public ECBase::ECDynArray<CreatureProperty*> {
public:
    CreatureProperty** GetProperty(unsigned int index);
};
class DerivedFunctionality {
public:
    static float Formula_Attack(CreatureProperties* volatile properties);
};
__forceinline void LookupValue(CreatureProperties& props, unsigned int id, volatile float& out) {
    CreatureProperty* const* e = props.Ptr(id);
    if (*e != 0) out = (*props.GetProperty(id))->GetTotal();
    else out = 0.0f;
}
__forceinline float value(CreatureProperties* cp, unsigned int id, volatile float& v) {
    LookupValue(*cp, id, v);
    return v;
}
// FUNCTION: 0x0079CB30
float DerivedFunctionality::Formula_Attack(CreatureProperties* volatile properties) {
    volatile float v;
    double a = (value(properties, 1, v)-10.0)*0.5 > 0.0 ? (value((CreatureProperties*&)properties, 1, v)-10.0)*0.5 : 0.0;
    double b = (value((CreatureProperties*&)properties, 2, v)-10.0)*0.5 > 0.0 ? (value((CreatureProperties*&)properties, 2, v)-10.0)*0.5 : 0.0;
    v = (float)(a+b);
    return v;
}



