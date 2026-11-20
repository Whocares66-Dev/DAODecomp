struct GRefCountBaseImpl { GRefCountBaseImpl() throw(); virtual ~GRefCountBaseImpl() throw(); int pad04[3]; };
struct GMatrix2D { int words[6]; void SetIdentity() throw(); };
struct GFxTextImageDesc : GRefCountBaseImpl {
 int unk10,unk14,unk18,unk1C,unk20,unk24; GMatrix2D matrix;
 __forceinline GFxTextImageDesc() throw(); ~GFxTextImageDesc() throw();
};
GFxTextImageDesc::GFxTextImageDesc() throw() {
 unk10=0; unk14=0; *(volatile int*)&unk18=0; unk1C=0; unk20=0; unk24=0;
 matrix.SetIdentity();
}
int** __fastcall FUN_0090F280(int** p) throw();
struct GFxTextHTMLImageTagDesc : GFxTextImageDesc {
 int unk40,unk44,unk48,unk4C,unk50; unsigned char unk54;
 GFxTextHTMLImageTagDesc(); ~GFxTextHTMLImageTagDesc() throw();
};
// Initializes the image descriptor and its two string fields.
// FUNCTION: 0x00985990
GFxTextHTMLImageTagDesc::GFxTextHTMLImageTagDesc() {
 FUN_0090F280((int**)&unk40);
 FUN_0090F280((int**)&unk44);
 unk48=0; unk4C=0; unk54=0; unk50=-1;
}




