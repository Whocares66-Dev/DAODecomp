class GRefCountBaseImpl { public: GRefCountBaseImpl(); virtual ~GRefCountBaseImpl() throw() {} int pad[3]; };
struct GFxTextEditorKit;
struct Arg { int pad[2]; void (__thiscall **vt)(Arg*) throw(); };
class GFxTextEditorKit : public GRefCountBaseImpl {
public:
 GFxTextEditorKit(Arg* p) throw();
 virtual ~GFxTextEditorKit();
 Arg* volatile unk10; volatile int unk14,unk18,unk1C,unk20; volatile unsigned unk24,unk28; volatile float unk2C,unk30,unk34,unk38; volatile short unk3C,unk3E; volatile float unk40,unk44,unk48; volatile int unk4C,unk50; volatile unsigned unk54,unk58,unk5C,unk60; volatile short unk64;
};
// Initializes the text editor state and retains its associated object.
// FUNCTION: 0x00998E40
GFxTextEditorKit::GFxTextEditorKit(Arg* p) throw() {
 if (p) p->vt[0](p);
 unk10=p; unk14=0; unk18=0; unk1C=0; unk3C=0; unk40=0.0f; unk64=0; unk20=0; unk24=0xff000000; unk44=0.0f; unk48=-1.0f; unk2C=0.0f; unk30=0.0f; float z=0.0f; float v=z+z; unk34=v; unk38=v; unk54=0xff000000; unk58=0xffffffff; unk60=0xffffffff; unk5C=0xff808080;
}





