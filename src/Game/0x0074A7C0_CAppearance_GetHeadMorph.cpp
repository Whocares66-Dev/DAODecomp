namespace std {
class wstring {
public:
    int pad0[5];
    unsigned int size;   // +0x14
    int res;             // +0x18
};
}

namespace Multithreading {
class SynchSafePointer {
public:
    void* target;
    unsigned int unk4;
    void Release();
    ~SynchSafePointer() { Release(); }
};
}

namespace GraphicsStructures {
class GraphicsStructuresManager {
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
    virtual Multithreading::SynchSafePointer Load(std::wstring* name);
    static GraphicsStructuresManager* Get();
};
Multithreading::SynchSafePointer CreateWithRenderDevice(std::wstring* name);
}

class ResourceHandle {
public:
    void operator=(const Multithreading::SynchSafePointer& p);
};

class CAppearance {
public:
    char pad0[0x1C8];
    std::wstring headMorphName;                 // +0x1C8
    Multithreading::SynchSafePointer morphRef;  // +0x1E4

    void* GetHeadMorph(bool loadNow);
};

// FUNCTION: 0x0074A7C0
void* CAppearance::GetHeadMorph(bool loadNow)
{
    if (morphRef.target == 0 && headMorphName.size != 0) {
        if (loadNow) {
            GraphicsStructures::GraphicsStructuresManager* mgr = GraphicsStructures::GraphicsStructuresManager::Get();
            ((ResourceHandle*)&morphRef)->operator=(mgr->Load(&headMorphName));
        } else {
            ((ResourceHandle*)&morphRef)->operator=(GraphicsStructures::CreateWithRenderDevice(&headMorphName));
        }
    }
    return &morphRef;
}
