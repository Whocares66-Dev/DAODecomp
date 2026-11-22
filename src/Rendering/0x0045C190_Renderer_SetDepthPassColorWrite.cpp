#define DAO_EXTERNAL_WSTRING_OPERATIONS
#include "Graphics/MaterialStateManager.h"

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
            Multithreading::SynchSafePointer<Graphics::MaterialState> local = Graphics::MaterialStateManager::Get()->FindOrLoad((ECBase::ECString*)name);
            if (local.raw != 0) {
                Graphics::DeviceStatePair* d = local.GetDword_0x0()->FindDeviceState(0x20);
                if (d != 0) {
                    d->second = g_depthPassColorWrite ? 0xf : 0;
                }
            }
        }
    }
}
