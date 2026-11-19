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
};
}
}

// FUNCTION: 0x005690B0
namespace GraphicsStructures {
namespace Morph {
void NodeInfo::GetMemoryFootprint(int* a, int* b)
{
    int* pa = a;
    if (unk10 != 0) {
        reinterpret_cast<Graphics::IMemoryFootprint*>(reinterpret_cast<char*>(unk10) + 4)->GetMemoryFootprint(pa, b);
    } else {
        *pa = 0;
        *b = 0;
    }
    *pa = *pa + ((unk14 != 0) ? 0x18 : 0) + 0x24;
}
}
}
