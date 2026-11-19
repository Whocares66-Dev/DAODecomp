#include <windows.h>

namespace std {
struct wstring {
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace Graphics {
class ICamera {
public:
    virtual ~ICamera() {}
};

struct SubmitDriver {
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7();
    virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11(); virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15();
    virtual void SetViewport(void* viewport);
};
SubmitDriver* GetSubmitDriver();
}

namespace Renderer {
struct ICameraData {
    virtual ~ICameraData() {}
};

class ICameraInternal : public Graphics::ICamera {
public:
    virtual ~ICameraInternal();
    void* viewport;
    ICameraData* data;
    int pad0C[(0x100 - 0x0C) / 4];
    std::wstring name;
};
}

// FUNCTION: 0x004657D0
Renderer::ICameraInternal::~ICameraInternal()
{
    if (data) {
        delete data;
    }
    Graphics::GetSubmitDriver()->SetViewport(viewport);
}
