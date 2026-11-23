#include <windows.h>
#include "Graphics/MaterialSemantic.h"  // verified class header (tools/adopt.py)

namespace std {
template<> basic_string<wchar_t>::basic_string(const wchar_t*);
template<> basic_string<wchar_t>::~basic_string();
}

extern bool g_umbraDrawDisabled;

namespace Renderer {
extern int* g_umbraSubmissionQueue;

// FUNCTION: 0x0045B1E0
void __cdecl ResolveUmbraDepthPassIds(bool flag)
{
    g_umbraDrawDisabled = flag;
    std::wstring depthWrite(L"DepthWrite");
    std::wstring opaque(L"OpaqueDepthWrite");
    std::wstring lowLod(L"DepthWriteLowLOD");
    int a = Graphics::MaterialSemantic::NameToId(depthWrite);
    int b = Graphics::MaterialSemantic::NameToId(opaque);
    int c = Graphics::MaterialSemantic::NameToId(lowLod);
    g_umbraSubmissionQueue[2] = a;
    g_umbraSubmissionQueue[3] = b;
    g_umbraSubmissionQueue[4] = c;
}
}
