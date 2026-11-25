// Candidate for 0x00865B00 D3DDriver::D3DGraphicsDriverManager::GetEnumeration.

#include "CD3DEnumeration.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "Graphics/GraphicsDriverManager.h"  // verified class header (tools/adopt.py)
namespace Graphics {





}


namespace D3DDriver {

bool IsShaderModel2Capable();


// FUNCTION: 0x00865B00
CD3DEnumeration* D3DGraphicsDriverManager::GetEnumeration(bool rebuild)
{
    CD3DEnumeration* p = enumeration;
    if (p == 0) {
        CD3DEnumeration* g = CD3DEnumeration::Get();
        enumeration = g;
        p = g;
    }
    else if (!rebuild) {
        return p;
    }
    p->EnumerateAdapters((IDirect3D9*)direct3D9, (bool (__stdcall*)(IDirect3D9*, D3DCAPS9*, D3DFORMAT, D3DFORMAT, bool))IsShaderModel2Capable);
    return p;
}

}
