struct State { int data[3]; };
void __fastcall FUN_00980BF0(State*);
void __fastcall FUN_009808A0(int*);
struct Value { unsigned char type; unsigned char flag; short pad; int a,b,c; void FUN_00983360(); void FUN_00983480(const Value*); };
void __fastcall FUN_00983480(Value*, void*, const Value*);
struct GASValue { int data[3]; void FUN_00980E00(const GASValue*, unsigned char); void FUN_00983ED0(const GASValue*); };
struct FUN_00980C80_owner { int data[3]; void FUN_00980E50(const FUN_00980C80_owner&); };
struct Names { char pad[0x124]; int* a; int* b; };
struct Context { Names* names; unsigned char type; };
struct Delegate { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9(); virtual void f10(); virtual void f11(); virtual void f12(); virtual bool f13(Context*, int**, GASValue*); };
struct Parent { char pad[16]; Delegate delegate; };
struct GASObject { void* vtable; Parent* parent; char pad[0x30]; GASValue value; FUN_00980C80_owner other; bool vfunction14(Context*, int**, GASValue*); bool vfunction8(Context*, int**, Value*); };
template<class T, class E> struct GASPrototype : GASObject { bool FUN_009C4540(Context*, int**, GASValue*); };
struct GASTransformObject; struct GASEnvironment;
// Resolves transform properties and delegates other property lookups.
// FUNCTION: 0x009C4540
bool GASPrototype<GASTransformObject,GASEnvironment>::FUN_009C4540(Context* ctx, int** name, GASValue* out) {
    int** p = &ctx->names->b;
    bool first;
    if (ctx->type > 6) first = *p == *name;
    else { if ((*name)[2] == 0) FUN_009808A0(*name); first = (*p)[2] == (*name)[2]; }
    if (!first) {
        p = &ctx->names->a;
        bool second;
        if (ctx->type > 6) second = *p == *name;
        else { if ((*name)[2] == 0) FUN_009808A0(*name); second = (*p)[2] == (*name)[2]; }
        if (!second) return GASObject::vfunction14(ctx,name,out);
    }
    Value temp; temp.type = 0; temp.flag = 0;
    Value result; result.type = 10;
    if (GASObject::vfunction8(ctx,name,&temp)) result.FUN_00983480(&temp);
    if (result.type != 10) ((Value*)out)->FUN_00983480(&result);
    else {
        GASValue local; local.FUN_00980E00(&value,0);
        if (first) ((FUN_00980C80_owner*)&local)->FUN_00980E50(other);
        else { GASValue tmp; tmp.FUN_00980E00(&value,0); ((FUN_00980C80_owner*)&local)->FUN_00980E50(*(FUN_00980C80_owner*)&tmp); FUN_00980BF0((State*)&tmp); }
        Parent* owner;
        if (!local.data[0] && (owner = parent) != 0) {
            bool ret = owner->delegate.f13(ctx,name,out);
            FUN_00980BF0((State*)&local);
            if (result.type >= 5) result.FUN_00983360();
            if (temp.type >= 5) temp.FUN_00983360();
            return ret;
        }
        out->FUN_00983ED0(&local);
        FUN_00980BF0((State*)&local);
    }
    if (result.type >= 5) result.FUN_00983360();
    if (temp.type >= 5) temp.FUN_00983360();
    return true;
}


