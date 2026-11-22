namespace std {
class wstring {
public:
    wchar_t buf[8];
    int unk10;
    unsigned int size;
    int unk18;
    wstring();
    wstring(const char* s);
    wstring(const wchar_t* s);
    ~wstring();
    wstring& operator=(const wstring& other);
};
}
namespace ECBase {
class ECString : public std::wstring {
public:
    __forceinline ECString(const wchar_t* s) : std::wstring(s) {}
    ECString* Assign(const wchar_t* s);
};
}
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
    if (path.size != 0) {
        { std::wstring name(L"smpDiffuseMap"); frondMaterial->SetTextureParameter(name, path); }
        { std::wstring name(L"smpDiffuseMap"); leafCardMaterial->SetTextureParameter(name, path); }
        leafMeshMaterial->SetTextureParameter(ECBase::ECString(L"smpDiffuseMap"), path);
    } else {
        { std::wstring tmp(bank->leaves[0][0]); path = tmp; }
        String::StripPathAndExtension(&path);
        if (path.size == 0) ((ECBase::ECString*)&path)->Assign(L"SPT_Default_Diffuse");
        { std::wstring name(L"smpDiffuseMap"); leafCardMaterial->SetTextureParameter(name, path); }
        if (bank->leafCount >= 3) {
            { std::wstring tmp(bank->leaves[2][0]); path = tmp; }
            String::StripPathAndExtension(&path);
            if (path.size == 0) ((ECBase::ECString*)&path)->Assign(L"SPT_Default_Diffuse");
        }
        { std::wstring name(L"smpDiffuseMap"); leafMeshMaterial->SetTextureParameter(name, path); }
        { std::wstring tmp(bank->fronds[0][0]); path = tmp; }
        String::StripPathAndExtension(&path);
        if (path.size == 0) ((ECBase::ECString*)&path)->Assign(L"SPT_Default_Diffuse");
        { std::wstring name(L"smpDiffuseMap"); frondMaterial->SetTextureParameter(name, path); }
    }
}
}
