// Candidate for 0x00867FB0 D3DDriver::D3DGraphicsCapabilitiesDriver::D3DGraphicsCapabilitiesDriver.

class D3DGraphicsDriver;

namespace Graphics {
class GraphicsCapabilitiesDriver {
public:
    GraphicsCapabilitiesDriver() {
        unk0C = 0x1000;
        unk08 = 0x1000;
        unk04 = 0x1000;
        gpuCount = 1;
        vendor = 2;
        unk14 = 0;
    }
    virtual ~GraphicsCapabilitiesDriver() {}
    virtual void vf04() = 0;
    virtual void IsShaderModel() = 0;
    virtual void SupportsShaderModel() = 0;
    virtual void vf10() = 0;
    virtual void vf14() = 0;
    int unk04;
    int unk08;
    int unk0C;
    int gpuCount;
    unsigned char unk14;
    unsigned char pad15[3];
    int vendor;
};
}

namespace D3DDriver {
class D3DResetable {
public:
    D3DResetable(D3DGraphicsDriver* driver);
    virtual ~D3DResetable();
    virtual void ReleaseForReset();
    virtual void OnDeviceReset() = 0;
    virtual void OnDeviceLost() = 0;
    virtual void IsLost();
    D3DGraphicsDriver* driver;
    bool lost;
    bool registered;
};

class D3DGraphicsCapabilitiesDriver : public Graphics::GraphicsCapabilitiesDriver, public D3DDriver::D3DResetable {
public:
    D3DGraphicsCapabilitiesDriver(D3DGraphicsDriver* driver);
    virtual ~D3DGraphicsCapabilitiesDriver();
    virtual void vf04();
    virtual void IsShaderModel();
    virtual void SupportsShaderModel();
    virtual void vf10();
    virtual void vf14();
    virtual void OnDeviceReset();
    virtual void OnDeviceLost();
    unsigned char caps[0x130];
    unsigned char unk158;
};
}

// FUNCTION: 0x00867FB0
D3DDriver::D3DGraphicsCapabilitiesDriver::D3DGraphicsCapabilitiesDriver(D3DGraphicsDriver* driver)
    : D3DResetable(driver)
{
    unk158 = 0;
}
