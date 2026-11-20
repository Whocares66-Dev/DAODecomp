#include <d3d9.h>

namespace ECMemory {
void __cdecl operator_delete(void* p) throw();
}

namespace D3DDriver {
class D3DGraphicsDriver;
class D3DStateCache;
class ShaderParameter;
class ShaderConstant;
}

namespace std {
template<class T> struct vector {
    int pad[4];
    void _Tidy() throw();
    ~vector() throw() { _Tidy(); }
};
template<> struct vector<D3DDriver::ShaderParameter> {
    int pad[5];
    void _Tidy() throw();
    ~vector() throw() { _Tidy(); }
};
}

namespace General {
class Token {
public:
    virtual ~Token() {}
};
}

namespace Graphics {
class Shader : public General::Token {
public:
    virtual ~Shader() {}
};
class VertexShader : public Graphics::Shader {
public:
    int unk04;
};
}

namespace D3DDriver {
class D3DResetable {
public:
    virtual ~D3DResetable();
    virtual void ReleaseForReset();
    virtual void OnDeviceReset(IDirect3DDevice9* device);
    virtual void OnDeviceLost(int unused);
    virtual void IsLost();
    D3DGraphicsDriver* driver;
    bool lost;
    bool registered;
};

struct StrStub {
    void* ptr;
    int pad4[3];
    unsigned int size;
    unsigned int cap;
    int pad18;
    ~StrStub() throw() {
        if (cap >= 0x10) {
            void* p = ptr;
            ECMemory::operator_delete(p);
        }
        cap = 0xf;
        size = 0;
        *(volatile char*)&ptr = 0;
    }
};

class D3DVertexShader : public Graphics::VertexShader, public D3DResetable {
public:
    virtual ~D3DVertexShader();
    virtual void OnDeviceReset(IDirect3DDevice9* device);
    virtual void OnDeviceLost(int unused);
    IUnknown* unk14;
    IDirect3DDevice9* device;
    int pad1C[2];
    D3DStateCache* stateCache;
    std::vector<ShaderParameter> params;
    StrStub str3C;
    StrStub str58;
    void* bytecodeCopy;
    std::vector<ShaderConstant> constants;
};
}

// FUNCTION: 0x008742D0
D3DDriver::D3DVertexShader::~D3DVertexShader()
{
    if (unk14 != 0) {
        while (unk14->Release() > 0) {
        }
    }
    if (device != 0) {
        while (device->Release() > 0) {
        }
    }
    if (bytecodeCopy != 0) {
        ECMemory::operator_delete(bytecodeCopy);
        bytecodeCopy = 0;
    }
}

