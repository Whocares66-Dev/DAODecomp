#include "Graphics/GraphicsDriver.h"
#include "GraphicsStructures/SpeedTreeForest.h"

namespace Graphics {
void* __cdecl GetCurrentDriver();
}

class VirtualSink {
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02(int count);
};

// FUNCTION: 0x00533080
void GraphicsStructures::SpeedTreeForest::SetStaticBillboards(bool enable)
{
    if (this->sink != 0) {
        if (this->unk34 != enable) {
            this->unk34 = enable;
            if (enable) {
                Graphics::GraphicsDriver* drv = (Graphics::GraphicsDriver*)Graphics::GetCurrentDriver();
                void* indices = drv->LockBuffer(this->unk5E4, 0, 0, 1);
                void* vertices = drv->LockBuffer(this->unk5E0, 0, 0, 1);
                this->FillStaticBillboards(vertices, indices);
                drv->UnlockBuffer(this->unk5E0);
                drv->UnlockBuffer(this->unk5E4);
                ((VirtualSink*)this->sink)->vf02(this->unk30 * 6);
            }
        }
    }
}