#pragma once
#include "Graphics/IMemoryFootprint.h"
#include "ResourceHandle.h"
#include "ECBase/ECString.h"
#include <limits.h>
extern "C" void __cdecl _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
namespace Graphics { class MaterialState; class GraphicsDriver; }
namespace General {
struct SafePointer { void* raw; void* Assign(void* target); };
}
namespace Multithreading {
template<class T> struct SynchSafePointer {
    union { T* raw; T* ptr; };
    int unk4;
    SynchSafePointer() {}
    SynchSafePointer(void*);
    SynchSafePointer(const SynchSafePointer&);
    ~SynchSafePointer() { Release(); }
    void Release();
    void MakeWeak();
    void CommitReference();
    void operator=(const SynchSafePointer&);
    T* Get();
    T* GetDword_0x0();
};
}
namespace Graphics {
struct MaterialStateEntry { int unk0, unk4, unk8; unsigned char unkC; char padD[55]; };
struct MaterialSamplerState {
    int stage, state, value;
    unsigned char useIndex, pad0D[3];
    unsigned short index;
    unsigned char pad12[0x32];
};
}
namespace std {
template<> class vector<pair<int, int>> {
public:
    typedef pair<int, int> T;
    int unk0;
    T* first;
    T* last;
    T* end;
    static T s_default;
    vector(int);
    void _Tidy();
    ~vector() { _Tidy(); }
    void push_back(void*);
    T* back();
    void erase_at(unsigned);
    __declspec(noalias) void GetRange(void**, void**);
    __forceinline unsigned size() const { return first == 0 ? 0 : unsigned(last-first); }
    __forceinline int Size() { return first == 0 ? 0 : last-first; }
    __forceinline T& operator[](unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); return first[i]; }
    __forceinline T& at(unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); return first[i]; }
    __forceinline T& At(unsigned i) { if (i < size()) return (*this)[i]; return s_default; }
    __forceinline T* ElemAt(unsigned i) { if (i < size()) return &at(i); return &s_default; }
    __forceinline T& AtOrDefault(unsigned i) { if (first == 0 || i >= size()) return s_default; return (*this)[i]; }
};
}
namespace std {
template<> class vector<Graphics::MaterialStateEntry> {
public:
    typedef Graphics::MaterialStateEntry T;
    int unk0;
    T* first;
    T* last;
    T* end;
    static T s_default;
    vector(int);
    void _Tidy();
    ~vector() { _Tidy(); }
    void push_back(void*);
    T* back();
    void erase_at(unsigned);
    __declspec(noalias) void GetRange(void**, void**);
    __forceinline unsigned size() const { return first == 0 ? 0 : unsigned(last-first); }
    __forceinline int Size() { return first == 0 ? 0 : last-first; }
    __forceinline T& operator[](unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); return first[i]; }
    __forceinline T& at(unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); return first[i]; }
    __forceinline T& At(unsigned i) { if (i < size()) return (*this)[i]; return s_default; }
    __forceinline T* ElemAt(unsigned i) { if (i < size()) return &at(i); return &s_default; }
    __forceinline T& AtOrDefault(unsigned i) { if (first == 0 || i >= size()) return s_default; return (*this)[i]; }
};
}
namespace std {
template<> class vector<Graphics::MaterialSamplerState> {
public:
    typedef Graphics::MaterialSamplerState T;
    int unk0;
    T* first;
    T* last;
    T* end;
    static T s_default;
    vector(int);
    void _Tidy();
    ~vector() { _Tidy(); }
    void push_back(void*);
    T* back();
    void erase_at(unsigned);
    __declspec(noalias) void GetRange(void**, void**);
    __forceinline unsigned size() const { return first == 0 ? 0 : unsigned(last-first); }
    __forceinline int Size() { return first == 0 ? 0 : last-first; }
    __forceinline T& operator[](unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); return first[i]; }
    __forceinline T& at(unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); return first[i]; }
    __forceinline T& At(unsigned i) { if (i < size()) return (*this)[i]; return s_default; }
    __forceinline T* ElemAt(unsigned i) { if (i < size()) return &at(i); return &s_default; }
    __forceinline T& AtOrDefault(unsigned i) { if (first == 0 || i >= size()) return s_default; return (*this)[i]; }
};
}
namespace std {
template<> class vector<Multithreading::SynchSafePointer<Graphics::MaterialState>> {
public:
    typedef Multithreading::SynchSafePointer<Graphics::MaterialState> T;
    int unk0;
    T* first;
    T* last;
    T* end;
    static T s_default;
    vector(int);
    void _Tidy();
    ~vector() { _Tidy(); }
    void push_back(void*);
    T* back();
    void erase_at(unsigned);
    __declspec(noalias) void GetRange(void**, void**);
    __forceinline unsigned size() const { return first == 0 ? 0 : unsigned(last-first); }
    __forceinline int Size() { return first == 0 ? 0 : last-first; }
    __forceinline T& operator[](unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); return first[i]; }
    __forceinline T& at(unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); return first[i]; }
    __forceinline T& At(unsigned i) { if (i < size()) return (*this)[i]; return s_default; }
    __forceinline T* ElemAt(unsigned i) { if (i < size()) return &at(i); return &s_default; }
    __forceinline T& AtOrDefault(unsigned i) { if (first == 0 || i >= size()) return s_default; return (*this)[i]; }
};
}
namespace Graphics {
struct DeviceStatePair { int first, second; };
class MaterialShader;
class MaterialState {
public:
    DeviceStatePair* FindDeviceState(int state);
    int pad0[0x12];
    void* driver;
    int unk4C;
    unsigned short unk50;
    unsigned short pad52;
    Multithreading::SynchSafePointer<MaterialShader> safePtr;
    int stateData;
    void CreateDeviceStates(void* material);
    bool SetMaterialObject(void* safePointer);
    std::vector<MaterialStateEntry>& GetAddress_0x38();
    std::vector<MaterialSamplerState>* FUN_00423DF0();
    int GetDword_0x4C();
    bool IsValid();
};
class MaterialStateManager : public IMemoryFootprint {
public:
    virtual ~MaterialStateManager();
    virtual void GetMemoryFootprint(int* main, int* other);
    virtual void PurgeExpired();
    MaterialStateManager();
    void BeginState(void* state);
    void LoadDefaults();
    void ApplyState(void* state);
    void SetState(void* state);
    void Shutdown();
    void Register(Multithreading::SynchSafePointer<MaterialState>);
    Multithreading::SynchSafePointer<MaterialState> Load(ECBase::ECString*, int);
    Multithreading::SynchSafePointer<MaterialState> FindOrLoad(ECBase::ECString*);
    static ECBase::ECString s_defaultStateName;
    static MaterialStateManager* Get();
    std::vector<Multithreading::SynchSafePointer<MaterialState> > IMemoryFootprint_data;
    Multithreading::SynchSafePointer<MaterialState> sp14;
    Multithreading::SynchSafePointer<MaterialState> sp1c;
    unsigned unk24;
    int unk28;
    unsigned char unk2C[2][51];
    unsigned char* unk94;
    unsigned char* unk98;
    int unk9C[51];
    int unk168[16][12];
    unsigned char unk468[2][192];
    unsigned char* unk5E8;
    unsigned char* unk5EC;
    unsigned char unk5F0;
};
}

