
namespace GMemory { void* __stdcall Alloc(unsigned int); }
inline void* operator new(unsigned int, void* p) { return p; }
struct GFxDrawingContext;
struct GRefCountVTable { void* unk0; void (__fastcall *Release)(GFxDrawingContext*, int); };
struct GFxDrawingContext {
    int unk0; int unk4;
    union { unsigned int unk8; GRefCountVTable* releaseTable; };
    GFxDrawingContext() throw();
};
bool __fastcall FUN_009DB930(GFxDrawingContext*);
void __fastcall FUN_009DB760(void*);
struct GFxSprite {
    int pad0[0x1b4 / 4];
    GFxDrawingContext* unk1B4;
    void FUN_00966B30(bool);
    void FUN_00969000();
};
// Creates a drawing context if needed and resets it when inactive.

struct State;
void __fastcall FUN_00980BF0(State*);
struct GASValue {
    unsigned char type; unsigned char a,b,c; int d,e,f;
    GASValue* FUN_00983020(GASValue*, unsigned int);
    void FUN_00980E50(GASValue*);
    void FUN_00983360();
};
struct GASMovieClipObject { void vfunction13(void*, void*, GASValue*, GASValue**); };


// Copies a value, dispatches it to the movie clip, and releases the temporary.

struct GFxStage2 { char pad0[0x20]; int value20; };
struct GFxStage1 { char pad0[0x1c]; GFxStage2* stage1c; };

class GFxSpriteDef {
public:
    virtual ~GFxSpriteDef();
    char pad0[0x10 - 4];
    GFxStage1* field10;
    int vfunction24();
};

// From src/ThirdParty_Scaleform/0x00969000_FUN_00969000.cpp
// FUNCTION: 0x00969000
void GFxSprite::FUN_00969000() {
    if (!unk1B4) {
        GFxDrawingContext* mem = (GFxDrawingContext*)GMemory::Alloc(0x90);
        GFxDrawingContext* p;
        if (mem) {
            mem->unk4 = 0x56471e89;
            mem->unk8 = 0x9fe1234a;
            p = new (mem) GFxDrawingContext;
        } else p = 0;
        if (unk1B4) unk1B4->releaseTable->Release(unk1B4, 0);
        unk1B4 = p;
    }
    if (!FUN_009DB930(unk1B4)) {
        FUN_00966B30(false);
        FUN_009DB760(unk1B4);
    }
}

// From src/ThirdParty_Scaleform/0x0096A440_FUN_0096A440.cpp
// FUNCTION: 0x0096A440
bool __fastcall FUN_0096A440(void* self, void*, int** env, GASValue* value)
{
    GASValue temp;
    ((GASValue*)((char*)self + 0x3c))->FUN_00980E50(value->FUN_00983020(&temp, 0));
    FUN_00980BF0((State*)&temp);
    *(unsigned char*)&value = 3;
    temp.type = 10;
    ((GASMovieClipObject*)((char*)self + 0x10))->vfunction13(env, *env + 0x49, &temp, &value);
    if (temp.type >= 5) temp.FUN_00983360();
    return true;
}

// From src/ThirdParty_Scaleform/0x0096BE70_FUN_0096BE70.cpp
// FUNCTION: 0x0096BE70
int GFxSpriteDef::vfunction24()
{
    return field10->stage1c->value20 + 0xc;
}
