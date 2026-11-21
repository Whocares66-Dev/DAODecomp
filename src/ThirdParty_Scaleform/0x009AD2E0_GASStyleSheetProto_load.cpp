#include <new>
class GASStyleSheetProto { public: static void load(void*); };
class FUN_00982E20 { public: bool Check(int); };
class FUN_00982E40 { public: void Run(const char*, int, int); };
extern const char DAT_00B50920[];
class GASEnvironment;
class GASValue { public: int* FUN_00983980(int*, GASEnvironment*, int) const; };
class Value { public: unsigned char type; char pad1[3]; union { unsigned char byteValue; int words[3]; }; void FUN_00983360(); };
class State { public: bool FUN_00982E20(int); void FUN_00982E40(const char*, int, int); char* FUN_00983430(unsigned); };
class RefObj { public: char* data; int pad[2]; int refs; void FUN_009802B0(); };
class GASStyleSheetObject;
struct Args { int pad; Value* result; void* object; int padC[3]; GASEnvironment* env; int count; };
namespace GMemory { void* __stdcall Alloc(unsigned); }
class GFxCSSFileLoaderAndParserImpl { public: int unk0, unk4, unk8, rest[4]; GFxCSSFileLoaderAndParserImpl() throw(); };
class LinkHolder { public: void FUN_00954820(GASStyleSheetObject*, GFxCSSFileLoaderAndParserImpl*, const char*, int); };
LinkHolder* __fastcall FUN_00930D10(GASEnvironment*);
// FUNCTION: 0x009AD2E0
void GASStyleSheetProto::load(void* volatile self) {
 Args* a=(Args*)self;
 if (!((State*)a)->FUN_00982E20(0x1f)) { ((State*)a)->FUN_00982E40(DAT_00B50920,0,0); return; }
 void* b=a->object;
 if (b) { GASStyleSheetObject* d=(GASStyleSheetObject*)((char*)b-0x10); if (d) {
  if (!a->count) { Value* r=a->result; r->FUN_00983360(); r->type=2; r->byteValue=0; return; }
  RefObj* str;
  ((GASValue*)((State*)((void*&)self))->FUN_00983430(0))->FUN_00983980((int*)&str,a->env,-1);
  GFxCSSFileLoaderAndParserImpl* mem=(GFxCSSFileLoaderAndParserImpl*)GMemory::Alloc(0x1c);
  GFxCSSFileLoaderAndParserImpl* p;
  if (mem) { mem->unk4=0x56471e89; mem->unk8=0x9fe1234a; p=new(mem) GFxCSSFileLoaderAndParserImpl; } else p=0;
  FUN_00930D10(a->env)->FUN_00954820(d,p,str->data,0);
  Value* r=a->result; r->FUN_00983360(); r->type=2; r->byteValue=1;
  if (p) { void (__fastcall *release)(void*,int)=*(void (__fastcall **)(void*,int))(*(char**)((char*)p+8)+4); release(p,0); }
  RefObj* obj=str; obj->refs--; int* refs=&obj->refs; if (*refs==0) obj->FUN_009802B0();
 } }
}






