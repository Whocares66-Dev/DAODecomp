#include <windows.h>

void operator delete(void* p) throw();

namespace std {
struct wstring {
    int pad[7];
    wstring& assign(const wstring& right, unsigned off, unsigned count);
    ~wstring() throw() {
        if ((unsigned)pad[6] >= 16) {
            operator delete((void*)pad[1]);
        }
    }
};
}

namespace Graphics {
class MaterialArtTexture {
public:
    MaterialArtTexture();
    virtual ~MaterialArtTexture();
    virtual void GetMemoryFootprint(unsigned int* own, unsigned int* children);
    virtual void GetType();
    virtual void SetStage();
    virtual void SetSamplerName(void* name);
private:
    int pad0[4];
    std::wstring samplerName;
};
}

struct ECNameKey {
    std::wstring FUN_004C3AE0();
};

// FUNCTION: 0x0050F3B0
void Graphics::MaterialArtTexture::SetSamplerName(void* name)
{
    this->samplerName.assign(((ECNameKey*)name)->FUN_004C3AE0(), 0, 0xffffffff);
}
