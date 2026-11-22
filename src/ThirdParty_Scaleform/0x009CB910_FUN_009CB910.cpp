struct Str { int pad[2]; int key; };
void __fastcall FUN_009808A0(Str*);
struct ContextData { char pad[0x124]; Str* a; Str* b; };
struct Context { ContextData* data; unsigned char mode; };
struct Value { unsigned char type, flags; short pad; int a,b,c; void FUN_00983360(); void FUN_00983480(const Value*); };
void __fastcall FUN_00983480(Value*, void*, const Value*);
struct GASValue { int data0, data1, data2; void FUN_00980E00(const GASValue*, unsigned char); void FUN_00980E50(const GASValue&); void FUN_00983ED0(const GASValue*); };
void __fastcall FUN_00980BF0(GASValue*);
struct Parent { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9(); virtual void f10(); virtual void f11(); virtual void f12(); virtual bool f13(Context*, Str**, GASValue*); };
struct Owner { char pad[0x10]; Parent parent; };
struct GASObject { char pad[4]; Owner* owner; char pad2[0x18]; GASValue v20; GASValue v2c; bool vfunction14(Context*, Str**, GASValue*); bool vfunction8(Context*, Str**, Value*); };
template<class T, class U> struct GASPrototype : GASObject { bool FUN_009CB910(Context*, Str**, GASValue*); };
struct GASEnvironment;
// Resolves two special names and delegates other lookups to GASObject.
// FUNCTION: 0x009CB910
bool GASPrototype<GASObject,GASEnvironment>::FUN_009CB910(Context* ctx, Str** name, GASValue* out) {
    Str** field = &ctx->data->b;
    bool first;
    if (ctx->mode > 6) first = *field == *name;
    else { if ((*name)->key == 0) FUN_009808A0(*name); first = (*field)->key == (*name)->key; }
    if (!first) {
        field = &ctx->data->a;
        bool second;
        if (ctx->mode > 6) second = *field == *name;
        else { if ((*name)->key == 0) FUN_009808A0(*name); second = (*field)->key == (*name)->key; }
        if (!second) return GASObject::vfunction14(ctx, name, out);
    }
    Value tmp; tmp.type = 0; tmp.flags = 0;
    Value result; result.type = 10;
    if (GASObject::vfunction8(ctx, name, &tmp)) result.FUN_00983480(&tmp);
    if (result.type != 10) {
        ((Value*)out)->FUN_00983480(&result);
        if (result.type >= 5) result.FUN_00983360();
        if (tmp.type >= 5) tmp.FUN_00983360();
        return true;
    }
    {
        GASValue state;
        state.FUN_00980E00(&v20, 0);
        if (first) state.FUN_00980E50(v2c);
        else { GASValue temp; temp.FUN_00980E00(&v20, 0); state.FUN_00980E50(temp); FUN_00980BF0(&temp); }
        Owner* parent;
        if (!state.data0 && (parent = owner) != 0) {
            bool ret = parent->parent.f13(ctx, name, out);
            FUN_00980BF0(&state);
            if (result.type >= 5) result.FUN_00983360();
            if (tmp.type >= 5) tmp.FUN_00983360();
            return ret;
        }
        out->FUN_00983ED0(&state);
        FUN_00980BF0(&state);
    }
    if (result.type >= 5) result.FUN_00983360();
    if (tmp.type >= 5) tmp.FUN_00983360();
    return true;
}



