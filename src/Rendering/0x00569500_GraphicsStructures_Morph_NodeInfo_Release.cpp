namespace ECMemory {
void __cdecl Free(void* p);
}

namespace Graphics {
class SubmitDriver {
public:
    virtual void unk0();
    virtual void unk1();
    virtual void unk2();
    virtual void unk3();
    virtual void unk4();
    virtual void unk5();
    virtual void unk6();
    virtual void unk7();
    virtual void unk8();
    virtual void unk9();
    virtual void unk10();
    virtual void unk11();
    virtual void unk12();
    virtual void unk13();
    virtual void unk14();
    virtual void unk15();
    virtual void unk16();
    virtual void unk17();
    virtual void unk18();
    virtual void unk19();
    virtual void unk20();
    virtual void unk21();
    virtual void unk22();
    virtual void ReleaseResource(void* r);
};
void* __cdecl GetSubmitDriver();

class DeletableObj {
public:
    virtual ~DeletableObj();
};
}

namespace GraphicsStructures {
namespace Morph {
class NodeInfo {
public:
    virtual ~NodeInfo();
    float unk4;
    float unk8;
    float unkC;
    void* unk10;
    void* unk14;
    int unk18;
    bool unk1C;
    Graphics::DeletableObj* unk20;

    void Release(int releaseGpu);
};
}
}

// FUNCTION: 0x00569500
namespace GraphicsStructures {
namespace Morph {
void NodeInfo::Release(int releaseGpu)
{
    if (unk14 != 0) {
        ECMemory::Free(unk14);
        unk14 = 0;
    }
    if (unk10 != 0 && releaseGpu != 0) {
        Graphics::SubmitDriver* d = (Graphics::SubmitDriver*)Graphics::GetSubmitDriver();
        d->ReleaseResource(unk10);
        unk10 = 0;
    }
    if (unk20 != 0) {
        delete unk20;
        unk20 = 0;
    }
    unkC = unk8 = unk4 = 0.0f;
    *(void* volatile*)&unk10 = 0;
    *(void* volatile*)&unk14 = 0;
    *(int volatile*)&unk18 = 0;
    *(Graphics::DeletableObj* volatile*)&unk20 = 0;
    *(bool volatile*)&unk1C = true;
}
}
}
