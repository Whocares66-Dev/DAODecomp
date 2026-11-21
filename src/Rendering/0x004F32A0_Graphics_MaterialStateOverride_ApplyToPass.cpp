void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> struct vector {
    int unk0;
    T* first;
    T* last;
    T* end;
    struct iterator {
        vector* owner;
        T* ptr;
        __forceinline iterator(T* p, vector* v) {
            if (!(v != 0 && v->first <= p && p <= v->last)) _invalid_parameter_noinfo();
            owner = v;
            ptr = p;
        }
        __forceinline T& operator*() const {
            if (owner == 0) _invalid_parameter_noinfo();
            if (!(ptr < owner->last)) _invalid_parameter_noinfo();
            return *ptr;
        }
    };
    __forceinline unsigned size() const { return first == 0 ? 0 : last - first; }
    __forceinline bool empty() const { return size() == 0; }
    __forceinline iterator begin() { return iterator(first, this); }
    __forceinline T& front() { return *begin(); }
    __forceinline T* data() { if (!empty()) return &front(); return 0; }
};
}
namespace Graphics {
struct DeviceStatePair { int first, second; };
class MaterialState {
public:
    DeviceStatePair* FindDeviceState(int state);
    void AddDeviceStatePair(void* pair);
};
class MaterialPass;
class StateBlockRef {
public:
    MaterialState* state;
    MaterialState* GetDword_0x0();
};
struct PassEntry {
    MaterialPass* pass;
    StateBlockRef state;
    int unk8;
};
class MaterialStateOverride {
public:
    int mode;
    std::vector<DeviceStatePair> states;
    void ApplyToPass(PassEntry* entry);
};
}
// FUNCTION: 0x004F32A0
void Graphics::MaterialStateOverride::ApplyToPass(PassEntry* entry)
{
    unsigned count = states.size();
    DeviceStatePair* p = states.data();
    for (unsigned i = 0; i < count; ++i) {
        DeviceStatePair* d = entry->state.GetDword_0x0()->FindDeviceState(p[i].first);
        if (d) {
            d->second = p[i].second;
        } else {
            entry->state.GetDword_0x0()->AddDeviceStatePair(&p[i]);
        }
    }
}
