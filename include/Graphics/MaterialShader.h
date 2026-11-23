#pragma once
#include "Graphics/IMemoryFootprint.h"
namespace std {
struct wstring {
    int pad[5];
    wstring(const wstring& other);
    ~wstring();
};
}
namespace Graphics {
inline IMemoryFootprint::~IMemoryFootprint() {}

class MaterialShader : public Graphics::IMemoryFootprint {
public:
    std::wstring name;
    int pad18[2];
    int field20;
    int pad24;
    unsigned char flag28;
    int serial2c;
    static int s_nextSerial;
    MaterialShader(std::wstring* n, int kind);
    virtual void Bind() = 0;
    virtual void IsValid() = 0;
    virtual void GetTechnique();
    virtual ~MaterialShader();
};
}
