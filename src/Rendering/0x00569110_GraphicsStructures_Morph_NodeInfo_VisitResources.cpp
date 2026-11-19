namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint();
    virtual void GetMemoryFootprint(int* a, int* b) = 0;
};
class IResourceVisitable {
public:
    virtual ~IResourceVisitable();
    virtual void unk1();
    virtual void unk2();
    virtual void unk3();
    virtual void unk4();
    virtual void VisitResources(void* visitor);
};
}

namespace GraphicsStructures {
namespace Morph {
class NodeInfo : public Graphics::IMemoryFootprint {
public:
    virtual ~NodeInfo();
    virtual void GetMemoryFootprint(int* a, int* b);
    float unk4;
    float unk8;
    float unkC;
    Graphics::IResourceVisitable* unk10;
    int unk14;
    int unk18;
    bool unk1C;
    int unk20;

    void VisitResources(void* visitor);
};
}
}

// FUNCTION: 0x00569110
namespace GraphicsStructures {
namespace Morph {
void NodeInfo::VisitResources(void* visitor)
{
    if (unk10 != 0)
        unk10->VisitResources(visitor);
}
}
}
