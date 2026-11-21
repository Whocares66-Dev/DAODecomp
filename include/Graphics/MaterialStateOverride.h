#pragma once
void __cdecl _invalid_parameter_noinfo();
namespace std {
struct wstring { int pad[7]; wstring(const wchar_t*); ~wstring(); };
template<class A, class B> struct pair { A first; B second; };
template<class T> struct vector {
    int unk0; T* first; T* last; T* end;
    vector(int n = 0); void _Tidy() throw(); ~vector() throw();
    struct iterator {
        vector* owner; T* ptr;
        __forceinline iterator(T* p, vector* v) { if (!(v != 0 && v->first <= p && p <= v->last)) _invalid_parameter_noinfo(); owner = v; ptr = p; }
        __forceinline T& operator*() const { if (owner == 0) _invalid_parameter_noinfo(); if (!(ptr < owner->last)) _invalid_parameter_noinfo(); return *ptr; }
    };
    __forceinline unsigned size() const { return first == 0 ? 0 : last - first; }
    __forceinline bool empty() const { return size() == 0; }
    __forceinline iterator begin() { return iterator(first, this); }
    __forceinline T& front() { return *begin(); }
    __forceinline T* data() { if (!empty()) return &front(); return 0; }
};
}
namespace Core { struct Core { int unk0[4]; template<class T> void VectorClear(int); template<class T> void push_back(const T&); }; }
namespace SmartData { class Attribute { public: void* Get(); }; }
namespace Graphics {
typedef std::pair<int,int> DeviceStatePair;
class MaterialObjectInstance { public: float* GetFloatParameter(void*); void SetFloatParameter(void*, float*, bool); };
class MaterialState { public: DeviceStatePair* FindDeviceState(int); void AddDeviceStatePair(void*); void Clone(void*); };
class StateBlockRef { public: union { MaterialState* state; int count; }; MaterialState* GetDword_0x0(); };
class MaterialPass { public: StateBlockRef* GetStateBlockRef(); void SetStateOverride(void*); };
struct PassEntry { MaterialPass* pass; StateBlockRef state; int unk8; };
}
namespace std { template<> struct vector<Graphics::MaterialPass*> { int unk0; Graphics::MaterialPass** first; Graphics::MaterialPass** last; Graphics::MaterialPass** begin(); }; }
namespace Graphics {
class MaterialTechnique { public: virtual void vf0(); virtual void vf4(); virtual void vf8(); virtual std::vector<MaterialPass*>* GetPasses(); };
class MaterialSemantic { public: MaterialTechnique* GetTechnique(); };
class MaterialPassStateArray { public: PassEntry* data; unsigned count; MaterialPassStateArray(int n = 0); void Clear(); void Clear() const; void Resize(unsigned); void* GetDword_0x0(); };
class MaterialStateOverride {
public:
    int mode;
    std::vector<DeviceStatePair> states;
    void* builtForTechnique;
    MaterialObjectInstance* instance;
    unsigned char dirty; unsigned char pad1, pad2, pad3;
    MaterialPassStateArray passBindings;
    float* opacityValue;
    static PassEntry s_defaultEntry;
    unsigned char IsIdle(); void End(); void ApplyToPass(PassEntry*); ~MaterialStateOverride();
    void AddState(int, int); void SetOpacity(float); void ClearStates(); void Reset(int); MaterialStateOverride();
    __forceinline unsigned int StatesSize() const { if (states.first == 0) return 0; return (unsigned int)(states.last - states.first); }
    void Rebuild(); void Apply();
};
}

