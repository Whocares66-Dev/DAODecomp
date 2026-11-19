// Candidate for 0x00A28190 Renderer::GTextureD3D9Impl::InitDynamicTexture. Check: python tools/daocheck.py <this file>

namespace D3DDriver {
class D3DGraphicsDriverManager;
class D3DTextureDevice {
public:
    virtual void v0();  virtual void v1();  virtual void v2();  virtual void v3();
    virtual void v4();  virtual void v5();  virtual void v6();  virtual void v7();
    virtual void v8();  virtual void v9();  virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42();
    virtual void* CreateTexture(int width, int height, int levels, int usage, int format, int pool);
};
class D3DGraphicsDriverManager {
public:
    virtual void v0();  virtual void v1();  virtual void v2();  virtual void v3();
    virtual void v4();  virtual void v5();  virtual void v6();
    virtual D3DTextureDevice* GetDevice();
    static D3DGraphicsDriverManager* Get();
};
}

namespace Renderer {
class GTextureD3D9Impl {
public:
    int pad0[7];
    int field_0x1C;
    int field_0x20;
    int field_0x24;
    int pad28[(0x40 - 0x28) / 4];
    void* field_0x40;
    void ReleaseTexture();
    bool InitDynamicTexture(int width, int height, int format, int mipmaps, int targetWidth, int targetHeight);
};
}

// FUNCTION: 0x00A28190
bool Renderer::GTextureD3D9Impl::InitDynamicTexture(int width, int height, int format, int mipmaps, int targetWidth, int targetHeight)
{
    if (field_0x1C == 0)
        return false;
    if (field_0x40 != 0) {
        ReleaseTexture();
        field_0x24 = 0;
        field_0x20 = 0;
    }
    int uVar3;
    if (format == 1)
        uVar3 = format + 2;
    else if (format == 2)
        uVar3 = format + 1;
    else {
        if (format != 9)
            return false;
        uVar3 = format - 4;
    }
    if (targetWidth == 0)
        targetWidth = width;
    field_0x20 = targetWidth;
    if (targetHeight == 0)
        targetHeight = height;
    field_0x24 = targetHeight;
    D3DDriver::D3DGraphicsDriverManager* mgr = D3DDriver::D3DGraphicsDriverManager::Get();
    D3DDriver::D3DTextureDevice* dev = mgr->GetDevice();
    void* tex = dev->CreateTexture(field_0x20, field_0x24, mipmaps + 1, 1, uVar3, 1);
    field_0x40 = tex;
    if (tex == 0) {
        field_0x24 = 0;
        field_0x20 = 0;
        return false;
    }
    return true;
}
