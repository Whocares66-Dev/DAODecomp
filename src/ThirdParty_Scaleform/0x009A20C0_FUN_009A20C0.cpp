#include "GASEnvironment.h"  // verified class header (tools/adopt.py)
#include "GFxTextDocView.h"  // verified class header (tools/adopt.py)
__forceinline void* operator new(unsigned,void* p,int) throw() { return p; }


struct GFxTextFormat;
struct GFxTextParagraphFormat;


struct RefObj {
    int unk0,unk4,unk8,refs;
    int* text;
    void FUN_009802B0();
};

#pragma pack(push,4)
struct GASValue {
    unsigned char type,pad1;
    unsigned short pad2;
    double number;
    int unkC;
    void FUN_00983360();
    void FUN_00984200(class GASObject*);
    int* FUN_00983980(RefObj**,GASEnvironment*,int) const;
    double FUN_00983A20(GASEnvironment*);
};

#pragma pack(pop)
struct RefProvider {
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual GRefCountBaseImpl* vf4C() throw();
};

// Additional operations on the verified environment; no additional storage.
struct EnvironmentOps : GASEnvironment {
    GRefCountBaseImpl* FUN_00930D10() throw();
};

struct GASCallState {
    int unk0;
    GASValue* result;
    char* unk8;
    int padC[3];
    GASEnvironment* env;
    int count;
    bool FUN_00982E20(int);
    void FUN_00982E40(const char*,int,int);
    GASValue* FUN_00983430(unsigned);
};

struct GString { int* p; };
struct GFxTextFormat : GRefCountBaseImpl {
    GString unk10,unk14;
    GRefCountBaseImpl* unk18;
    GRefCountBaseImpl* unk1C;
    unsigned unk20;
    unsigned short unk24,unk26;
    unsigned char unk28,unk29;
    unsigned short unk2A;

 GFxTextFormat(); ~GFxTextFormat() throw(); void FUN_009A13C0(); GFxTextFormat* FUN_009A0EE0(GFxTextFormat*, const GFxTextFormat&) const; GFxTextFormat& FUN_00925AC0(const GFxTextFormat&); const GString& FUN_009A0850() const;
};
struct GFxTextParagraphFormat : GRefCountBaseImpl {
    int data[7];
    GFxTextParagraphFormat();
    void FUN_009A0320() throw();
    void FUN_009A0650();
    GFxTextParagraphFormat* FUN_009A08C0(GFxTextParagraphFormat*,const GFxTextParagraphFormat*);
    GFxTextParagraphFormat* FUN_009A0710(const GFxTextParagraphFormat&);
    virtual ~GFxTextParagraphFormat() throw() { FUN_009A0320();
    } };

struct Object { bool FUN_00920270(int*,const char*,GASValue*); };
struct GASObject : GRefCountBaseImpl {
    Object iface;
    int data[7];
    GASObject(GASEnvironment*) throw();
};

struct FormatOwner {
    int pad[10];
    unsigned char flags;
    void FUN_0098BFC0(GFxTextFormat*);
    void FUN_0098C0B0(GFxTextParagraphFormat*);
};

struct Rect { float x1,y1,x2,y2; };
struct FontMetrics { int pad[4]; float ascent,descent; };
struct FontHolder { int pad[3]; FontMetrics* metrics; };
struct FontRef { int pad[5]; FontHolder* holder; };
struct FontManager {
    FontRef* FUN_009A00F0(const char*,int,char,int*);
};

// Operations absent from the minimal verified declaration, with its layout intact.
struct TextDocOps : GFxTextDocView {
    void FUN_00990B30();
    void FUN_00990B50();
    void FUN_00990B70();
    void FUN_00991E80(const Rect&,int);
    void FUN_00990D60(int*,int);
    void FUN_00995980();
    float FUN_00996620();
    float FUN_00996660();
};
struct DocumentText : TextDocOps {
    DocumentText(GRefCountBaseImpl*,GRefCountBaseImpl*,GRefCountBaseImpl*) throw();
};

namespace MemoryAllocation { void* __stdcall Alloc(unsigned); }
bool __fastcall FUN_00982E20(void*,void*,int);

GASValue* __fastcall FUN_00983430(GASCallState*,void*,unsigned);
GRefCountBaseImpl* __fastcall FUN_00956180(GRefCountBaseImpl*) throw();
float FUN_00915B20(float); float FUN_00920110(float); double FUN_00920130(double); double FUN_00920140(double);
void __fastcall FUN_00924950(FontRef*);
// Computes text field dimensions and font ascent and descent for the supplied text format.
// FUNCTION: 0x009A20C0
void FUN_009A20C0(GASCallState* state) {
    union { char* format; unsigned char italic; } source;
    union { float value; int integer; } scratch;
    double descent;
    struct NumericText {
        union { double n, ascent; float w; };
        int unk8;
        RefObj* text;
    } numeric;

    GASValue* result = state->result;
    result->FUN_00983360();
    result->type = 0;
    if (!state->count)
        return;
    if (!state->FUN_00982E20(30)) {
        state->FUN_00982E40("TextFormat", 0, 0);
        return;
    }

    source.format = state->unk8 ? state->unk8 - 16 : 0;
    GRefCountBaseImpl* ref = (GRefCountBaseImpl*)state->env->unk74;
    if (!ref)
        return;
    ref->pRefCountImpl->pAddRef(ref);

    GASObject* object;
    GASObject* objmem = (GASObject*)MemoryAllocation::Alloc(0x30);
    if (objmem) {
        ((int*)objmem)[1] = 0x56471e89;
        ((int*)objmem)[2] = 0x9fe1234a;
        object = new(objmem, 0) GASObject(state->env);
    } else {
        object = 0;
    }
    state->FUN_00983430(0)->FUN_00983980(&numeric.text, state->env, -1);

    TextDocOps* doc;
    TextDocOps* docmem = (TextDocOps*)MemoryAllocation::Alloc(0x150);
    if (docmem) {
        ((int*)docmem)[1] = 0x56471e89;
        ((int*)docmem)[2] = 0x9fe1234a;
        doc = new(docmem, 0) DocumentText(
            FUN_00956180(((EnvironmentOps*)state->env)->FUN_00930D10()), ((RefProvider*)ref)->vf4C(), 0);
    } else {
        doc = 0;
    }
    ((FormatOwner*)doc->p10.p)->flags |= 2;
    doc->FUN_00990B30();
    doc->FUN_00990B50();

    struct MetricsTemps {
        GASValue fieldHeight, descentValue, ascentValue, height, width;
        int tfmem[11], pfmem[11], pfTempMem[11], tfTempMem[11];
    };
    __declspec(align(64)) MetricsTemps temps;
    GFxTextFormat& tf = *(GFxTextFormat*)temps.tfmem;
    GFxTextParagraphFormat& pf = *(GFxTextParagraphFormat*)temps.pfmem;
    {
        GASValue fieldWidth;
        if (*(unsigned char*)&state->env->unk7c >= 7 && state->count >= 2) {
            numeric.n = state->FUN_00983430(1)->FUN_00983A20(state->env);
            ((unsigned char*)doc)[0x14d] &= ~1;
            doc->FUN_00990B70();
            scratch.value = (float)numeric.n;
            numeric.w = FUN_00920110(scratch.value);
            float zero = 0.0f;
            Rect r = {zero, zero, numeric.w + zero, zero + zero};
            doc->FUN_00991E80(r, 1);
        }
        ((unsigned char*)doc)[0x14d] |= 4;

        tf.GFxTextFormat::GFxTextFormat();
        pf.GFxTextParagraphFormat::GFxTextParagraphFormat();
        tf.FUN_009A13C0();
        pf.FUN_009A0650();
        GFxTextFormat* tfTemp = (GFxTextFormat*)temps.tfTempMem;
        tf.FUN_00925AC0(*tf.FUN_009A0EE0(tfTemp, *(GFxTextFormat*)(source.format + 0x30)));
        tfTemp->GFxTextFormat::~GFxTextFormat();
        GFxTextParagraphFormat* pfTemp = (GFxTextParagraphFormat*)temps.pfTempMem;
        pf.FUN_009A0710(*pf.FUN_009A08C0(pfTemp, (GFxTextParagraphFormat*)(source.format + 0x5c)));
        pfTemp->GFxTextParagraphFormat::~GFxTextParagraphFormat();
        ((FormatOwner*)doc->p10.p)->FUN_0098BFC0(&tf);
        ((FormatOwner*)doc->p10.p)->FUN_0098C0B0(&pf);
        doc->FUN_00990D60((int*)numeric.text->unk0, -1);
        doc->FUN_00995980();

        fieldWidth.number = FUN_00920130(doc->FUN_00996620() + 80.0);
        fieldWidth.type = 3;
        object->iface.FUN_00920270(&state->env->unk78, "textFieldWidth", &fieldWidth);
        if (fieldWidth.type >= 5)
            fieldWidth.FUN_00983360();
    }
    temps.fieldHeight.number = FUN_00920130(doc->FUN_00996660() + 80.0);
    temps.fieldHeight.type = 3;
    object->iface.FUN_00920270(&state->env->unk78, "textFieldHeight", &temps.fieldHeight);
    if (temps.fieldHeight.type >= 5)
        temps.fieldHeight.FUN_00983360();

    temps.width.number = FUN_00920130(doc->FUN_00996620());
    temps.width.type = 3;
    object->iface.FUN_00920270(&state->env->unk78, "width", &temps.width);
    if (temps.width.type >= 5)
        temps.width.FUN_00983360();

    temps.height.number = FUN_00920130(doc->FUN_00996660());
    temps.height.type = 3;
    object->iface.FUN_00920270(&state->env->unk78, "height", &temps.height);
    if (temps.height.type >= 5)
        temps.height.FUN_00983360();

    source.italic = (tf.unk28 >> 1) & 1;
    unsigned char bold = tf.unk28 & 1;
    const char* fontName = (const char*)tf.FUN_009A0850().p + 12;
    FontManager* fonts = ((FontManager*)doc->p14.p);
    int fontFlags = (bold ? 2 : 0) | (source.italic ? 1 : 0) | 16;
    FontRef* font = fonts->FUN_009A00F0(fontName, fontFlags, 1, 0);
    descent = 0;
    if (font) {
        FontMetrics* metrics = font->holder->metrics;
        numeric.ascent = metrics->ascent;
        descent = metrics->descent;
    } else {
        numeric.ascent = 0;
    }
    if (numeric.ascent == 0.0)
        numeric.ascent = 960.0;
    if (descent == 0.0)
        descent = 1024.0 - numeric.ascent;

    scratch.integer = tf.unk26;
    double size = FUN_00920140(FUN_00915B20((float)scratch.integer)) * 0.0009765625;
    double roundedDescent = FUN_00920130(size * descent);
    temps.ascentValue.type = 3;
    unsigned descentPixels = (unsigned)roundedDescent;
    unsigned ascentPixels = (unsigned)FUN_00920130(size * numeric.ascent);
    temps.ascentValue.number = (double)ascentPixels;
    object->iface.FUN_00920270(&state->env->unk78, "ascent", &temps.ascentValue);
    if (temps.ascentValue.type >= 5)
        temps.ascentValue.FUN_00983360();

    temps.descentValue.type = 3;
    temps.descentValue.number = (double)descentPixels;
    object->iface.FUN_00920270(&state->env->unk78, "descent", &temps.descentValue);
    if (temps.descentValue.type >= 5)
        temps.descentValue.FUN_00983360();

    state->result->FUN_00984200(object);
    if (font)
        FUN_00924950(font);
    pf.GFxTextParagraphFormat::~GFxTextParagraphFormat();
    tf.GFxTextFormat::~GFxTextFormat();
    doc->pRefCountImpl->pRelease(doc, 0);
    RefObj* saved = numeric.text;
    --saved->refs;
    if (*(&saved->refs) == 0)
        saved->FUN_009802B0();
    if (object)
        object->pRefCountImpl->pRelease(object, 0);
    ref->pRefCountImpl->pRelease(ref, 0);
}
