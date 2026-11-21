class GASStyleSheetProto { public: static void parseCSS(void*); };
class FUN_00982E20 { public: bool Check(int); };
class FUN_00982E40 { public: void Run(const char*, int, int); };
extern const char DAT_00B50920[];
class GASEnvironment;
class GASValue { public: int* FUN_00983980(int*, GASEnvironment*, int) const; };
class Value { public: unsigned char type; char pad1, pad2, pad3; union { unsigned char byteValue; int words[3]; }; void FUN_00983360(); };
class ValueCopy { public: Value* FUN_00982A50(const Value*); };
class State { public: char* FUN_00983430(unsigned); };
class RefObj { public: int data; int pad[2]; int refs; int pad10; int length; void FUN_009802B0(); };
struct Owner { char FUN_009AC050(int, int); };
struct BaseA { int a[4]; }; struct BaseB { int b[4]; }; struct Derived : BaseA, BaseB { int c[8]; };
struct Args { int pad; Value* result; BaseB* object; int padC[3]; GASEnvironment* env; int count; };
// FUNCTION: 0x009AC350
void GASStyleSheetProto::parseCSS(void* self) {
 Args* a = (Args*)self;
 if (!((FUN_00982E20*)self)->Check(0x1f)) { ((FUN_00982E40*)self)->Run(DAT_00B50920, 0, 0); return; }
 BaseB* b = a->object;
 if (b) { Derived* d = static_cast<Derived*>(b); if (d) {
  if (a->count < 1) { Value* r=a->result; r->FUN_00983360(); r->type=2; r->byteValue=0; return; }
  struct { RefObj* str; Value v; } local; ((ValueCopy*)&local.v)->FUN_00982A50((Value*)((State*)self)->FUN_00983430(0));
  ((GASValue*)&local.v)->FUN_00983980((int*)&local.str,a->env,-1);
  int length = local.str->length; int data = local.str->data; char result=((Owner*)((char*)d+0x30))->FUN_009AC050(data,length);
  Value* r=a->result; r->FUN_00983360(); r->byteValue=result; r->type=2;
  RefObj* obj=local.str; obj->refs--; int* refs=&obj->refs; if (*refs==0) obj->FUN_009802B0();
  if (local.v.type >= 5) local.v.FUN_00983360();
 } }
}





