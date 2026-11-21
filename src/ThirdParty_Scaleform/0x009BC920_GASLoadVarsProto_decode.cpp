#include <windows.h>
struct RefObj { int* data; int a,b,refs; void FUN_009802B0(); };
struct StringData { int a,b; volatile LONG refs; };
struct ScaleformStringRef { StringData* data; int GetLengthCached(); };
struct RCPtr { RefObj* p; };
struct GASEnvironment;
struct GASValue { int* FUN_00983980(int**, GASEnvironment*, int) const; };
struct Args { int unk0; int unk4; char* object; char pad[12]; GASEnvironment* env; int count; bool Check(int); void Run(const char*,int,int); GASValue* Get(unsigned); };
int** __fastcall FUN_0090F280(int**);
void FUN_00930B10(unsigned char*, int, RCPtr*);
void FUN_009BC620(GASEnvironment*, char*, ScaleformStringRef*);
namespace GMemory { void __stdcall Free(void*); }
struct GASLoadVarsProto { static void decode(void*); };
// FUNCTION: 0x009BC920
void GASLoadVarsProto::decode(void* p) {
    Args* args = (Args* volatile&)p;
    if (args->count > 0) {
        if (!args->Check(0x1b)) { args->Run("LoadVars",0,0); return; }
        char* obj = args->object ? args->object - 0x10 : 0;
        int* tmp;
        args->Get(0)->FUN_00983980(&tmp,args->env,-1);
        FUN_0090F280((int**)&p);
        unsigned char* input = (unsigned char*)tmp[0];
        FUN_00930B10(input, ((ScaleformStringRef*)&tmp)->GetLengthCached(), (RCPtr*)&p);
        FUN_009BC620(args->env,obj ? obj+0x10 : 0,(ScaleformStringRef*)&p);
        StringData* data = (StringData*)p;
        if (InterlockedExchangeAdd(&data->refs,-1)-1 == 0) GMemory::Free(data);
        RefObj* out = (RefObj*)tmp;
        if (--out->refs == 0) out->FUN_009802B0();
    }
}



