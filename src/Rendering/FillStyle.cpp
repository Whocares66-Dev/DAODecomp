#include "../../include/Renderer/ScaleformRenderer/FillStyle.h"

// From src/Rendering/0x00A1FFC0_Renderer_ScaleformRenderer_FillStyle_Disable.cpp
// FUNCTION: 0x00A1FFC0
void Renderer::ScaleformRenderer::FillStyle::Disable()
{
    unk0 = 0;
    m.a = 0;
}

// From src/Rendering/0x00A1FFD0_Renderer_ScaleformRenderer_FillStyle_SetCxform.cpp
// FUNCTION: 0x00A1FFD0
void Renderer::ScaleformRenderer::FillStyle::SetCxform(void* cxform)
{
    memcpy(cx, cxform, 32);
    if (!(cx[1] > 1.0f) && !(cx[3] > 1.0f) && !(cx[5] > 1.0f) && !(cx[7] > 1.0f)) {
        flag = 0;
        return;
    }
    flag = 1;
}

// From src/Rendering/0x00A20600_Renderer_ScaleformRenderer_FillStyle_FillStyle.cpp
// FUNCTION: 0x00A20600
Renderer::ScaleformRenderer::FillStyle::FillStyle()
{
    (*(GMatrix2D*)&m.b).SetIdentity();
    (*(GMatrix2D*)&unk54.b).SetIdentity();
    unk0 = 0;
    unk4 = 0;
    m.a = 0;
    unk54.a = 0;
    unk2c = 0;
}

// From src/Rendering/0x00A20630_Renderer_ScaleformRenderer_FillStyle_SetColor.cpp
// FUNCTION: 0x00A20630
void Renderer::ScaleformRenderer::FillStyle::SetColor(unsigned int color)
{
    unk0 = 1;
    this->color = color;
}

// From src/Rendering/0x00A20B30_Renderer_ScaleformRenderer_FillStyle_Apply.cpp
// FUNCTION: 0x00A20B30
void Renderer::ScaleformRenderer::FillStyle::Apply(void* renderer)
{
    ScaleformRenderer* r = (ScaleformRenderer*)renderer;
    typedef void (__thiscall *VFn)(void*, int, int);
    r->ApplyBlendMode(r->unk2F8);
    int uVar1;
    if (*((unsigned char*)this + 0xb) == 0xff && r->unk2F8 <= 1 && unk0 != 3) {
        uVar1 = 0;
    } else {
        uVar1 = 1;
    }
    ((VFn)(*(void***)r->unk38)[39])(r->unk38, 0xb, uVar1);

    if (unk0 == 1) {
        r->SetPixelShader(1);
        r->ApplyColor(color);
        return;
    }
    if (unk0 == 2) {
        r->ApplyColor(color);
        r->ApplySampleMode(0, m.i);
        void* fill = &m.a;
        if (m.a == 0) {
            r->SetPixelShader(0);
            return;
        }
        ((VFn)(*(void***)r->unk38)[39])(r->unk38, 0xb, 1);
        if (r->unk2F8 == 3 || r->unk2F8 == 6) {
            r->SetPixelShader(3);
        } else {
            r->SetPixelShader(2);
        }
        r->ApplyCxform(cx);
        r->ApplyFillTexture(fill, 0);
    }
}

// From src/Rendering/0x00A20C20_Renderer_ScaleformRenderer_FillStyle_SetBitmap.cpp
// FUNCTION: 0x00A20C20
void Renderer::ScaleformRenderer::FillStyle::SetBitmap(const void* fill, void* cxform)
{
    unk0 = 2;
    m = *(const Mat*)fill;
    unk8 = -1;
    SetCxform(cxform);
}

// From src/Rendering/0x00A20C80_Renderer_ScaleformRenderer_FillStyle_SetGouraud.cpp
// FUNCTION: 0x00A20C80
void Renderer::ScaleformRenderer::FillStyle::SetGouraud(int type, const Mat* tex0, const Mat* tex1, const Mat* tex2, void* cxform) {
    if (!tex0 && !tex1 && !tex2) { SetCxform(cxform); m.a=0; } else { const Mat* t=tex0; if (!t) t=tex1; SetBitmap(t,cxform); if (tex1) unk54=*tex1; }
    unk4=type; unk0=3;
}


