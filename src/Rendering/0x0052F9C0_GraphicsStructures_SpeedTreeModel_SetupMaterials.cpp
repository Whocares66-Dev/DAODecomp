// std::wstring storage has no character array; ECString exposes its inline buffer.
// The distinction controls VC8 /GS local placement and temporary reuse.
#include <windows.h>
#include "Math/VectorUA4f.h"  // verified class header (tools/adopt.py)
namespace std { class wstring { public:
    int buf[4];
    int unk10;
    int size;
    int unk18;
    wstring();
    wstring(const char*);
    wstring(const wchar_t*);
    ~wstring();
    wstring& operator=(const wstring&);
    };
    }
namespace ECBase { class ECString { public:
    wchar_t buf[8];
    int unk10;
    int size;
    int unk18;
    __forceinline ECString() { ((std::wstring*)this)->std::wstring::wstring();
    } __forceinline ECString& operator=(const std::wstring& s) { *(std::wstring*)this = s;
    return *this;
    } __forceinline ECString(const char* s) { ((std::wstring*)this)->std::wstring::wstring(s);
    } __forceinline ECString(const wchar_t* s) { ((std::wstring*)this)->std::wstring::wstring(s);
    } __forceinline ~ECString() { ((std::wstring*)this)->std::wstring::~wstring();
    } ECString* Assign(const wchar_t*);
    };
    }
namespace String { void __cdecl StripPathAndExtension(std::wstring*);
    }
namespace Math { 
    }
namespace SpeedTree { extern Math::VectorUA4f CameraAngles;
    }
class CSpeedTreeRT { public:
    class SMapBank { public:
    int pad[7];
    char* shadow;
    SMapBank();
    ~SMapBank();
    };
    void GetMapBank(SMapBank*);
    };
namespace Graphics { class MaterialObjectInstance { public:
    void SetParameter(void*,void*,int);
    void SetFloatParameter(void*,float*,bool);
    void SetVector4ArrayParameter(void*,void*,bool);
    void SetTextureParameter(const void*,const void*);
    };
    }
namespace GraphicsStructures { class SpeedTreeModel : public CSpeedTreeRT { public:
char pad0[0xacc];
    float alphaMultiplier;
    char pad1[0xb90-0xad0];
    int irradianceParams[4];
    char pad2[8];
    Math::VectorUA4f lightDirection,lightDiffuse;
    float treeScale;
    Math::VectorUA4f treePos,branchAmbient,frondAmbient,leafMeshAmbient,leafCardAmbient,branchDiffuse,frondDiffuse,leafMeshDiffuse,leafCardDiffuse,colorMultiplier,leafAngleScalars,branchDiffuseScale,frondDiffuseScale,leafMeshDiffuseScale,leafCardDiffuseScale;
    float leafLightingAdjust;
    char pad3[0xd00-0xcc0];
    Math::VectorUA4f rotationTrigValues;
    float windMatrixOffset;
    char pad4[0xd28-0xd14];
    Graphics::MaterialObjectInstance *branchMaterial,*frondMaterial,*leafCardMaterial,*leafMeshMaterial;
bool CreateMaterials();
    void SetBranchMaterialMaps(void*);
    void SetFrondMaterialMaps(void*);
    bool SetupMaterials();
    };
// FUNCTION: 0x0052F9C0
bool SpeedTreeModel::SetupMaterials()
{
    if (!CreateMaterials()) return false;
    CSpeedTreeRT::SMapBank map;
    GetMapBank(&map);
    SetBranchMaterialMaps(&map);
    if (map.shadow) { ECBase::ECString path;
    { std::wstring temp(map.shadow);
    path = *(std::wstring*)&temp;
    } String::StripPathAndExtension((std::wstring*)&path);
    if (!path.size) ((ECBase::ECString*)&path)->Assign(L"SPT_Default_Shadow");
    { std::wstring name(L"smpSelfShadowMap");
    branchMaterial->SetTextureParameter(&name,&path);
    } { std::wstring name(L"smpSelfShadowMap");
    frondMaterial->SetTextureParameter(&name,&path);
    } } SetFrondMaterialMaps(&map);
 { std::wstring name(L"g_fWindMatrixOffset");
    branchMaterial->SetFloatParameter(&name, &windMatrixOffset, true);
    }
 { std::wstring name(L"g_vLightDir");
    branchMaterial->SetParameter(&name, &lightDirection, true);
    }
 { std::wstring name(L"g_vLightDiffuse");
    branchMaterial->SetParameter(&name, &lightDiffuse, true);
    }
 { std::wstring name(L"g_fTreeScale");
    branchMaterial->SetFloatParameter(&name, &treeScale, true);
    }
 { std::wstring name(L"g_vTreePos");
    branchMaterial->SetParameter(&name, &treePos, true);
    }
 { std::wstring name(L"g_fAlphaMultiplier");
    branchMaterial->SetFloatParameter(&name, &alphaMultiplier, true);
    }
 { std::wstring name(L"g_vRotationTrigValues");
    branchMaterial->SetParameter(&name, &rotationTrigValues, true);
    }
 { std::wstring name(L"g_vColorMultiplier");
    branchMaterial->SetParameter(&name, &colorMultiplier, true);
    }
 { std::wstring name(L"g_mIrradianceParams");
    branchMaterial->SetVector4ArrayParameter(&name, &irradianceParams, true);
    }
 { std::wstring name(L"g_fWindMatrixOffset");
    frondMaterial->SetFloatParameter(&name, &windMatrixOffset, true);
    }
 { std::wstring name(L"g_vLightDir");
    frondMaterial->SetParameter(&name, &lightDirection, true);
    }
 { std::wstring name(L"g_vLightDiffuse");
    frondMaterial->SetParameter(&name, &lightDiffuse, true);
    }
 { std::wstring name(L"g_fTreeScale");
    frondMaterial->SetFloatParameter(&name, &treeScale, true);
    }
 { std::wstring name(L"g_vTreePos");
    frondMaterial->SetParameter(&name, &treePos, true);
    }
 { std::wstring name(L"g_fAlphaMultiplier");
    frondMaterial->SetFloatParameter(&name, &alphaMultiplier, true);
    }
 { std::wstring name(L"g_vRotationTrigValues");
    frondMaterial->SetParameter(&name, &rotationTrigValues, true);
    }
 { std::wstring name(L"g_vColorMultiplier");
    frondMaterial->SetParameter(&name, &colorMultiplier, true);
    }
 { std::wstring name(L"g_mIrradianceParams");
    frondMaterial->SetVector4ArrayParameter(&name, &irradianceParams, true);
    }
 { std::wstring name(L"g_fWindMatrixOffset");
    leafMeshMaterial->SetFloatParameter(&name, &windMatrixOffset, true);
    }
 { std::wstring name(L"g_vLightDir");
    leafMeshMaterial->SetParameter(&name, &lightDirection, true);
    }
 { std::wstring name(L"g_vLightDiffuse");
    leafMeshMaterial->SetParameter(&name, &lightDiffuse, true);
    }
 { std::wstring name(L"g_fTreeScale");
    leafMeshMaterial->SetFloatParameter(&name, &treeScale, true);
    }
 { std::wstring name(L"g_vTreePos");
    leafMeshMaterial->SetParameter(&name, &treePos, true);
    }
 { std::wstring name(L"g_vRotationTrigValues");
    leafMeshMaterial->SetParameter(&name, &rotationTrigValues, true);
    }
 { std::wstring name(L"g_fAlphaMultiplier");
    leafMeshMaterial->SetFloatParameter(&name, &alphaMultiplier, true);
    }
 { std::wstring name(L"g_mIrradianceParams");
    leafMeshMaterial->SetVector4ArrayParameter(&name, &irradianceParams, true);
    }
 { std::wstring name(L"g_vLeafAngleScalars");
    leafMeshMaterial->SetParameter(&name, &leafAngleScalars, true);
    }
 { std::wstring name(L"g_vColorMultiplier");
    leafMeshMaterial->SetParameter(&name, &colorMultiplier, true);
    }
 { std::wstring name(L"g_fWindMatrixOffset");
    leafCardMaterial->SetFloatParameter(&name, &windMatrixOffset, true);
    }
 { std::wstring name(L"g_vCameraAngles");
    leafCardMaterial->SetParameter(&name, &SpeedTree::CameraAngles, true);
    }
 { std::wstring name(L"g_vLightDir");
    leafCardMaterial->SetParameter(&name, &lightDirection, true);
    }
 { std::wstring name(L"g_vLightDiffuse");
    leafCardMaterial->SetParameter(&name, &lightDiffuse, true);
    }
 { std::wstring name(L"g_fTreeScale");
    leafCardMaterial->SetFloatParameter(&name, &treeScale, true);
    }
 { std::wstring name(L"g_vTreePos");
    leafCardMaterial->SetParameter(&name, &treePos, true);
    }
 { std::wstring name(L"g_vRotationTrigValues");
    leafCardMaterial->SetParameter(&name, &rotationTrigValues, true);
    }
 { std::wstring name(L"g_fAlphaMultiplier");
    leafCardMaterial->SetFloatParameter(&name, &alphaMultiplier, true);
    }
 { std::wstring name(L"g_mIrradianceParams");
    leafCardMaterial->SetVector4ArrayParameter(&name, &irradianceParams, true);
    }
 { std::wstring name(L"g_vLeafAngleScalars");
    leafCardMaterial->SetParameter(&name, &leafAngleScalars, true);
    }
 { std::wstring name(L"g_vColorMultiplier");
    leafCardMaterial->SetParameter(&name, &colorMultiplier, true);
    }
 branchMaterial->SetParameter(&ECBase::ECString(L"g_vMaterialAmbient"), &branchAmbient, true);
 branchMaterial->SetParameter(&ECBase::ECString(L"g_vMaterialDiffuse"), &branchDiffuse, true);
 branchMaterial->SetParameter(&ECBase::ECString(L"g_vDiffuseScale"), &branchDiffuseScale, true);
 branchMaterial->SetFloatParameter(&ECBase::ECString(L"g_fLeafLightingAdjust"), &leafLightingAdjust, true);
 frondMaterial->SetParameter(&ECBase::ECString(L"g_vMaterialAmbient"), &frondAmbient, true);
 frondMaterial->SetParameter(&ECBase::ECString(L"g_vMaterialDiffuse"), &frondDiffuse, true);
 frondMaterial->SetParameter(&ECBase::ECString(L"g_vDiffuseScale"), &frondDiffuseScale, true);
 frondMaterial->SetFloatParameter(&ECBase::ECString(L"g_fLeafLightingAdjust"), &leafLightingAdjust, true);
 leafMeshMaterial->SetParameter(&ECBase::ECString(L"g_vMaterialAmbient"), &leafMeshAmbient, true);
 leafMeshMaterial->SetParameter(&ECBase::ECString(L"g_vMaterialDiffuse"), &leafMeshDiffuse, true);
 leafMeshMaterial->SetParameter(&ECBase::ECString(L"g_vDiffuseScale"), &leafMeshDiffuseScale, true);
 leafMeshMaterial->SetFloatParameter(&ECBase::ECString(L"g_fLeafLightingAdjust"), &leafLightingAdjust, true);
 leafCardMaterial->SetParameter(&ECBase::ECString(L"g_vMaterialAmbient"), &leafCardAmbient, true);
 leafCardMaterial->SetParameter(&ECBase::ECString(L"g_vMaterialDiffuse"), &leafCardDiffuse, true);
 leafCardMaterial->SetParameter(&ECBase::ECString(L"g_vDiffuseScale"), &leafCardDiffuseScale, true);
 leafCardMaterial->SetFloatParameter(&ECBase::ECString(L"g_fLeafLightingAdjust"), &leafLightingAdjust, true);
return true;
}
}

