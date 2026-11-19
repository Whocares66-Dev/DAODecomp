#include <windows.h>

namespace std {
class wstring {
public:
    wchar_t buf[8];
    int unk10;
    int size;
    int unk18;
    wstring();
    wstring(const char* s);
    wstring(const wchar_t* s);
    ~wstring();
    wstring& operator=(const wstring& other);
};
}

namespace String {
void __cdecl StripPathAndExtension(std::wstring* s);
}

namespace Graphics {
class MaterialObjectInstance {
public:
    void SetTextureParameter(const void* name, const void* resourceName);
};
}

namespace GraphicsStructures {

class SpeedTreeModel {
public:
    int pad0[0xd28 / 4];
    Graphics::MaterialObjectInstance* branchMaterial;
    void SetBranchMaterialMaps(void* mapBank);
};

// FUNCTION: 0x0052F400
void SpeedTreeModel::SetBranchMaterialMaps(void* mapBank)
{
    std::wstring path;
    {
        std::wstring tmp(**(char***)mapBank);
        path = tmp;
    }
    String::StripPathAndExtension(&path);
    if (path.size != 0) {
        std::wstring name(L"smpDiffuseMap");
        branchMaterial->SetTextureParameter(&name, &path);
    } else {
        std::wstring defaultName(L"SPT_Default_Diffuse");
        std::wstring name(L"smpDiffuseMap");
        branchMaterial->SetTextureParameter(&name, &defaultName);
    }

    {
        std::wstring tmp((*(char***)mapBank)[2]);
        path = tmp;
    }
    String::StripPathAndExtension(&path);
    if (path.size != 0) {
        std::wstring name(L"smpNormalMap");
        branchMaterial->SetTextureParameter(&name, &path);
    } else {
        std::wstring defaultName(L"Default_FlatNM");
        std::wstring name(L"smpNormalMap");
        branchMaterial->SetTextureParameter(&name, &defaultName);
    }

    {
        std::wstring tmp((*(char***)mapBank)[1]);
        path = tmp;
    }
    String::StripPathAndExtension(&path);
    if (path.size != 0) {
        std::wstring name(L"smpDetailMap");
        branchMaterial->SetTextureParameter(&name, &path);
    } else {
        std::wstring defaultName(L"SPT_Default_Detail");
        std::wstring name(L"smpDetailMap");
        branchMaterial->SetTextureParameter(&name, &defaultName);
    }
}

}
