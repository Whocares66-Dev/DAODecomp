#pragma once
namespace std {
template <class T> struct vector {
    int unk0, unk4, unk8, unkC;
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}
class IExternalDeviceCaps {
public:
    virtual ~IExternalDeviceCaps() {}
    virtual void vf4() = 0;
    virtual void vf8() = 0;
    virtual void vfC() = 0;
};
namespace Graphics {
class ExternalDeviceCaps : public IExternalDeviceCaps {
public:
    virtual ~ExternalDeviceCaps() {}
    virtual void vf4();
    virtual void vf8();
    virtual void vfC();
    std::vector<void*> vecA;
    std::vector<void*> vecB;
    int unk24;
};
class GraphicsDriverManager {
public:
    virtual ~GraphicsDriverManager();
    virtual void AcquireGraphicsDriver() = 0;
    virtual void ReleaseDriver() = 0;
    virtual void Initialize() = 0;
    virtual void Shutdown();
    virtual void vf14() = 0;
    virtual void DestroyDriver() = 0;
    virtual void GetCurrentDriver() = 0;
    virtual void BuildExternalDeviceCaps();
    virtual void vf24();
    ExternalDeviceCaps caps;
    int direct3D9;
    int capabilitiesManager;
};
}
