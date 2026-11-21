struct GASEnvironment { int pad0[2]; char* end; char* begin; int pad10[3]; int count; };
struct RefObj { int pad0[3]; int refs; void FUN_009802B0() throw(); };
struct GASString { RefObj* node; ~GASString() throw() { RefObj* p = node; if (--p->refs == 0) p->FUN_009802B0(); } };
struct GASObjectInterface;
struct GASValue { GASString FUN_00983980(GASEnvironment*, int) const throw(); };
struct GASFnCall { int pad0[2]; GASObjectInterface* unk08; int pad0C[3]; GASEnvironment* env; int nargs; int position; GASValue* FUN_00983430(unsigned) const; };
void __cdecl FUN_009A44B0(GASEnvironment*, GASObjectInterface*, const GASString&, int, int) throw();
// Converts the first argument to an event name and broadcasts to the object's listeners.
// FUNCTION: 0x00923640
void FUN_00923640(const GASFnCall& fn) {
    GASString name = fn.FUN_00983430(0)->FUN_00983980(fn.env, -1);
    GASEnvironment* env = fn.env;
    FUN_009A44B0(env, fn.unk08, name, fn.nargs - 1,
        ((env->end - env->begin) >> 4) + env->count * 32 - 0x21);
}

