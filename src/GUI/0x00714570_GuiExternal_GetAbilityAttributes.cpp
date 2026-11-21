#include <windows.h>

namespace std {
class wstring {
public:
    int pad[7];
    wstring(const char* s);
    ~wstring();
};
}

class GuiMovie;
class GuiMovieView;

struct GFxValue {
    int type;
    int unk4;
    union {
        double number;
        const char* str;
    };
};

struct RefObj {
    int unk0;
    void (__fastcall *fn4)(GuiMovieView* self, int zero);
};

class GuiMovieView {
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0A();
    virtual void vf0B();
    virtual void vf0C();
    virtual void Invoke(int type, const char* name, void* result, GFxValue* args, int numArgs, int flag);
    int pad4;
    RefObj* refObj8;
};

class Ptr {
public:
    GuiMovieView* p;
    ~Ptr() {
        if (p) p->refObj8->fn4(p, 0);
    }
};

class GuiMovie {
public:
    __declspec(noalias) Ptr GetMovieView();
};

namespace SmartData {
class TokenPath {
public:
    std::wstring path;
    int separatorMode;
    int pad[27];
    TokenPath(const std::wstring& p, int mode);
};

class TokenManager {
public:
    static TokenManager* Get();
    void* ResolvePath(const TokenPath& path, void* trail);
};

class Attribute {
public:
    int Get();
};
}

class Stub { public: void* GetAddress_0xC(); };

struct TokenInfo {
    char pad0[8];
    const char* label;
};

__forceinline int ResolveAbility(const SmartData::TokenPath& path) {
    void* r = SmartData::TokenManager::Get()->ResolvePath(path, 0);
    return r ? (int)r - 0x1c : 0;
}

__forceinline int ResolveAbilityName(const char* name) {
    std::wstring label(name);
    return ResolveAbility(SmartData::TokenPath(label, 0x2e));
}

class GuiExternal {
public:
    static void GetAbilityAttributes(GuiMovie* movie, const TokenInfo* info);
};

// FUNCTION: 0x00714570
void GuiExternal::GetAbilityAttributes(GuiMovie* movie, const TokenInfo* info) {

    int iVar5 = ResolveAbilityName(info->label);
    if (iVar5 != 0) {
        GFxValue vals[6];
        int iVar3 = ((SmartData::Attribute*)(iVar5 + 0x58))->Get();
        vals[0].type = 0;
        vals[1].type = 0;
        vals[2].type = 0;
        vals[3].type = 0;
        vals[4].type = 0;
        vals[5].type = 0;
        int v = ((SmartData::Attribute*)(iVar3 + 0x58))->Get();
        double d = (double)(unsigned)v;

        vals[0].number = d;
        vals[0].type = 3;
        v = ((SmartData::Attribute*)(iVar3 + 0x78))->Get();
        d = (double)(unsigned)v;

        vals[1].number = d;
        vals[1].type = 3;
        void* p = ((Stub*)(iVar3 + 0xd0))->GetAddress_0xC();
        
        
        const char* str;
        if (*(unsigned*)((char*)p + 0x18) >= 8) str = *(const char**)((char*)p + 4);
        else str = (const char*)p + 4;
        vals[2].type = 5;
        vals[2].str = str;
        v = ((SmartData::Attribute*)(iVar3 + 0x1b8))->Get();
        vals[3].number = (double)v;
        vals[3].type = 3;
        v = ((SmartData::Attribute*)(iVar3 + 0x168))->Get();
        vals[4].number = (double)v;
        vals[4].type = 3;
        v = ((SmartData::Attribute*)(iVar5 + 0x88))->Get();
        vals[5].number = (double)v;
        vals[5].type = 3;
        movie->GetMovieView().p->Invoke(5, "_root.ReturnedAbilityAttributes", 0, vals, 6, 1);
    }
}






