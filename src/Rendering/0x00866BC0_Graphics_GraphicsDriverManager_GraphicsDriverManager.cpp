namespace std {
template <class T>
struct vector {
    int unk0, unk4, unk8, unkC;
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

namespace Graphics {

class IExternalDeviceCaps {
public:
    virtual ~IExternalDeviceCaps() {}
};

class ExternalDeviceCaps : public IExternalDeviceCaps {
public:
    virtual ~ExternalDeviceCaps() {}
    std::vector<void*> vecA;
    std::vector<void*> vecB;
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
};

// FUNCTION: 0x00866BC0
GraphicsDriverManager::~GraphicsDriverManager() {
}

}
