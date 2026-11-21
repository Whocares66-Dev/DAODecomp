class GFxSprite;
class UnknownObject { public: int FUN_0094D5E0(unsigned*); };
class FUN_00958000_Owner { public: char pad0[0xa18]; UnknownObject unkA18; char padA19[0xa74-0xa19]; unsigned unkA74; void FUN_00958000(int); };
class Event { public: virtual void f0(); virtual void f1(GFxSprite*); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual bool f6(); };
struct EventArray { Event** data; unsigned count; };
class GFxSpriteData { public: virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9(); virtual void f10(EventArray*, unsigned); };
void FUN_00966E50(void*, const char*, ...);
class GFxSprite { public: char pad0[0x98]; GFxSpriteData* unk98; FUN_00958000_Owner* unk9C; unsigned FUN_00965D30(); void FUN_00967AB0(unsigned); };
// Executes the actions for a frame and updates the current frame.
// FUNCTION: 0x00967AB0
void GFxSprite::FUN_00967AB0(unsigned frame) {
 unsigned index = frame;
 if (index != (unsigned)-1 && index < FUN_00965D30()) {
  int old = unk9C->unkA18.FUN_0094D5E0(&frame);
  EventArray events;
  unk98->f10(&events, index);
  for (unsigned i = 0; i < events.count; ++i) {
   Event* e = events.data[i];
   if (e->f6()) e->f1(this);
  }
  unk9C->unkA74 = frame;
  unk9C->FUN_00958000(old);
 } else FUN_00966E50((char*)this + 0x10, "Error: CallFrame('%d') - unknown frame\n", index);
}

