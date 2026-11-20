void operator delete(void* p) throw();

namespace std {
template<class T> class vector {
public:
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    int pad[4];
};
}

namespace D3DDriver {
class ShaderParameter;
class ShaderConstant;

class ComObject {
public:
    virtual void vf00();
    virtual void vf04();
    virtual unsigned long __stdcall Release();
};

class WStrRaw {
public:
    void* ptr;
    int a4, a8, aC;
    int size;
    unsigned cap;
    int a18;
    ~WStrRaw() {
        if (cap >= 0x10) {
            void* p = ptr;
            operator delete(p);
        }
        cap = 0xf;
        size = 0;
        *(volatile char*)&ptr = 0;
    }
};
}

namespace General {
class Token {
public:
    virtual ~Token() {}
    int unk4;
};
}

namespace D3DDriver {
class D3DResetable {
public:
    virtual void vf00();
    ~D3DResetable();
    int unk4;
};

class D3DPixelShader : public General::Token, public D3DResetable {
public:
    virtual ~D3DPixelShader();
    int pad10;
    ComObject* compiledCode;   // +0x14
    ComObject* shader;         // +0x18
    int pad1C[3];
    std::vector<ShaderParameter> parameters;  // +0x28
    int pad38;
    WStrRaw str3C;
    WStrRaw str58;
    WStrRaw str74;
    void* bytecodeCopy;        // +0x90
    std::vector<ShaderConstant> constants;    // +0x94
};
}

// FUNCTION: 0x00873330
D3DDriver::D3DPixelShader::~D3DPixelShader()
{
    if (compiledCode != 0) {
        while (compiledCode->Release() > 0) {
        }
    }
    if (shader != 0) {
        while (shader->Release() > 0) {
        }
    }
    if (bytecodeCopy != 0) {
        operator delete(bytecodeCopy);
        bytecodeCopy = 0;
    }
}
