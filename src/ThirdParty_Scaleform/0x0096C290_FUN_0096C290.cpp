struct Context { char pad[0x78]; struct Settings* settings; unsigned char version; };
struct Settings { char pad[0x294]; char flag; };
struct Node { virtual void f0(); virtual void f1(); virtual int f2(); };
struct ValueObject { char pad[0x10]; Node node; void FUN_009A6860(Context*, double*); };
struct Clip { char pad[0x6c]; Node node; };
struct Value { char FUN_00982F20(Context*); Clip* FUN_00982CA0(Context*); ValueObject* FUN_00983120(Context*); };
float FUN_00920110(float);
struct GFxASCharacter {
 virtual void slot1();
 virtual void slot2();
 virtual void slot3();
 virtual void slot4();
 virtual void slot5();
 virtual void slot6();
 virtual void slot7();
 virtual void slot8();
 virtual void slot9();
 virtual void slot10();
 virtual void slot11();
 virtual void slot12();
 virtual void slot13();
 virtual void slot14();
 virtual void slot15();
 virtual void slot16();
 virtual void slot17();
 virtual void slot18();
 virtual void slot19();
 virtual void slot20();
 virtual void slot21();
 virtual void slot22();
 virtual void slot23();
 virtual Context* vfunction23();
 bool vfunction61(int, Value*, int);
};
struct GFxSprite : GFxASCharacter {
 char pad[0x1c5]; unsigned char unk1C9, unk1CA;
 void FUN_00964E00(char); void FUN_0092A680(char); void FUN_0096BB70(Clip*); void FUN_00965500(float*);
 bool FUN_0096C290(int, Value*, int);
};
// Sets sprite properties from a value.
// FUNCTION: 0x0096C290
bool GFxSprite::FUN_0096C290(int id, Value* value, int flags) {
 if (GFxASCharacter::vfunction61(id,value,flags)) return true;
 switch(id) {
 case 4: case 5: case 12: return true;
 case 0x1c: FUN_00964E00(value->FUN_00982F20(vfunction23())); return true;
 case 0x21: unk1C9 = value->FUN_00982F20(vfunction23()) ? 1 : 2; return true;
 case 0x22: unk1CA = value->FUN_00982F20(vfunction23()) ? 1 : 2; return true;
 case 0x45: if(vfunction23()->settings->flag == 1) { FUN_0092A680(value->FUN_00982F20(vfunction23())); return true; } break;
 case 0x25: { Clip* p=value->FUN_00982CA0(vfunction23()); if(p && p->node.f2()==2) { FUN_0096BB70(p); return true; } FUN_0096BB70(0); return false; }
 case 0x24: if(vfunction23()->version >= 8) { Context* c=vfunction23(); ValueObject* p=value->FUN_00983120(c); if(p && p->node.f2()==0x11) { double d[4]; p->FUN_009A6860(c,d); float f[4]; f[0]=FUN_00920110((float)d[0]); f[1]=FUN_00920110((float)d[1]); f[2]=FUN_00920110((float)(d[2]-d[0])); f[3]=FUN_00920110((float)(d[3]-d[1])); FUN_00965500(f); } else FUN_00965500(0); return true; } break;
 }
 return false;
}
