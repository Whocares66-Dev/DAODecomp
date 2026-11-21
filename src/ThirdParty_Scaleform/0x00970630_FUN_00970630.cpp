struct GFxCharacter {
 virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual int f4();
 virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9(); virtual void f10(); virtual void f11(); virtual void f12(); virtual void f13(); virtual void f14(); virtual void f15(); virtual void f16(); virtual void f17(); virtual void f18(); virtual void f19(); virtual void f20(); virtual void f21(); virtual void f22(); virtual void f23(); virtual void f24(int*);
};
struct GFxRenderer { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9(); virtual void f10(int); virtual void f11(); };
struct ContextData { char pad[0x14]; GFxRenderer* renderer; };
struct Context { ContextData* data; char pad[0x18]; int unk1C; };
struct ButtonRecord { char pad[0x44]; unsigned char flags; char pad2[3]; };
struct ButtonDef { char pad[0x14]; ButtonRecord* records; unsigned count; };
struct CharacterData { char pad[0x1c]; int unk1C; };
struct GFxButtonCharacter {
 virtual void f00(); virtual void f01(); virtual void f02(); virtual void f03(); virtual void f04(); virtual void f05(); virtual void f06(); virtual void f07(); virtual void f08(); virtual void f09(); virtual void f10(); virtual void f11(); virtual void f12(); virtual void f13(); virtual void f14(); virtual void f15(); virtual void f16(); virtual void f17(); virtual void f18(); virtual void f19(); virtual void f20(); virtual void f21(); virtual void f22(); virtual void f23(); virtual void f24(); virtual void f25(); virtual void f26(); virtual void f27(); virtual void f28(); virtual void f29(); virtual void f30(); virtual void f31(); virtual void f32(); virtual void f33(); virtual void f34(); virtual void f35(); virtual void f36(); virtual void f37(); virtual void f38(); virtual void f39(); virtual void f40(); virtual void f41(); virtual void f42(); virtual void f43(); virtual void f44(); virtual void f45(); virtual void f46(); virtual void f47(); virtual void f48(); virtual void f49(); virtual void f50(); virtual void f51(); virtual void f52(); virtual void f53(); virtual void f54(); virtual void f55(); virtual void f56(); virtual void f57(); virtual void f58();
 char pad[0x70]; CharacterData* unk74; char pad78[0x20]; ButtonDef* unk98; char pad9c[4]; GFxCharacter** unkA0; char padA4[0x10]; int unkB4;
 void FUN_00970630(Context*);
};
// Displays active button characters using the context.
// FUNCTION: 0x00970630
void GFxButtonCharacter::FUN_00970630(Context* ctx) {
 unsigned i = 0;
 if (unk98->count) {
  int old = ctx->unk1C;
  ctx->unk1C = unk74->unk1C + 0x1c;
  GFxRenderer* renderer = ctx->data->renderer;
  unsigned offset = 0;
  if (i < unk98->count) do {
   GFxCharacter* child = unkA0[i];
   ButtonRecord* rec = &unk98->records[i];
   if (child) {
    if (unkB4 == 0) { if (rec->flags & 8) goto draw; else goto next; }
    else if (unkB4 == 1) { if (rec->flags & 2) goto draw; else goto next; }
    else if (unkB4 == 2) { if (rec->flags & 4) goto draw; else goto next; }
    else goto next;
 draw:
    renderer->f10(child->f4());
    child->f24((int*)ctx);
    renderer->f11();
   }
next:
   ++i;
  } while (i < unk98->count);
  ctx->unk1C = old;
  f58();
 }
}
