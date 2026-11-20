namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint() {}
    virtual void GetMemoryFootprint(int* a, int* b) = 0;
};
}

namespace Multithreading {
class SynchSafePointerListBase {
public:
    virtual ~SynchSafePointerListBase();
    virtual bool IsUnreferenced();
    int GetVectorByteSize_0x8();
    int pad[5];
    unsigned strongCount;
};
template<class T> class SynchSafePointerList : public virtual SynchSafePointerListBase {
public:
    virtual ~SynchSafePointerList();
};
}

namespace std {
class wstring {
public:
    wstring(const wchar_t* s);
    ~wstring();
    unsigned size() const { return _Mysize; }
    int _Alloc;
    wchar_t _Buf[8];
    unsigned _Mysize;
    unsigned _Myres;
};
}

extern Graphics::IMemoryFootprint* DAT_00c31a98;
extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ECBase {
template<class T> class ECDynArray {
public:
    int unk0;
    T* m_begin;
    T* m_end;
    int unkC;
    int Size() const {
        if (m_begin == 0) return 0;
        return (int)(m_end - m_begin);
    }
    unsigned size() const { return m_begin == 0 ? 0 : (unsigned)(m_end - m_begin); }
    __forceinline T& ElementAt(unsigned n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return *(m_begin + n);
    }
    T& operator[](unsigned i) {
        if (i < size())
            return ElementAt(i);
        return DAT_00c31a98;
    }
};
}

class DevBase { public: virtual void dv(); };
class DevBuffer : public DevBase, public Graphics::IMemoryFootprint {
public:
    virtual ~DevBuffer();
    virtual void GetMemoryFootprint(int* a, int* b);
};

namespace GraphicsStructures {
class Mesh : public Multithreading::SynchSafePointerList<Mesh>, public Graphics::IMemoryFootprint {
public:
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual ~Mesh();
    virtual void GetMemoryFootprint(int* firstTotal, int* secondTotal);
    std::wstring name;
    int unk24;
    int ownsDeviceBuffers;
    DevBuffer* deviceBuffer0;
    DevBuffer* deviceBuffer1;
    int unk34;
    ECBase::ECDynArray<Graphics::IMemoryFootprint*> chunks;
    int unk48[4];
    int vec[4];
    int unk68[3];
};
}

// FUNCTION: 0x005553D0
void GraphicsStructures::Mesh::GetMemoryFootprint(int* firstTotal, int* secondTotal)
{
    int fir, sec;
    *firstTotal = 0;
    *secondTotal = 0;
    *firstTotal += GetVectorByteSize_0x8() + 0xac;
    *firstTotal += name.size() * 2;
    int n = chunks.Size();
    for (int i = 0; i < n; ++i) {
        chunks[i]->GetMemoryFootprint(&fir, &sec);
        *firstTotal += fir;
        *secondTotal += sec;
    }
    if (deviceBuffer0 != 0) {
        deviceBuffer0->GetMemoryFootprint(&fir, &sec);
        *firstTotal += fir;
        *secondTotal += sec;
    }
    if (deviceBuffer1 != 0) {
        deviceBuffer1->GetMemoryFootprint(&fir, &sec);
        *firstTotal += fir;
        *secondTotal += sec;
    }
}
