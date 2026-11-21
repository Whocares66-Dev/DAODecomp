struct GASEnvironment;
struct RefObj { const char* text; int unk4, unk8; int refs; void FUN_009802B0(); };
__forceinline void Release(RefObj* p) { if (--p->refs == 0) p->FUN_009802B0(); }
struct ScaleformStringRef { RefObj* p; int GetLengthCached(); };
struct RefHolder { RefObj* p; void Assign(RefObj**); };
struct GASValue { unsigned char type; bool FUN_00982F20(GASEnvironment*) const; double FUN_00983A20(GASEnvironment*) const; RefObj** FUN_00983980(RefObj**, GASEnvironment*, int) const; };
struct ExternalValue { unsigned type; int unk4; union { bool b; double d; const char* str; unsigned short* wstr; }; };
struct FUN_009539F0_Object { int unk0[2]; RefHolder* items; unsigned capacity; int unk10[2]; unsigned count; void FUN_009539F0(unsigned); };
struct GMemoryBuffer { void* Resize(unsigned); };
namespace GUTF8Util { void __stdcall DecodeString(unsigned short*, const char*, int); }
struct FUN_00954910_Object { int unk0[0x9d8/4]; FUN_009539F0_Object* buffer; void FUN_00954910(GASEnvironment*, const GASValue*, ExternalValue*); };
__forceinline unsigned GetType(const GASValue* value) { switch(value->type) { case 0: return 0; case 2: return 2; case 1: return 1; case 3: case 4: return 3; default: return 4; } }
// Converts a GAS value to an external representation, retaining converted strings in a buffer.
// FUNCTION: 0x00954910
void FUN_00954910_Object::FUN_00954910(GASEnvironment* env, const GASValue* value, ExternalValue* out) {
 unsigned t = out->type; if (t & 16) { t &= ~16; } else t=GetType(value);
 switch(t) {
 case 0: out->type=0; return;
 case 2: { bool b=value->FUN_00982F20(env); out->type=2; out->b=b; return; }
 case 1: out->type=1; return;
 case 3: out->d=value->FUN_00983A20(env); out->type=3; return;
 case 4: { unsigned i=buffer->count++; if(buffer->capacity < buffer->count) buffer->FUN_009539F0(buffer->count); RefObj* s; RefHolder* slot = &buffer->items[i]; slot->Assign(value->FUN_00983980(&s,env,-1)); Release(s); const char* text=buffer->items[i].p->text; out->type=4; out->str=text; return; }
 case 5: { ScaleformStringRef s; value->FUN_00983980(&s.p,env,-1); unsigned short* dst=(unsigned short*)((GMemoryBuffer*)buffer)->Resize(s.GetLengthCached()*2+2); GUTF8Util::DecodeString(dst,s.p->text,-1); out->type=5; out->wstr=dst; Release(s.p); return; }
 }
}




