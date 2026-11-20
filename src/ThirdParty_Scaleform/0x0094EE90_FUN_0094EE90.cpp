class GRenderer { public: class Cxform { public: float data[8]; Cxform(); }; };
class GMatrix2D { public: float data[6]; void SetIdentity(); };
class GFxRelease; struct GFxReleaseV { void* f0; void (__fastcall *f1)(GFxRelease*, int); }; class GFxRelease { public: int unk0, unk4; GFxReleaseV* unk8; };
struct Info { int value; GRenderer::Cxform cx; GMatrix2D matrix; int unk3C; float unk40; int unk44; int unk48; short unk4C; char unk4E; char unk4F; GFxRelease* unk50; Info(int v) { matrix.SetIdentity(); unk40=0.0f; value=v; unk48=0x40000; unk50=0; unk4E=0; unk4F=0; unk44=0; unk4C=0; unk3C=0; } };
class GFxCharacter { public: void FUN_0094D950(GRenderer::Cxform*, void*, int); };
struct Arg { int value; Arg(const Arg& a) : value(a.value) {} }; class GFxContext { public: GFxCharacter* FUN_00967120(GRenderer::Cxform*, int*, int, Arg, int); };
class GFxRemoveObject2 { public: int unk0; int unk4; Arg unk8; void FUN_0094EE90(GFxContext*, int); };
// Builds display information and applies it to the located character.
// FUNCTION: 0x0094EE90
void GFxRemoveObject2::FUN_0094EE90(GFxContext* context, int value) {
    Info info(value);
    GFxCharacter* p = context->FUN_00967120(&info.cx, &info.value, unk4, unk8, 0);
    if (p) p->FUN_0094D950(&info.cx, context, info.value);
    if (info.unk50) info.unk50->unk8->f1(info.unk50, 0);
}


