struct RefObj { const char* text; int pad[2]; int refs; void FUN_009802B0(); __forceinline void Release() { --refs; if (refs == 0) FUN_009802B0(); } };
struct GASEnvironment;
struct GASValue { unsigned char type; char pad[3]; unsigned char boolean; void FUN_00983360(); int* FUN_00983980(RefObj**, GASEnvironment*, int) const; };
struct GASLoadVarsObject { char pad[0x30]; double bytesLoaded; };
struct LinkHolder { void FUN_00954760(GASLoadVarsObject*, const char*, int); };
LinkHolder* __fastcall FUN_00930D10(GASEnvironment*);
struct Args { int unk0; GASValue* result; char* object; int unkC[3]; GASEnvironment* env; int count; bool Check(int); void Run(const char*, int, int); GASValue* Get(unsigned); };
struct GASLoadVarsProto { static void load(void*); };
// FUNCTION: 0x009BC350
void GASLoadVarsProto::load(void* p) {
    Args* args = (Args*)p;
    if (!args->count) {
        GASValue* result = args->result;
        result->FUN_00983360(); result->type = 2; result->boolean = 0;
        return;
    }
    if (!args->Check(0x1b)) { args->Run("LoadVars", 0, 0); return; }
    GASLoadVarsObject* obj = args->object ? (GASLoadVarsObject*)(args->object - 0x10) : 0;
    RefObj* text;
    args->Get(0)->FUN_00983980(&text, args->env, -1);
    obj->bytesLoaded = 0.0;
    FUN_00930D10(args->env)->FUN_00954760(obj, text->text, 0);
    GASValue* result = args->result;
    result->FUN_00983360(); result->type = 2; result->boolean = 1;
    text->Release();
}
