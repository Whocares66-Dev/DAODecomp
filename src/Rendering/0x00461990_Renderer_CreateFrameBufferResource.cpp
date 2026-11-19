namespace std {
class wstring {
public:
    wchar_t pad[14];
    wstring(const wchar_t* s);
    ~wstring();
};
}

class Renderer {
public:
    class FBRenderTargetResource {
    public:
        int pad[0x78 / 4];
        FBRenderTargetResource(const std::wstring& name);
    };
    class FBBackbufferResource {
    public:
        int pad[0x30 / 4];
        FBBackbufferResource(const std::wstring& name, int sizeClass);
    };
    class FBTextureResource {
    public:
        int pad[0x50 / 4];
        FBTextureResource(const std::wstring& name);
    };
    class FBFloat32Resource {
    public:
        int pad[0x58 / 4];
        FBFloat32Resource(const std::wstring& name);
    };
    class FBVector4fResource {
    public:
        int pad[0x3c / 4];
        FBVector4fResource(const std::wstring& name);
    };
    class FBEclipseResource {
    public:
        int pad[0x40 / 4];
        FBEclipseResource(const std::wstring& name);
    };

    static void* __cdecl CreateFrameBufferResource(const wchar_t* name, int kind);
};

// FUNCTION: 0x00461990
void* __cdecl Renderer::CreateFrameBufferResource(const wchar_t* name, int kind)
{
    void* pvVar2 = 0;
    if (name != 0) {
        std::wstring s(name);
        switch (kind) {
        case 0: {
            FBRenderTargetResource* r = new FBRenderTargetResource(s);
            pvVar2 = r;
            break;
        }
        case 2: {
            FBTextureResource* r = new FBTextureResource(s);
            pvVar2 = r;
            break;
        }
        case 3: {
            FBFloat32Resource* r = new FBFloat32Resource(s);
            pvVar2 = r;
            break;
        }
        case 4: {
            FBVector4fResource* r = new FBVector4fResource(s);
            pvVar2 = r;
            break;
        }
        case 5: {
            FBEclipseResource* r = new FBEclipseResource(s);
            pvVar2 = r;
            break;
        }
        case 1: {
            FBBackbufferResource* r = new FBBackbufferResource(s, 1);
            pvVar2 = r;
            break;
        }
        }
    }
    return pvVar2;
}
