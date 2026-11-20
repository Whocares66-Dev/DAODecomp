// Candidate for 0x00555590 GraphicsStructures::Mesh::~Mesh.

namespace Graphics {
void* GetSubmitDriver();
class ISubmitDriver {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void ReleaseBuffer(void* b);
};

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
    int pad[5];
    unsigned strongCount;
};
}

namespace std {
template<class T> struct vector {
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    int pad[4];
};
class wstring {
public:
    wstring(const wchar_t* s);
    ~wstring();
    int pad[7];
};
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    void DeleteAll(bool deleteElements);
    int pad[4];
};
}

namespace Multithreading {
template<class T> class SynchSafePointerList : public virtual SynchSafePointerListBase {
public:
    virtual ~SynchSafePointerList();
};
}

namespace GraphicsStructures {
class Mesh : public Multithreading::SynchSafePointerList<Mesh>, public Graphics::IMemoryFootprint {
public:
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual ~Mesh();
    struct Name : std::wstring { Name() : std::wstring(L"") {} };
    virtual void GetMemoryFootprint(int* firstTotal, int* secondTotal);
    Name name;
    int unk24;    int ownsDeviceBuffers;
    void* deviceBuffer0;
    void* deviceBuffer1;
    int unk34;
    std::vector<void*> chunks;
    int unk48[4];
    std::vector<void*> vec;
    int unk68[3];
};
}

// FUNCTION: 0x00555590
GraphicsStructures::Mesh::~Mesh()
{
    if (ownsDeviceBuffers != 0) {
        if (deviceBuffer0 != 0) {
            ((Graphics::ISubmitDriver*)Graphics::GetSubmitDriver())->ReleaseBuffer(deviceBuffer0);
        }
        if (deviceBuffer1 != 0) {
            ((Graphics::ISubmitDriver*)Graphics::GetSubmitDriver())->ReleaseBuffer(deviceBuffer1);
        }
    }
    ((ECBase::ECDynArray<void*>*)&chunks)->DeleteAll(false);
}
