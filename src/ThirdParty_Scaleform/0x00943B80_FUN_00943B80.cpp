struct GRect { float x1,y1,x2,y2; };
struct GMatrix2D { float m[6]; void SetIdentity(); void EncloseTransform(GRect*, const GRect*); GMatrix2D& Prepend(const GMatrix2D&); };
namespace GRenderer { struct Cxform { float m[8]; Cxform(); }; }
struct Src943A50 { int a[7]; };
struct Obj943A50 { int a; short b; char c,d,e,f,g,h; int i; short j; char k,l,m,n,o,p; int q; short r,s; void Init() { a=0;b=0;c=0;d=0;e=0;f=0;g=0;h=0;i=0;j=0;k=0;l=0;m=0;n=0;o=0;p=0;q=0;r=0;s=0; } void Copy(const Src943A50&); };
struct TextDef { char pad[0x10]; GRect rect; GMatrix2D matrix; char pad38[12]; unsigned char flags; };
struct RenderContext { char pad[0x1c]; int flags; };
struct DisplayContext { RenderContext* context; };
struct View { char pad[0x88]; GRect rect; };
struct TextData { char pad[0xcc]; unsigned char flags; char padcd[3]; Src943A50 src; void FUN_009B0780(DisplayContext*, GMatrix2D*, GRenderer::Cxform*, bool, Obj943A50*, int); };
class GFxStaticTextCharacter {
public:
 virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual View* v16();
 char pad[0x68]; TextDef* def; TextData data;
 void FUN_0097B040(GMatrix2D*); void FUN_0097B100(GRenderer::Cxform*); void FUN_00943B80(DisplayContext*);
};
// Draws static text when its transformed bounds are visible or rendering is forced.
// FUNCTION: 0x00943B80
void GFxStaticTextCharacter::FUN_00943B80(DisplayContext* ctx) {
 TextDef* d = def;
 Obj943A50 obj;
 GMatrix2D mat;
 mat.SetIdentity();
 FUN_0097B040(&mat);
 bool visible;
 { GRect bounds;
 mat.EncloseTransform(&bounds, &d->rect);
 GRect* clip = &v16()->rect;
 visible = clip->y2 >= bounds.y1 && bounds.y2 >= clip->y1 && bounds.x2 >= clip->x1 && clip->x2 >= bounds.x1;
 }
 if (visible || (ctx->context->flags & 0x100)) {
  obj.Init();
  obj.Copy(data.src);
  if (d->flags & 1) { obj.d |= 3; obj.l |= 3; }
  mat.Prepend(d->matrix);
  GRenderer::Cxform cx;
  FUN_0097B100(&cx);
  data.FUN_009B0780(ctx, &mat, &cx, (unsigned char)(data.flags >> 1) & 1, &obj, 0);
  data.flags &= ~2;
 }
}





