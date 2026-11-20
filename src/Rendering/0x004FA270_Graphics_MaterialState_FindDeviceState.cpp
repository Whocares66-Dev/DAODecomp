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
struct MaterialState {
    char pad0[0x28];
    std::vector<DeviceStatePair> deviceStates;
    DeviceStatePair* FindDeviceState(int state);
};
}
// FUNCTION: 0x004FA270
Graphics::DeviceStatePair* Graphics::MaterialState::FindDeviceState(int state)
{
    unsigned count = deviceStates.size();
    DeviceStatePair* base = deviceStates.data();
    for (unsigned i = 0; i < count; ++i) {
        if (base[i].first == state) return base + i;
    }
    return 0;
}


