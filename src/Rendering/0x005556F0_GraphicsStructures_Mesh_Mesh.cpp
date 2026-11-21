namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    int pad[7];
};
template<class T> class vector {
public:
    vector(unsigned int n);
    ~vector();
    int pad[4];
};
}

namespace Multithreading {
class SynchSafePointerListBase {
public:
    SynchSafePointerListBase();
    virtual ~SynchSafePointerListBase();
    virtual bool IsUnreferenced();
    unsigned int strongCount;
    int pad[4];
};

template<class T> class SynchSafePointerList : public virtual SynchSafePointerListBase {
public:
    SynchSafePointerList();
    virtual ~SynchSafePointerList();
};
}

namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint();
    virtual void GetMemoryFootprint(int*, int*) = 0;
};
}

namespace GraphicsStructures {
class Mesh : public Multithreading::SynchSafePointerList<Mesh>, public Graphics::IMemoryFootprint {
public:
    Mesh(int flag);
    virtual ~Mesh();
    virtual void GetMemoryFootprint(int* firstTotal, int* secondTotal);
    virtual void vf0C();
    virtual void vf10();
    std::wstring name;
    int unk24;
    int ownsDeviceBuffers;
    void* deviceBuffer0;
    void* deviceBuffer1;
    int pad34;
    std::vector<unsigned int> chunks;
    int pad48[4];
    std::vector<unsigned int> field58;
    int pad68[3];
};
}

// FUNCTION: 0x005556F0
GraphicsStructures::Mesh::Mesh(int flag)
    : Multithreading::SynchSafePointerList<GraphicsStructures::Mesh>(),
      name(),
      unk24(1),
      ownsDeviceBuffers(flag),
      deviceBuffer0(0),
      deviceBuffer1(0),
      chunks(0),
      field58(0)
{
}
