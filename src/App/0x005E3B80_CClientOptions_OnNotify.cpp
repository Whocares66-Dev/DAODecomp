#include "Graphics/GraphicsDriver.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "Messages/MessageObserver.h"  // verified class header (tools/adopt.py)

#include "CClientOptions.h"

namespace Input {
void __cdecl SetPerformActionKeys();
}

// FUNCTION: 0x005E3B80
void Messages::MessageObserver::OnNotify(void* observable)
{
    if (observable == ((char*)this + 8) + 0x488) {
        if (D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver() != 0) {
            D3DDriver::D3DGraphicsDriverManager* m = D3DDriver::D3DGraphicsDriverManager::Get();
            m->GetCurrentDriver()->ApplyBrightnessContrastGamma(0.0f, 0.0f, ((CClientOptions*)(((char*)this + 8) - 8))->GetGamma());
            return;
        }
    }
    else {
        if (observable == ((char*)this + 8) + 0x8b8) {
            ((CClientOptions*)(((char*)this + 8) - 8))->BuildRefreshRateChoices();
            return;
        }
        if (observable == ((char*)this + 8) + 0x348) {
            Input::SetPerformActionKeys();
        }
    }
}
