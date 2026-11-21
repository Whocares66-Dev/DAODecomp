#pragma once
namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint() {}
    virtual void GetMemoryFootprint(int*, int*) = 0;
};
}
extern Graphics::IMemoryFootprint* DAT_00c31a98;
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace Multithreading {
class SynchSafePointerListBase {
public:
    SynchSafePointerListBase();
    virtual ~SynchSafePointerListBase();
    virtual bool IsUnreferenced();
    int GetVectorByteSize_0x8();
    int pad[12];
    unsigned strongCount;
};
template<class T> class SynchSafePointerList : public virtual SynchSafePointerListBase {
public:
    SynchSafePointerList();
    virtual ~SynchSafePointerList();
};
}
namespace ECBase {
template<class T> class ECDynArray {
public:
    int unk0;
    T* m_begin;
    T* m_end;
    int unkC;
    void DeleteAll(bool);
    int Size() const { if (m_begin == 0) return 0; return (int)(m_end - m_begin); }
    unsigned size() const { return m_begin == 0 ? 0 : (unsigned)(m_end - m_begin); }
    __forceinline T& ElementAt(unsigned n) { if (!(n < size())) _invalid_parameter_noinfo(); return *(m_begin + n); }
    T& operator[](unsigned i) { if (i < size()) return ElementAt(i); return DAT_00c31a98; }
};
}
namespace std {
class wstring {
public:
    wstring();
    wstring(const wchar_t*);
    ~wstring();
    unsigned size() const { return _Mysize; }
    int _Alloc;
    wchar_t _Buf[8];
    unsigned _Mysize;
    unsigned _Myres;
};
template<class T> class vector : public ECBase::ECDynArray<Graphics::IMemoryFootprint*> {
public:
    vector(unsigned int);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}
class DevBase { public: virtual void dv(); };
class DevBuffer : public DevBase, public Graphics::IMemoryFootprint {
public:
    virtual ~DevBuffer();
    virtual void GetMemoryFootprint(int*, int*);
};
namespace GraphicsStructures {
class Mesh : public Multithreading::SynchSafePointerList<Mesh>, public Graphics::IMemoryFootprint {
public:
    Mesh(int flag);
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual ~Mesh();
    virtual void GetMemoryFootprint(int*, int*);
    std::wstring name;
    int unk24;
    int ownsDeviceBuffers;
    DevBuffer* deviceBuffer0;
    DevBuffer* deviceBuffer1;
    int unk34;
    std::vector<unsigned int> chunks;
    int unk48[4];
    std::vector<unsigned int> field58;
    int unk68[3];
};
}






