// best attempt, score 636 (0 = match), Claude Haiku (subscription): Best score 636 (1196 bytes vs 1212; first difference at +0x39). Frame layout is the blocker: the original puts the std::wstring at esp+0x44 (top), the 0x1c std::string temporaries at esp+0x08 (bottom, just above the bool flag), the SynchSafePointer return temp at esp+0x2c; ours has the wstring at esp+0x28 and the string temporaries at esp+0x4c. Changing declaration order of flag/wstring/mgr (3 variants) and the basic_string ctor shape (_Tidy style, res/size/buf order) left the layout and the score unchanged. What did help: SynchSafePointer with a non-trivial dtor (Release) and GetVertexShader/GetPixelShader returning the SynchSafePointer by value (hidden out pointer) gave the EH state stores and operator=/Release shape (1056 -> 636). Also unresolved: in the original, each std::string block pushes its assign arguments (push 8; push lit) before the inline ctor stores (res=0xf, size=0, buf[0]=0), ours does the stores first; and the calls to ECBase::ECString::Assign, Stub::GetDword_0x0/0x34 and SynchSafePointer operator=/Release show without a resolved address in our listing (reference problem). Untested ideas: a helper for the texgen/cmul string blocks, and whether the original's string temporary is a by-value argument rather than a block local. Suspect the compiler's stack-slot allocation for block-scoped objects here depends on more than declaration order; needs a layout experiment on a smaller function with the same shape (two loops, wstring, string blocks).
// Candidate for 0x00A21860 Renderer::ScaleformRenderer::LoadShaders. Check: python tools/daocheck.py <this file>

void operator_delete(void* p);

namespace std {
class string {
public:
    char alval;
    union { int buf[4]; char* ptr; } bx;
    unsigned int size;
    unsigned int res;
    string(const char* p, unsigned int n) { _Tidy(); assign(p,n); }
    void _Tidy(bool built = false, unsigned int newsize = 0) {
        if (!built) ;
        res = 15;
        size = newsize;
        ((char*)bx.buf)[size] = 0;
    }
    ~string() { if (res >= 16) operator_delete(bx.ptr); res = 15; size = 0; ((char*)bx.buf)[0] = 0; }
    void* assign(const char* p, unsigned int count);
};
class wstring {
public:
    wstring();
    ~wstring();
    char pad[28];
};
}

namespace ECBase {
class ECString {
public:
    void Assign(const wchar_t* text);
};
}

namespace Multithreading {
template<class T> class SynchSafePointer {
public:
    void* target;
    void* weak;
    SynchSafePointer& operator=(const SynchSafePointer& other);
    ~SynchSafePointer() { Release(); }
    void Release();
};
}

namespace Graphics {
class GraphicsDriver {
public:
    virtual void slot0(); virtual void slot1(); virtual void slot2(); virtual void slot3(); virtual void slot4(); virtual void slot5(); virtual void slot6(); virtual void slot7(); virtual void slot8(); virtual void slot9();
    virtual void slot10(); virtual void slot11(); virtual void slot12(); virtual void slot13(); virtual void slot14(); virtual void slot15(); virtual void slot16(); virtual void slot17(); virtual void slot18(); virtual void slot19();
    virtual void slot20(); virtual void slot21(); virtual void slot22(); virtual void slot23(); virtual void slot24(); virtual void slot25(); virtual void slot26(); virtual void slot27(); virtual void slot28(); virtual void slot29();
    virtual void slot30(); virtual void slot31(); virtual void slot32(); virtual void slot33(); virtual void slot34(); virtual void slot35(); virtual void slot36(); virtual void slot37(); virtual void slot38(); virtual void slot39();
    virtual void slot40(); virtual void slot41(); virtual void slot42(); virtual void slot43(); virtual void slot44(); virtual void slot45(); virtual void slot46(); virtual void slot47(); virtual void slot48(); virtual void slot49();
    virtual void slot50(); virtual void slot51(); virtual void slot52(); virtual void slot53(); virtual void slot54(); virtual void slot55(); virtual void slot56(); virtual void slot57(); virtual void slot58(); virtual void slot59();
    virtual void slot60(); virtual void slot61(); virtual void slot62(); virtual void slot63(); virtual void slot64(); virtual void slot65(); virtual void slot66(); virtual void slot67(); virtual void slot68(); virtual void slot69();
    virtual void* slot70(void* id, std::string* name);
};
class MaterialShaderManager {
public:
    static MaterialShaderManager* Get();
    Multithreading::SynchSafePointer<int> GetVertexShader(void* name);
    Multithreading::SynchSafePointer<int> GetPixelShader(void* name);
};
}

class Stub {
public:
    Stub* GetDword_0x0();
    void* GetDword_0x34();
};

namespace Renderer {
class ScaleformRenderer {
public:
    char pad0[0x38];
    Graphics::GraphicsDriver* driver;
    char pad1[0x108 - 0x3C];
    Multithreading::SynchSafePointer<int> vslots[(0x1A8 - 0x108) / 8];
    bool LoadShaders();
    void ReleaseShaders();
};
}

// FUNCTION: 0x00A21860
bool Renderer::ScaleformRenderer::LoadShaders()
{
    static const wchar_t* s_vertexShaderNames[5] = {
        L"scaleform_strip.vsh", L"scaleform_glyph.vsh", L"scaleform_XY16iC32.vsh",
        L"scaleform_XY16iCF32.vsh", L"scaleform_XY16iCF32_T2.vsh" };
    static const wchar_t* s_pixelShaderNames[6] = {
        L"scaleform_solid.psh", L"scaleform_cxform.psh", L"scaleform_cxformmul.psh",
        L"scaleform_text.psh", L"scaleform_textcolor.psh", L"scaleform_textcolormult.psh" };

    bool flag = true;
    Graphics::MaterialShaderManager* mgr;
    std::wstring name;
    mgr = Graphics::MaterialShaderManager::Get();
    const wchar_t** p = s_vertexShaderNames;
    Multithreading::SynchSafePointer<int>* slot = &vslots[0];
    do {
        ((ECBase::ECString*)&name)->Assign(*p);
        *slot = mgr->GetVertexShader(&name);
        if (slot->target == 0) {
            flag = false;
            break;
        }
        Stub* st = ((Stub*)slot)->GetDword_0x0();
        slot[1].target = st->GetDword_0x34();
        {
            std::string s("texgenx0", 8);
            slot[2].target = driver->slot70(slot[1].target, &s);
        }
        {
            std::string s("texgeny0", 8);
            slot[3].target = driver->slot70(slot[1].target, &s);
        }
        {
            std::string s("texgenx1", 8);
            slot[2].weak = driver->slot70(slot[1].target, &s);
        }
        {
            std::string s("texgeny1", 8);
            slot[3].weak = driver->slot70(slot[1].target, &s);
        }
        {
            std::string s("mvp", 3);
            slot[1].weak = driver->slot70(slot[1].target, &s);
        }
        p += 1;
        slot += 4;
    } while ((int)p < (int)(s_vertexShaderNames + 5));

    p = s_pixelShaderNames;
    slot = (Multithreading::SynchSafePointer<int>*)((char*)this + 0x5C);
    do {
        ((ECBase::ECString*)&name)->Assign(*p);
        *slot = mgr->GetPixelShader(&name);
        if (slot->target == 0) {
            flag = false;
            break;
        }
        Stub* st = ((Stub*)slot)->GetDword_0x0();
        slot[1].target = st->GetDword_0x34();
        {
            std::string s("cmul", 4);
            slot[1].weak = driver->slot70(slot[1].target, &s);
        }
        {
            std::string s("cadd", 4);
            slot[2].target = driver->slot70(slot[1].target, &s);
        }
        {
            std::string s("cAtlasOffsetScale0", 0x12);
            slot[2].weak = driver->slot70(slot[1].target, &s);
        }
        {
            std::string s("cAtlasOffsetScale1", 0x12);
            slot[3].target = driver->slot70(slot[1].target, &s);
        }
        p += 1;
        slot = (Multithreading::SynchSafePointer<int>*)((char*)slot + 0x1C);
    } while ((int)p < (int)(s_pixelShaderNames + 6));

    if (!flag) { ReleaseShaders(); return false; }
    return true;
}
