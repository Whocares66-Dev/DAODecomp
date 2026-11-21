#pragma once

namespace D3DDriver {
class D3DGraphicsDriver;
class D3DTextureMixIn {
public:
    virtual void _purecall() = 0;
    virtual ~D3DTextureMixIn();
    D3DGraphicsDriver* driver;
    int* unk2c;
};
}
