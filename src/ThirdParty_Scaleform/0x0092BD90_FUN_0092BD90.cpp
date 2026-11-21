#include <string.h>
template<class T> struct GPoint { T x,y; };
struct RefPtr { int* p; void Release(); void FUN_0090F610(const char*, int); void FUN_0090F6E0(const char*); };
int** __fastcall FUN_0090F280(int**);
int __stdcall FUN_0090F020(const char*, const char*, int);
struct FUN_0091FB50_type { char pad[0x14]; char* unk14; bool Test(); };
struct FUN_00987A30_Object { char pad[0x28]; unsigned char flags; bool FUN_0098A530(FUN_0091FB50_type**, int*, int); };
typedef struct { char pad[0x10]; FUN_00987A30_Object* unk10; int FUN_009966F0(float,float); } AnonymousTarget;
struct Value { int type; int unk4; const char* text; int unkC; };
typedef struct { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void Invoke(const char*, Value*, Value*, int); } AnonymousRoot;
struct Event { int type; char pad[7]; signed char index; };
class GFxEditTextCharacter { public:
 virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual AnonymousRoot* v16();
 char pad[0x98]; AnonymousTarget* unk9C; char padA0[0x24]; unsigned short unkC4lo:1; unsigned short unkC4:1;
 bool FUN_0092BCE0(unsigned, GPoint<float>*, unsigned*);
 bool FUN_0092BD90(Event*);
};
// Handles a text event and invokes an asfunction link when present.
// FUNCTION: 0x0092BD90
bool GFxEditTextCharacter::FUN_0092BD90(Event* event) {
 if (event->type == 0x800) {
 if (((unsigned char)unkC4 ? true : false) && (unk9C->unk10->flags & 1)) {
  union { GPoint<float> point; FUN_0091FB50_type* item; };
  if (FUN_0092BCE0(event->index, &point, 0)) {
   int index = unk9C->FUN_009966F0(point.x, point.y);

   if (index != -1) {
   FUN_00987A30_Object* object = unk9C->unk10;
   if (object->FUN_0098A530(&item, 0, index) && item->Test()) {
    const char* text = item->unk14 + 12;
    AnonymousRoot* root = v16();
    if (root && FUN_0090F020(text, "asfunction:", 11) == 0) {
     text += 11;
     const char* comma = strchr(text, ',');
     RefPtr& str = *(RefPtr*)&event;
     FUN_0090F280(&str.p);
     Value arg; arg.type = 0;
     int count = 0;
     if (comma) { str.FUN_0090F610(text, comma-text); count = 1; arg.type = 4; arg.text = comma+1; }
     else str.FUN_0090F6E0(text);
     Value result; result.type = 0;
     root->Invoke((char*)str.p+12, &result, &arg, count);
     str.Release();
    }
   }
  }
 }
 }
 return true;
 }
 return false;
}

