#include "Graphics/GraphicsDriver.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "GraphicsStructures/SpeedTreeInstance.h"
#include "GraphicsStructures/SpeedTreeForest.h"
class VirtualSink { public: virtual void vf00(); virtual void vf04(); virtual void vf02(int count); };
class Obj5F0 { public: virtual ~Obj5F0(); virtual void vf04(); virtual void vf08(VirtualSink*,void*,int); };

namespace GraphicsStructures {
__declspec(noinline) void SpeedTreeInstance::WriteBillboardLod(void* vertices)
{
    float* v = (float*)vertices;
    v[0x1C / 4] = billboardFade;
    v[0x6C / 4] = billboardFade;
    v[0xBC / 4] = billboardFade;
    v[0x10C / 4] = billboardFade;
}
}

extern bool g_captureMovie;
extern bool g_inUmbraDepthPass;

// FUNCTION: 0x00532A50
void GraphicsStructures::SpeedTreeForest::DrawBillboards(void* context, bool perFrame)
{
    if (g_captureMovie) {
        return;
    }
    if (g_inUmbraDepthPass) {
        return;
    }
    if (this->sink == 0) {
        return;
    }
    int count = 0;
    if (perFrame) {
        for (unsigned int i = 0; i < GetModelGroupCount(); ++i) {
            ModelGroup* g = GetModelGroupAt(i);
            if (*(unsigned char*)((char*)g->model + 0xD58) == 0) {
                count += g->thirdList.InlineSize();
            }
        }
        if (count > 0) {
            D3DDriver::D3DGraphicsDriverManager* mgr = D3DDriver::D3DGraphicsDriverManager::Get();
            Graphics::GraphicsDriver* dev = mgr->GetCurrentDriver();
            if (this->unk5E4 != 0) {
                unsigned short* out = (unsigned short*)dev->LockBuffer(this->unk5E4, 0, count * 12, 1);
                int ib = (int)dev->LockBuffer(this->unk5E0, 0, 0, 1);
                for (unsigned int k = 0; k < GetModelGroupCount(); ++k) {
                    ModelGroup* g = GetModelGroupAt(k);
                    if (*(unsigned char*)((char*)g->model + 0xD58) == 0) {
                        SpeedTreeInstance** begin;
                        SpeedTreeInstance** end;
                        g->thirdList.GetRange(&begin, &end);

                        SpeedTreeInstance** pEnd = end;
                        while (begin < pEnd) {
                            unsigned short v = (*begin)->billboardId;
                            *out++ = v;
                            *out++ = v + 1;
                            *out++ = v + 2;
                            *out++ = v;
                            *out++ = v + 2;
                            *out++ = v + 3;
                            (*begin)->WriteBillboardLod((void*)((unsigned int)v * 0x50 + ib));
                            ++begin;
                        }
                    }
                }
                dev->UnlockBuffer(this->unk5E0);
                dev->UnlockBuffer(this->unk5E4);
            }
        }
    }
    else {
        count = this->unk30;
    }
    if (0 < count) {
        ((VirtualSink*)sink)->vf02(count * 6);
        ((Obj5F0*)unk5F0)->vf08((VirtualSink*)sink, context, 1);
    }
}