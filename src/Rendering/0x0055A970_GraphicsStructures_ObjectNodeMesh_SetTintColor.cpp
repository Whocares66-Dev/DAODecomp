namespace std {
class wstring {
public:
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace Graphics {
class MaterialObjectInstance {
public:
    void SetParameter(void* name, void* value, int byRef);  // 0x004F3F40
};
}

namespace GraphicsStructures {
class ObjectNodeMesh {
public:
    bool SetTintColor(float* tint);
};
}

// FUNCTION: 0x0055A970
bool GraphicsStructures::ObjectNodeMesh::SetTintColor(float* tint)
{
    static std::wstring s_tintColorName(L"mml_vTintColor");
    if (tint[0] >= 1.0f) {
        tint[0] = 0.98f;
    }
    if (tint[1] >= 1.0f) {
        tint[1] = 0.98f;
    }
    if (tint[2] >= 1.0f) {
        tint[2] = 0.98f;
    }
    // material pointer lives at this-0x30 (this is the ObjectNodeMesh subobject at +0x180)
    Graphics::MaterialObjectInstance* material = *(Graphics::MaterialObjectInstance**)((char*)this - 0x30);
    if (material != 0) {
        material->SetParameter(&s_tintColorName, tint, 0);
        return true;
    }
    return false;
}
