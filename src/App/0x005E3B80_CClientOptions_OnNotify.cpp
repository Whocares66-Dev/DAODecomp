#include "Messages/MessageObserver.h"  // verified class header (tools/adopt.py)
namespace Graphics {
class GraphicsDriver {
public:
    void ApplyBrightnessContrastGamma(float brightness, float contrast, float gamma);
};
}

namespace D3DDriver {
class D3DGraphicsDriverManager {
public:
    static D3DGraphicsDriverManager* Get();
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual Graphics::GraphicsDriver* Slot7();
};
}

class CClientOptions {
public:
    float GetGamma();
    void BuildRefreshRateChoices();
};

namespace Input {
void __cdecl SetPerformActionKeys();
}

// FUNCTION: 0x005E3B80
void Messages::MessageObserver::OnNotify(void* observable)
{
    if (observable == ((char*)this + 8) + 0x488) {
        if (D3DDriver::D3DGraphicsDriverManager::Get()->Slot7() != 0) {
            D3DDriver::D3DGraphicsDriverManager* m = D3DDriver::D3DGraphicsDriverManager::Get();
            m->Slot7()->ApplyBrightnessContrastGamma(0.0f, 0.0f, ((CClientOptions*)(((char*)this + 8) - 8))->GetGamma());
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
