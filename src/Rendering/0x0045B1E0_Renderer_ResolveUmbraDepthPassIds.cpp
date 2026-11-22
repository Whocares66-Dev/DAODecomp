#include <windows.h>
#include "Graphics/MaterialSemantic.h"  // verified class header (tools/adopt.py)

// The verified string header omits the literal constructor. Bind that entry
// point while retaining its string layout and destructor.
class FUN_004C2480 : public std::wstring {
public:
    FUN_004C2480(const wchar_t*);
};
#pragma comment(linker, "/alternatename:??0FUN_004C2480@@QAE@PB_W@Z=??0wstring@std@@QAE@PB_W@Z")

extern bool g_umbraDrawDisabled;

namespace Renderer {
extern int* g_umbraSubmissionQueue;

// FUNCTION: 0x0045B1E0
void __cdecl ResolveUmbraDepthPassIds(bool flag)
{
    g_umbraDrawDisabled = flag;
    FUN_004C2480 depthWrite(L"DepthWrite");
    FUN_004C2480 opaque(L"OpaqueDepthWrite");
    FUN_004C2480 lowLod(L"DepthWriteLowLOD");
    int a = Graphics::MaterialSemantic::NameToId(depthWrite);
    int b = Graphics::MaterialSemantic::NameToId(opaque);
    int c = Graphics::MaterialSemantic::NameToId(lowLod);
    g_umbraSubmissionQueue[2] = a;
    g_umbraSubmissionQueue[3] = b;
    g_umbraSubmissionQueue[4] = c;
}
}
