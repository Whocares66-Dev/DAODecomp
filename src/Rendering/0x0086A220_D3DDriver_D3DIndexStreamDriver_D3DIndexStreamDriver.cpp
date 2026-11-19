#include <intrin.h>
#include <string.h>
struct IDirect3DIndexBuffer9;

void* operator_new(unsigned int size);

namespace General {
class Token {
public:
    virtual ~Token() {}
};
}

namespace Graphics {
struct IMemoryFootprintData {
    IMemoryFootprintData() {
        flag = true;
        fp10 = 0;
        fpC = 0;
        fp8 = 0;
    }
    int fp4;
    int fp8;
    int fpC;
    int fp10;
    bool flag;
    char pad0[3];
    unsigned int length;
    unsigned int format;
};

class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint() {}
    IMemoryFootprintData data;
};
}

namespace D3DDriver {
class D3DGraphicsDriver;

class D3DResetable {
public:
    D3DResetable(D3DGraphicsDriver* driver);
    virtual ~D3DResetable();
    char pad0[8];
};

class D3DIndexStream : public General::Token, public Graphics::IMemoryFootprint {
public:
    D3DIndexStream(unsigned int len, unsigned int fmt) {
        data.length = len;
        data.format = fmt;
    }
};

class D3DIndexStreamDriver : public D3DIndexStream, public D3DResetable {
public:
    D3DIndexStreamDriver(IDirect3DIndexBuffer9* buffer, unsigned int size, unsigned int usageFlags,
                         unsigned int fmt, const void* initial, D3DGraphicsDriver* driver);
    virtual ~D3DIndexStreamDriver();
    bool locked;                        // 0x30
    char pad1[3];
    IDirect3DIndexBuffer9* indexBuffer; // 0x34
    unsigned int usage;                 // 0x38
    void* shadowCopy;                   // 0x3C
    int shadow40;
    int shadow44;
    int shadow48;
};
}

// FUNCTION: 0x0086A220
D3DDriver::D3DIndexStreamDriver::D3DIndexStreamDriver(IDirect3DIndexBuffer9* buffer, unsigned int size, unsigned int usageFlags,
                                                      unsigned int fmt, const void* initial, D3DGraphicsDriver* driver)
    : D3DIndexStream(size, fmt), D3DResetable(driver)
{
    locked = false;
    indexBuffer = buffer;
    usage = usageFlags;
    void* dst = operator_new(size);
    shadowCopy = dst;
    if (initial != 0) {
        memcpy(dst, initial, size);
        data.flag = false;
    } else {
        memset(dst, 0, size);
    }
    data.fp4 = 10;
    shadow40 = 0;
    shadow44 = 0;
    shadow48 = 0;
}
