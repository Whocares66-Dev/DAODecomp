struct GFxSprite;
struct ObjectLayout;
void __fastcall FUN_00965D60(ObjectLayout*);
struct Container { void FUN_009DAE60(int, float); void FUN_009DB720(); char data[12]; };
struct MovieState { char pad[0x1c]; int a; char pad2[0x14]; int b; __forceinline void setA(int v) { a = v; } __forceinline void setB(int v) { b = v; } };
struct Movie { char pad[0x9b8]; unsigned count; char pad2[0x5c]; MovieState state; };
struct Event { int type, value; short s; char a,b,c,d; __forceinline Event() : type(2), value(0), s(0), a(0), b(-1), c(0), d(0) {} };
struct Hooks { void (__fastcall *start)(GFxSprite*); void (__fastcall *end)(GFxSprite*, int); };
struct GFxSprite {
 virtual void f00(); virtual void f04(); virtual void f08(); virtual void f0c(); virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1c(); virtual void f20(); virtual void f24(); virtual void f28(); virtual void f2c(); virtual void f30(); virtual void f34(); virtual void f38(); virtual void f3c(); virtual void f40(); virtual void f44(); virtual void f48(); virtual void f4c(); virtual void f50(); virtual void f54(); virtual void f58(); virtual void f5c(); virtual void f60(); virtual void f64(); virtual void f68(); virtual void OnEvent(Event*);
 char pad4[4]; Hooks* hooks; char padc[0x80]; unsigned char flags; char pad8d[15]; Movie* movie; char pada0[4]; Container container; int state; unsigned frame;
 void FUN_0097DD20(); void FUN_00965DE0(int); void FUN_00966FD0(unsigned,bool,bool,int); void FUN_0096AB70(int, float);
};
// Advances the sprite and updates its child container.
// FUNCTION: 0x0096AB70
void GFxSprite::FUN_0096AB70(int advance, float delta) {
 if (flags & 12) return;
 hooks->start(this);
 if (movie->count > 0) FUN_0097DD20();
 int oldB = movie->state.b; int oldA = movie->state.a;
 if ((char)advance) {
  if (!state) {
   unsigned oldFrame = frame;
   FUN_00965D60((ObjectLayout*)this);
   if (frame != oldFrame) {
    FUN_00965DE0(frame);
    Event e; OnEvent(&e);
    FUN_00966FD0(frame, false, false, 4);
   } else { Event e; OnEvent(&e); }
  } else { Event e; OnEvent(&e); }
  if (!frame) container.FUN_009DB720();
 }
 MovieState* stateA = &movie->state; int newA = stateA->a; stateA->setA(oldA);
 MovieState* stateB = &movie->state; int newB = stateB->b; stateB->setB(oldB);
 container.FUN_009DAE60(advance, delta);
 if (newA != oldA) movie->state.a = newA;
 if (newB != oldB) movie->state.b = newB;
 hooks->end(this, 0);
}


