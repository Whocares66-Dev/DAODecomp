#include "ECBase/ECString.h"
#include <vector>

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
        static ECBase::ECString s_stateNames[3] = {
            ECBase::ECString(L"DepthPass.sta"),
            ECBase::ECString(L"ColorDepthPass.sta"),
            ECBase::ECString(L"ColorDepthPassTwoSided.sta"),
        };
        ECBase::ECString* name = s_stateNames;
        for (int i = 3; i != 0; name++, --i) {
            Multithreading::SynchSafePointer<Graphics::MaterialState> local = Graphics::MaterialStateManager::Get()->FindOrLoad((ECBase::ECString*)name);
            if (local.target != 0) {
                Graphics::DeviceStatePair* d = local.Get()->FindDeviceState(0x20);
                if (d != 0) {
                    d->second = g_depthPassColorWrite ? 0xf : 0;
                }
            }
        }
    }
}
