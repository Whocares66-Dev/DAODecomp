#pragma inline_depth(0)
#pragma strict_gs_check(on)
#define __forceinline __declspec(noinline)
#define throw(x)
#include <xstring>
#pragma push_macro("size_type")
// Add the game string overloads absent from the verified specialization.
#define size_type size_type; basic_string(const char*); basic_string& operator=(const basic_string&) __pragma(pop_macro("size_type"))
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#undef __forceinline
#undef throw
namespace String { void __cdecl StripPathAndExtension(std::wstring* s); }
namespace Graphics {
class MaterialObjectInstance {
public:
    void SetTextureParameter(const std::wstring& name, const std::wstring& resourceName);
};
}
namespace GraphicsStructures {
struct MapBank {
    const char** branch;
    unsigned int leafCount;
    const char*** leaves;
    unsigned int frondCount;
    const char*** fronds;
    const char** composite;
};
class SpeedTreeModel {
public:
    int pad0[0xd2c / 4];
    Graphics::MaterialObjectInstance* frondMaterial;
    Graphics::MaterialObjectInstance* leafCardMaterial;
    Graphics::MaterialObjectInstance* leafMeshMaterial;
    void SetFrondMaterialMaps(void* mapBank);
};
// FUNCTION: 0x0052F6D0
void SpeedTreeModel::SetFrondMaterialMaps(void* mapBank)
{
    const MapBank* bank = (const MapBank*)mapBank;
    std::wstring path;
    { std::wstring tmp(bank->composite[0]); path = tmp; }
    String::StripPathAndExtension(&path);
    if (path._Mysize != 0) {
        { std::wstring name(L"smpDiffuseMap"); frondMaterial->SetTextureParameter(name, path); }
        { std::wstring name(L"smpDiffuseMap"); leafCardMaterial->SetTextureParameter(name, path); }
        { std::wstring name(L"smpDiffuseMap"); leafMeshMaterial->SetTextureParameter(name, path); }
    } else {
        { std::wstring tmp(bank->leaves[0][0]); path = tmp; }
        String::StripPathAndExtension(&path);
        if (path._Mysize == 0) ((ECBase::ECString*)&path)->Assign(L"SPT_Default_Diffuse");
        { std::wstring name(L"smpDiffuseMap"); leafCardMaterial->SetTextureParameter(name, path); }
        if (bank->leafCount >= 3) {
            { std::wstring tmp(bank->leaves[2][0]); path = tmp; }
            String::StripPathAndExtension(&path);
            if (path._Mysize == 0) ((ECBase::ECString*)&path)->Assign(L"SPT_Default_Diffuse");
        }
        { std::wstring name(L"smpDiffuseMap"); leafMeshMaterial->SetTextureParameter(name, path); }
        { std::wstring tmp(bank->fronds[0][0]); path = tmp; }
        String::StripPathAndExtension(&path);
        if (path._Mysize == 0) ((ECBase::ECString*)&path)->Assign(L"SPT_Default_Diffuse");
        { std::wstring name(L"smpDiffuseMap"); frondMaterial->SetTextureParameter(name, path); }
    }
}
}




