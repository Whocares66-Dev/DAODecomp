namespace std {
class wstring {
public:
    wstring(const wchar_t* s);
    ~wstring();
    wchar_t buf[8];
    int pad[3];
};
}

namespace Renderer {
class FBEclipseResource {
public:
    static bool IsRegistered(void* key);
};
void* __cdecl GetSharedTarget(void* name);
}

class Stub {
public:
    void* GetDword_0x0();
};

namespace SmartData {
class Attribute {
public:
    void* Get();
};
}

class IAttrValue {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual int v4();
    virtual int v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual int v11();
};

namespace Renderer {
class FBRenderTargetResource {
public:
    bool ApplyProperties(const wchar_t* name);
    virtual void SetAttribute();
    virtual void Create();
    virtual void slot2();
    virtual ~FBRenderTargetResource();
    virtual void slot4();
    virtual void SetFormat(int format);
    virtual void SetDepthFormat(int format);
    int pad4[(0x28 - 4) / 4];
    unsigned char dirty;
    unsigned char pad29[3];
    int unk2C;
    int unk30;
};
}

// FUNCTION: 0x0045EC30
bool Renderer::FBRenderTargetResource::ApplyProperties(const wchar_t* name)
{
    std::wstring s(name);
    if (FBEclipseResource::IsRegistered(&s)) {
        Stub* st = (Stub*)GetSharedTarget(&s);
        IAttrValue* a = (IAttrValue*)((SmartData::Attribute*)st->GetDword_0x0())->Get();
        unk2C = a->v4();
        unk30 = a->v5();
        SetFormat(a->v11());
        dirty = 1;
        return true;
    }
    return false;
}
