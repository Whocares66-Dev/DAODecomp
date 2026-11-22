struct GASObject;
struct GASArrayObject;
struct GASString { void* node; };
struct Dispatch { void* retain; void (__fastcall *release)(GASArrayObject*, int); };
struct GASEnvironment;
struct GASValue { unsigned char type; double FUN_00983A20(GASEnvironment*); void FUN_00984200(GASArrayObject*); void FUN_00983360(); };
struct GASArrayObject { int unk0, unk4; Dispatch* unk8; char pad[0x28]; void** values; int size; void FUN_009B6F70(const void*); void FUN_009B6FB0(); void FUN_009B68D0(int,int); void FUN_009B69D0(int,int); void FUN_009B6000(int,GASValue*); };
struct GASGlobalContext { char pad[0x18]; GASString unk18; char pad1[0x274]; GASObject* unk290; };
struct GASEnvironment { char pad[0x78]; GASGlobalContext* context; };
struct GASFnCall { int unk0; GASValue* result; GASArrayObject* object; char pad[12]; GASEnvironment* env; int nargs; bool FUN_00982E20(int); void FUN_00982E40(const char*, int, int); GASValue* FUN_00983430(unsigned); };
GASArrayObject* __fastcall FUN_0093ACF0(GASEnvironment*, void*, GASObject*, const GASString&, int, int);
__forceinline GASObject* GetConstructor(GASEnvironment* env) { return (reinterpret_cast<GASGlobalContext*>(reinterpret_cast<unsigned&>(env->context)))->unk290; }
__forceinline GASArrayObject* MakeArray(GASEnvironment* e, const GASString& name) { GASObject* constructor = GetConstructor(e); return FUN_0093ACF0(e, constructor, constructor, name, 0, -1); }
class GASArrayProto { public: static void splice(GASFnCall*); };
// FUNCTION: 0x009B7250
void GASArrayProto::splice(GASFnCall* fn) {
 if (!fn->FUN_00982E20(7)) { fn->FUN_00982E40("Array",0,0); return; }
 GASArrayObject* array = fn->object ? (GASArrayObject*)((char*)fn->object - 16) : 0;
 if (!fn->nargs) { GASValue* value = fn->result; value->FUN_00983360(); value->type=0; return; }
 int start = (int)fn->FUN_00983430(0)->FUN_00983A20(fn->env);
 if (start < 0) { start += array->size; if (start < 0) start = 0; }
 if (start > array->size) start = array->size;
 int count = array->size - start;
 if (fn->nargs >= 2) { count = (int)fn->FUN_00983430(1)->FUN_00983A20(fn->env); if (count < 0) count=0; if (count + start >= array->size) count=array->size-start; }
 GASGlobalContext* c=fn->env->context;
 GASArrayObject* result=MakeArray(fn->env,c->unk18);
 if (!result) return;
 for (int i=0;i<count;++i) { void* v=array->values[start+i]; if (v) result->FUN_009B6F70(v); else result->FUN_009B6FB0(); }
 fn->result->FUN_00984200(result);
 if (count) array->FUN_009B68D0(start,count);
 if (fn->nargs >= 3) { array->FUN_009B69D0(start,fn->nargs-2); for(int i=2;i<fn->nargs;++i) array->FUN_009B6000(start+i-2,fn->FUN_00983430(i)); }
 result->unk8->release(result,0);
}

