struct GASObject;
struct GASArrayObject;
struct GASString { void* node; };
struct Dispatch { void* retain; void (__fastcall *release)(GASArrayObject*, int); };
struct GASArrayObject { int unk0, unk4; Dispatch* unk8; char pad[0x28]; void** values; int size; void FUN_009B6F70(const void*); void FUN_009B6FB0(); };
struct GASEnvironment;
struct GASValue { double FUN_00983A20(GASEnvironment*); void FUN_00984200(GASArrayObject*); };
struct GASGlobalContext { char pad[0x18]; GASString unk18; char pad1[0x274]; GASObject* unk290; };
struct GASEnvironment { char pad[0x78]; GASGlobalContext* context; };
struct GASFnCall { int unk0; GASValue* result; GASArrayObject* object; char pad[12]; GASEnvironment* env; int nargs; bool FUN_00982E20(int); void FUN_00982E40(const char*, int, int); GASValue* FUN_00983430(unsigned); };
GASArrayObject* __fastcall FUN_0093ACF0(GASEnvironment*, void*, GASObject*, const GASString&, int, int);
__forceinline GASObject* GetConstructor(GASEnvironment* env) { return (reinterpret_cast<GASGlobalContext*>(reinterpret_cast<unsigned&>(env->context)))->unk290; }
__forceinline GASArrayObject* MakeArray(GASEnvironment* e, const GASString& name) { GASObject* constructor = GetConstructor(e); return FUN_0093ACF0(e, constructor, constructor, name, 0, -1); }
class GASArrayProto { public: static void slice(GASFnCall*); };
// FUNCTION: 0x009B7130
void GASArrayProto::slice(GASFnCall* fn) {
 if (!fn->FUN_00982E20(7)) { fn->FUN_00982E40("Array",0,0); return; }
 GASArrayObject* array = fn->object ? (GASArrayObject*)((char*)fn->object - 16) : 0;
 int start = 0; int end = array->size;
 if (fn->nargs >= 1) { start = (int)fn->FUN_00983430(0)->FUN_00983A20(fn->env); if (start < 0) { start += array->size; if (start < 0) start = 0; } if (start > array->size) start = array->size; }
 if (fn->nargs >= 2) { end = (int)fn->FUN_00983430(1)->FUN_00983A20(fn->env); if (end < 0) { end += array->size; if (end < 0) end = 0; } if (end > array->size) end = array->size; }
 GASGlobalContext* c = fn->env->context;
 GASArrayObject* result = MakeArray(fn->env, c->unk18);
 if (result) { for (; start < end; ++start) { void* v = array->values[start]; if (v) result->FUN_009B6F70(v); else result->FUN_009B6FB0(); } }
 fn->result->FUN_00984200(result);
 if (result) result->unk8->release(result, 0);
}

