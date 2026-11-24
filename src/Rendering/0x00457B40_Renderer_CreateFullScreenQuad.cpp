// Candidate for 0x00457B40 Renderer::CreateFullScreenQuad.

#include "GraphicsStructures/VertexElement.h"  // verified class header (tools/adopt.py)
#include "Renderer/FrameBufferEffects.h"  // verified class header (tools/adopt.py)
// FUNCTION: 0x00457B40
void Renderer::CreateFullScreenQuad()
{
    if ((int)FrameBufferEffects::s_fullScreenQuad == 0) {
        float v[20];
        GraphicsStructures::VertexElement elems[3];
        int zero = 0;
        elems[0].unk8 = 2;
        elems[0].usage = zero;
        elems[0].unk14 = zero;
        elems[0].unk4 = zero;
        elems[0].stream = zero;
        elems[0].usageIndex = zero;
        elems[1].unk8 = 1;
        elems[1].usage = 5;
        elems[1].unk4 = 0xc;
        elems[1].unk14 = zero;
        elems[1].stream = zero;
        elems[1].usageIndex = zero;
        elems[2].stream = -1;

        struct { unsigned int x,y,z; } dims;
        ((void (__thiscall*)(Graphics::GraphicsDriver*, int*))(*(void***)FrameBufferEffects::s_driver)[0x18 / 4])(FrameBufferEffects::s_driver, (int*)&dims);
        float fw = (float)dims.x;
        float halfW = (float)(0.5 / fw);
        float fh = (float)dims.y;
        float halfH = (float)(0.5 / fh);
        v[0] = -(1.0f / fw + 1.0f);
        v[1] = 1.0f / fh + 1.0f;
        v[2] = 0.0f;
        v[3] = halfW;
        v[4] = halfH;
        v[5] = -(1.0f / fw + 1.0f);
        v[6] = -(1.0f / fh + 1.0f);
        v[7] = 0.0f;
        v[8] = halfW;
        v[9] = halfH + 1.0f;
        v[10] = 1.0f / fw + 1.0f;
        v[11] = 1.0f / fh + 1.0f;
        v[12] = 0.0f;
        v[13] = halfW + 1.0f;
        v[14] = halfH;
        v[15] = 1.0f / fw + 1.0f;
        v[16] = -(1.0f / fh + 1.0f);
        v[17] = 0.0f;
        v[18] = halfW + 1.0f;
        v[19] = halfH + 1.0f;

        void* vb = ((void* (__thiscall*)(Graphics::GraphicsDriver*, float*, int, int, int, int, int))(*(void***)FrameBufferEffects::s_driver)[0x54 / 4])(FrameBufferEffects::s_driver, v, 0x50, 2, 1, 0, 0);
        FrameBufferEffects::s_fullScreenQuadVertexBuffer = vb;

        ECBase::ECDynArray<void*> list(0);
        struct { void* buffer; int offset, stream, stride; } binding;
        binding.buffer = FrameBufferEffects::s_fullScreenQuadVertexBuffer; binding.stream = 0; binding.offset = 0; binding.stride = 20;
        list.push_back(*(void* const*)&binding);

        FrameBufferEffects::s_fullScreenQuad =
            ((void* (__thiscall*)(Graphics::GraphicsDriver*, void*, int, int, int, void*, int))(*(void***)FrameBufferEffects::s_driver)[0x64 / 4])(FrameBufferEffects::s_driver, &list, 4, 1, 0, &elems, 0);
    }
}
