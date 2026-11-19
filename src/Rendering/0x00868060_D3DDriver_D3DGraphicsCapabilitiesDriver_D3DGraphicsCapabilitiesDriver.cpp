// Candidate for 0x00868060 D3DDriver::D3DGraphicsCapabilitiesDriver::~D3DGraphicsCapabilitiesDriver.

namespace Graphics {
class GraphicsCapabilitiesDriver {
public:
    virtual ~GraphicsCapabilitiesDriver() {}
    virtual void vf04() = 0;
    virtual void IsShaderModel() = 0;
    virtual void SupportsShaderModel() = 0;
    virtual void vf10() = 0;
    virtual void vf14() = 0;
    int pad04[6];
};
}

namespace D3DDriver {
class D3DResetable {
public:
    virtual ~D3DResetable();
    virtual void ReleaseForReset();
    virtual void OnDeviceReset() = 0;
    virtual void OnDeviceLost() = 0;
    virtual void IsLost();
    int unk04;
    bool lost;
    bool registered;
};

class D3DGraphicsCapabilitiesDriver : public Graphics::GraphicsCapabilitiesDriver, public D3DDriver::D3DResetable {
public:
    virtual ~D3DGraphicsCapabilitiesDriver();
    virtual void vf04();
    virtual void IsShaderModel();
    virtual void SupportsShaderModel();
    virtual void vf10();
    virtual void vf14();
    virtual void OnDeviceReset();
    virtual void OnDeviceLost();
    int gpuCount;
    int vendor;
    int driver;
    char caps[0x130];
};
}

// FUNCTION: 0x00868060
D3DDriver::D3DGraphicsCapabilitiesDriver::~D3DGraphicsCapabilitiesDriver() {}
