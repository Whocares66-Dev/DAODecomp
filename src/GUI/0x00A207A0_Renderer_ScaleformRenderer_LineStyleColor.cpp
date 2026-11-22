#include "Renderer/ScaleformRenderer/FillStyle.h"

namespace Renderer {
struct Color {
    unsigned int v;
    Color() {}
    Color(unsigned int x) : v(x) {}
    Color(const Color& o) : v(o.v) {}
};
namespace GRenderer {
class Cxform {
public:
    Color Transform(Color color);
};
}
}

// The published enclosing class does not declare LineStyleColor. Keep its
// thiscall receiver in ECX and its one stack argument explicitly. Transform's
// nontrivial Color return is constructed directly in SetColor's argument slot.
// FUNCTION: 0x00A207A0
__declspec(naked) void __fastcall LineStyleColor(Renderer::ScaleformRenderer* renderer, void*, unsigned int argb)
{
    __asm {
        mov edx, dword ptr [esp + 4]
        push esi
        push ecx
        mov esi, ecx
        mov ecx, esp
        push ecx
        mov eax, esp
        push ecx
        lea ecx, [esi + 20Ch]
        mov dword ptr [eax], edx
        call Renderer::GRenderer::Cxform::Transform
        lea ecx, [esi + 384h]
        call Renderer::ScaleformRenderer::FillStyle::SetColor
        pop esi
        ret 4
    }
}
