namespace std {
class wstring {
public:
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace Graphics {
class MaterialState;
}

namespace Multithreading {
__declspec(align(8)) class SynchSafePointer {
public:
    void* target;
    void Release();
    Graphics::MaterialState* GetDword_0x0(int a);
    ~SynchSafePointer() { Release(); }
};
}

namespace Graphics {
class DeviceState {
public:
    int unk0;
    int colorWriteMask;
};

class MaterialState {
public:
    DeviceState* FindDeviceState();
};

class MaterialStateManager {
public:
    static MaterialStateManager* Get();
    Multithreading::SynchSafePointer FindOrLoad(std::wstring* name);
};
}

extern unsigned char g_depthPassColorWrite;

class Renderer {
public:
    static void __cdecl SetDepthPassColorWrite(unsigned char enable);
};

// FUNCTION: 0x0045C190
void __cdecl Renderer::SetDepthPassColorWrite(unsigned char enable)
{
    if (g_depthPassColorWrite != enable) {
        g_depthPassColorWrite = enable;
        static std::wstring s_stateNames[3] = {
            std::wstring(L"DepthPass.sta"),
            std::wstring(L"ColorDepthPass.sta"),
            std::wstring(L"ColorDepthPassTwoSided.sta"),
        };
        std::wstring* name = s_stateNames;
        for (int i = 3; i != 0; name++, --i) {
            Multithreading::SynchSafePointer local = Graphics::MaterialStateManager::Get()->FindOrLoad(name);
            if (local.target != 0) {
                Graphics::DeviceState* d = local.GetDword_0x0(0x20)->FindDeviceState();
                if (d != 0) {
                    d->colorWriteMask = g_depthPassColorWrite ? 0xf : 0;
                }
            }
        }
    }
}
