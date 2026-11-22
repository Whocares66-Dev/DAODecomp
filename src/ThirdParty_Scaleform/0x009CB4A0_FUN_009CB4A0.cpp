struct GFxASCharacter;
struct FUN_0097B320_t;
struct GASObject;
struct Interface { void (__fastcall *add)(GASObject*); void (__fastcall *release)(GASObject*, int); };
struct GASObject { int unk0, unk4; Interface* ops; };
struct FUN_0097B320_t { int refs; void ReleasePair(); };
struct GASStringNode { int pad[3]; int refs; void FUN_009802B0(); __forceinline void Release() { if (--refs == 0) FUN_009802B0(); } };
struct GASString { GASStringNode* node; };
struct State { GASObject* unk0; GASObject* unk4; unsigned char flags; };
struct GFxASCharacter {
    int unk0, unk4;
    struct Ops {
        void (__fastcall *add)(GFxASCharacter*);
        void (__fastcall *release)(GFxASCharacter*, int);
    }* ops;
    FUN_0097B320_t* FUN_0097DC20();
};
struct GASEnvironment;
struct GASValue { unsigned char type; char pad[3]; unsigned char flag; void FUN_00983360(); GASValue* FUN_00983020(State*, GASEnvironment*); int* FUN_00983980(GASString*, GASEnvironment*, int) const; GASObject* FUN_00983120(GASEnvironment*); GFxASCharacter* FUN_00982CA0(GASEnvironment*); };
struct GASFnCall { GASValue* FUN_00983430(unsigned); int unk0; GASValue* result; int pad[4]; GASEnvironment* env; int count; };
struct FUN_0095B880_t { void FUN_0095B880(const GASString&, FUN_0097B320_t*, GASObject*, const State&); };
struct GMemory { static void __stdcall Free(void*); };
FUN_0095B880_t* __fastcall FUN_00930D10(GASEnvironment*);
void __fastcall FUN_00980BF0(State*);
// Inserts a value using three arguments and releases temporary references.
// FUNCTION: 0x009CB4A0
void FUN_009CB4A0(GASFnCall* context) {
    GASValue* result = context->result;
    result->FUN_00983360();
    result->type = 0;
    if (context->count >= 3) {
        FUN_0095B880_t* table = FUN_00930D10(context->env);
        GASString key;
        context->FUN_00983430(0)->FUN_00983980(&key, context->env, -1);
        State value;
        context->FUN_00983430(2)->FUN_00983020(&value, context->env);
        FUN_0097B320_t* ref = 0;
        GASObject* object = 0;
        if (context->FUN_00983430(1)->type == 7) {
            GFxASCharacter* temp = context->FUN_00983430(1)->FUN_00982CA0(context->env);
            if (temp) {
                temp->ops->add(temp);
                FUN_0097B320_t* handle = temp->FUN_0097DC20();
                if (handle) ++handle->refs;
                ref = handle;
                temp->ops->release(temp, 0);
            }
        } else {
            GASObject* resolved = context->FUN_00983430(1)->FUN_00983120(context->env);
            if (resolved) resolved->ops->add(resolved);
            object = resolved;
        }
        table->FUN_0095B880(key, ref, object, value);
        result = context->result;
        result->FUN_00983360();
        result->type = 2;
        result->flag = 1;
        if (object) object->ops->release(object, 0);
        if (ref && --ref->refs <= 0) { ref->ReleasePair(); GMemory::Free(ref); }
        FUN_00980BF0(&value);
        key.node->Release();
    }
}

