namespace Graphics {

class MaterialObjectRef {
public:
    virtual void Slot0(int flags);
    bool SelectSemantic(void* name);
};

class MaterialObjectManager {
public:
    static MaterialObjectManager* Get();
    MaterialObjectRef* CreateInstance(void* materialName);
};

class IFont {
public:
    virtual ~IFont();
    virtual void DrawText() = 0;
    virtual void LockVertexBuffer() = 0;
    virtual void Flush() = 0;
};

}

namespace GraphicsStructures {

class Font : public Graphics::IFont {
public:
    virtual void SetGlyphRects();
    virtual void SetLeftOffset();
    virtual bool SetSizeA(int value);
    virtual ~Font();
    virtual void DrawText();
    virtual void LockVertexBuffer();
    virtual void Flush();
    static int s_defaultSemanticName[7];
    void CreateMaterialInstance(void* materialName);
private:
    int pad0[0x814 / 4 - 1];
    void* material;
};

}

// FUNCTION: 0x0053C380
void GraphicsStructures::Font::CreateMaterialInstance(void* materialName)
{
    if (material != 0) {
        reinterpret_cast<Graphics::MaterialObjectRef*>(material)->Slot0(1);
    }
    Graphics::MaterialObjectManager* mgr = Graphics::MaterialObjectManager::Get();
    Graphics::MaterialObjectRef* inst = mgr->CreateInstance(materialName);
    material = inst;
    if (inst != 0) {
        inst->SelectSemantic(&s_defaultSemanticName);
    }
}
