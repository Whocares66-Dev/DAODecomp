namespace std {
template<class T> struct vector {
    int pad[4];
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

namespace Multithreading {
template<class T> struct SynchSafePointer {
    int pad[2];
    void Release();
    ~SynchSafePointer() { Release(); }
};
}

namespace Renderer {
class LightGroup {
public:
    int pad[4];
    ~LightGroup();
};

class LightState : public LightGroup {
public:
    LightGroup staticGroup;                  // +0x10
    LightGroup probeGroup;                   // +0x20
    LightGroup ambientGroup;                 // +0x30
    char pad40[0xd0];                        // +0x40 lightParams
    void* currentProbe;                      // +0x110
    Multithreading::SynchSafePointer<int> envMapHandle; // +0x114
    std::vector<void*> vecTail;              // +0x11c
    char pad12c[0xd8];                       // +0x12c
    float unk204;                            // +0x204
    ~LightState();
};
}

// FUNCTION: 0x0046B040
Renderer::LightState::~LightState()
{
    unk204 = 0.0f;
}
