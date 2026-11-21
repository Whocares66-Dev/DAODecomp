#pragma once
namespace Graphics { class IMemoryFootprint { public: virtual ~IMemoryFootprint() {} virtual void GetMemoryFootprint(int*, int*) = 0; }; }
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> struct vector {
    int proxy; T* first; T* last; T* end;
    vector(int allocator);
    unsigned size() const { return first == 0 ? 0 : last - first; }
    T& operator[](unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); return *(first + i); }
    void push_back(const T& v);
    void _Tidy() throw();
    ~vector() { ((vector<void*>*)this)->_Tidy(); }
};
}
namespace ECBase {
template<class T> class ECDynArray : public std::vector<unsigned int> {
public:
    ECDynArray(int a) : std::vector<unsigned int>(a) {}
    static T s_default;
    __forceinline T& ForDelete(unsigned i) { std::vector<void*>& v = (std::vector<void*>&)*this; if (i < v.size()) return (T&)v[i]; return s_default; }
    unsigned Size() const { if (!first) return 0; return last - first; }
    __forceinline int Count() { int n; if (!first) (volatile int&)n = 0; else (volatile int&)n = Size(); return n; }
    __forceinline T& Checked(unsigned i) { if (!(i < Size())) _invalid_parameter_noinfo(); return (T&)first[i]; }
    __forceinline T& operator[](unsigned i) { if (first && i < Size()) return Checked(i); return s_default; }
};
}
class Stub { public: unsigned char GetByte_0x20(); };
namespace Graphics {
class MaterialTechnique : public IMemoryFootprint {
public:
    virtual ~MaterialTechnique();
    virtual void GetMemoryFootprint(int*, int*);
    bool ValidatePasses();
    void VisitShaders(void*);
};
class MaterialLogicBlock : public IMemoryFootprint {
public:
    virtual ~MaterialLogicBlock();
    virtual void GetMemoryFootprint(int*, int*);
    void SetTechnique(void*);
    unsigned char TestsPass(void*);
    bool Validate();
    MaterialTechnique* SelectTechnique(void*);
    void VisitShaders(void*);
    MaterialLogicBlock();
    void AddChild(unsigned int);
    ECBase::ECDynArray<MaterialLogicBlock*> children;
    MaterialTechnique* technique14;
    bool flag18;
    int unk1C;
};
}



