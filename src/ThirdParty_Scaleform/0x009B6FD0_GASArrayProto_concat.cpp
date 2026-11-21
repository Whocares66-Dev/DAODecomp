struct GASObject;
struct GASEnvironment;
struct GASArrayObject;
struct GASString { void* node; };

struct Dispatch {
    void* retain;
    void (__fastcall *release)(GASArrayObject*, int);
};
struct GASArrayObject {
    int unk0, unk4;
    Dispatch* unk8;
    void FUN_009B6E70(GASEnvironment*, struct GASValue*);
};
struct GASValue {
    unsigned char type;
    unsigned char p1, p2, p3;
    int v1, v2, v3;
    GASValue* FUN_00982B90(GASArrayObject*);
    void FUN_00983360();
    void FUN_00984200(GASArrayObject*);
};
struct GASGlobalContext {
    char pad[0x18];
    GASString unk18;
    char pad1[0x274];
    GASObject* unk290;
};
struct GASStringContext { GASGlobalContext* global; };
struct GASEnvironment {
    char pad[0x78];
    GASStringContext context;
};
struct GASFnCall {
    int unk0;
    GASValue* result;
    GASArrayObject* object;
    char pad[12];
    GASEnvironment* env;
    int nargs;
    bool FUN_00982E20(int);
    void FUN_00982E40(const char*, int, int);
    GASValue* FUN_00983430(unsigned);
};

GASArrayObject* __fastcall FUN_0093ACF0(
    GASEnvironment*, void*, GASObject*, const GASString&, int, int);


__forceinline GASObject* GetConstructor(GASEnvironment* env) {
    return (reinterpret_cast<GASGlobalContext*>(reinterpret_cast<unsigned&>(env->context.global)))->unk290;
}
__forceinline GASArrayObject* MakeArray(GASEnvironment* e, const GASString& name) {
    GASObject* constructor = GetConstructor(e);
    return FUN_0093ACF0(e, constructor, constructor, name, 0, -1);
}
class GASArrayProto {
public:
    static void concat(GASFnCall*);
};

// FUNCTION: 0x009B6FD0
void GASArrayProto::concat(GASFnCall* fn) {
    if (!fn->FUN_00982E20(7)) {
        fn->FUN_00982E40("Array", 0, 0);
        return;
    }

    GASArrayObject* array = fn->object
        ? (GASArrayObject*)((char*)fn->object - 0x10) : 0;
    GASGlobalContext* c = fn->env->context.global;
    GASArrayObject* result = MakeArray(fn->env, c->unk18);
    if (result) {
        GASValue value;
        value.FUN_00982B90(array);
        result->FUN_009B6E70(fn->env, &value);
        if (value.type >= 5)
            value.FUN_00983360();
        for (int i = 0; i < fn->nargs; ++i)
            result->FUN_009B6E70(fn->env, fn->FUN_00983430(i));
    }
    fn->result->FUN_00984200(result);
    if (result)
        result->unk8->release(result, 0);
}
