namespace GRenderer { class Cxform { public: Cxform(); float f[8]; }; }
struct Ref;
struct RefTarget { void* unk0; void (__fastcall *unk4)(Ref*, int); };
struct Ref { int unk0, unk4; RefTarget* unk8; };
struct Source { void FUN_00939640(Ref**, int); };
struct Input { int pad0[30]; Source* unk78; };
class GASObject {
public:
    GASObject(int);
    void vfunction16(Source**, Ref*);
    int pad0[12];
};
class GASColorTransformObject;
struct CTMid : public GASObject {
    __forceinline CTMid();
};
class GASColorTransformObject : public CTMid {
public:
    static int vftable;
    static int vftable_at_10;
    GASColorTransformObject(Input*);
    GRenderer::Cxform cx;
};
__forceinline CTMid::CTMid() : GASObject(0) {
    *(int*)this = (int)&GASColorTransformObject::vftable;
    *(int*)((char*)this + 0x10) = (int)&GASColorTransformObject::vftable_at_10;
}
// Initializes a color transform object from the input's source and releases the acquired reference.
// FUNCTION: 0x009C8A00
GASColorTransformObject::GASColorTransformObject(Input* input) {
    Source** source = &input->unk78;
    (*source)->FUN_00939640((Ref**)&input, 0x10);
    ((GASObject*)((char*)this + 0x10))->vfunction16(source, (Ref*)input);
    Ref* ref = (Ref*)input;
    if (ref) ref->unk8->unk4(ref, 0);
}
