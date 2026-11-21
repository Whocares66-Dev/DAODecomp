struct Obj930FD0 { unsigned type, unk4; unsigned short key; unsigned char a,b,c,d; int Category() const; };
class GFxSprite;
class Holder { public: char pad[0xab4]; char unkAB4; bool Check(GFxSprite*); };
class GFxSprite {
public:
 virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
 virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
 virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
 virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
 virtual Holder* v16(); virtual void v17(); virtual void v18(); virtual void v19();
 virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
 virtual void v24(); virtual void v25(); virtual void v26(); virtual bool OnEvent(Obj930FD0*);
 bool FUN_00967B70(Obj930FD0*, unsigned*);
};
// Dispatches an event and generates keyboard activation events when appropriate.
// FUNCTION: 0x00967B70
bool GFxSprite::FUN_00967B70(Obj930FD0* e, unsigned* flags) {
 bool result = false;
 if (e->type == 0x40) {
  OnEvent(e);
  if (!(*flags & 1)) {
   int key = e->Category();
   if (key) {
    Obj930FD0 ev;
    ev.key = (unsigned short)key;
    ev.type = 0x20000; ev.unk4 = 0; ev.a=0; ev.b=0; ev.c=0; ev.d=0;
    result = OnEvent(&ev);
    if (result) *flags |= 1;
   }
  }
  Holder* h = v16();
  if (h->Check(this) && h->unkAB4 && (e->key == 13 || e->key == 32)) {
   Obj930FD0 ev;
   ev.type=0x400; ev.unk4=0; ev.key=0; ev.a=0; ev.b=255; ev.c=0; ev.d=0;
   OnEvent(&ev);
   ev.type=0x800; ev.unk4=0; ev.key=0; ev.a=0; ev.b=255; ev.c=0; ev.d=0;
   OnEvent(&ev);
  }
  return result;
 }
 return OnEvent(e);
}

