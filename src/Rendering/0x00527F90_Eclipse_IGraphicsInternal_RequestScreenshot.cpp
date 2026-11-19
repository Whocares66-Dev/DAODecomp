namespace std {
struct wstring {
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
    void operator=(const wstring& other);
};
}

namespace Renderer {
class Renderer {
public:
    void QueueScreenshot(void* param);
};
}

struct ScreenshotRequest {
    std::wstring name;
    char pad0[0x2c - 0x1c];
    int f2c;
    int f30;
    int f34;
};

namespace Eclipse {
class IGraphicsInternal {
public:
    char pad0[0x5C];
    Renderer::Renderer* renderer;
    char pad1[0x12C - 0x60];
    std::wstring screenshotName;
    int f148;
    int f14C;
    int f150;
    unsigned char hideInterface;

    void RequestScreenshot(void* request, bool deferred, bool hideInterfaceArg);
};
}

// FUNCTION: 0x00527F90
void Eclipse::IGraphicsInternal::RequestScreenshot(void* request, bool deferred, bool hideInterfaceArg)
{
    if (deferred || hideInterfaceArg) {
        screenshotName.operator=(*(const std::wstring*)request);
        ScreenshotRequest* r = (ScreenshotRequest*)request;
        f148 = r->f2c;
        f14C = r->f30;
        f150 = r->f34;
        hideInterface = hideInterfaceArg;
    }
    else {
        Renderer::Renderer* r = renderer;
        if (r != 0)
            r->QueueScreenshot(request);
    }
}
