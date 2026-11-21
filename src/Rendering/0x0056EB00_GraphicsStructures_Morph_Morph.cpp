namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    int pad[7];
};
template<class T> class vector {
public:
    vector(unsigned int count);
    ~vector();
    int pad[4];
};
template<class A, class B> struct pair {
    pair();
    pair(const pair&);
    ~pair();
    int pad[0x14];
};
}

namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint();
    virtual void GetMemoryFootprint(int* a, int* b) = 0;
};
}

namespace Multithreading {
class SynchSafePointerListBase {
public:
    SynchSafePointerListBase();
    virtual ~SynchSafePointerListBase();
    virtual bool IsUnreferenced();
    int unk4[3];
    unsigned strongCount;
    int mutexPad[4];
    int unk28[5];
};

template<class T> class SynchSafePointerList : public virtual SynchSafePointerListBase {
public:
    SynchSafePointerList();
    ~SynchSafePointerList();
};
}

template<class T> class StringMap {
public:
    StringMap(T init);
    ~StringMap();
    int pad[(sizeof(T) == 0x24 ? 0x68 : 0x94) / 4];
};

namespace GraphicsStructures {
class Morph : public virtual Multithreading::SynchSafePointerList<Morph> {
public:
    class NodeInfo : public Graphics::IMemoryFootprint {
    public:
        NodeInfo() { unk4 = 0; unk8 = 0; unkC = 0; unk10 = 0; unk14 = 0; unk18 = 0; unk1C = 1; unk20 = 0; }
        virtual ~NodeInfo();
        virtual void GetMemoryFootprint(int* a, int* b);
        volatile float unk4, unk8; float unkC;
        void* unk10;
        int unk14, unk18;
        unsigned char unk1C;
        int unk20;
    };
    Morph(void* manager);
    virtual ~Morph();
    virtual void GetMemoryFootprint(int* a, int* b);

    std::wstring name;
    StringMap<NodeInfo> info;
    void* manager;
    std::vector<std::wstring> v90;
    std::vector<std::wstring> vA0;
    StringMap<std::pair<int, int> > mapB0;
};
}

// FUNCTION: 0x0056EB00
GraphicsStructures::Morph::Morph(void* manager)
    : Multithreading::SynchSafePointerList<GraphicsStructures::Morph>(),
      name(),
      info(NodeInfo()),
      manager(manager),
      v90(0),
      vA0(0),
      mapB0(std::pair<int, int>())
{
}





