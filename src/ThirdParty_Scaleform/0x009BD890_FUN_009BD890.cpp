struct RefObj
{
    char pad[0x294];
    char unk294;
};
struct ContextOwner
{
    RefObj *p;
    bool FUN_0092A6D0(RefObj **, const char *);
};
struct Value
{
    unsigned char type;
    int pad[3];
    void FUN_00983360();
    void FUN_00983480(const Value *);
};
typedef Value GASValue;
struct Rect
{
    float x1, y1, x2, y2;
};
struct GASObject
{
    bool FUN_009C7860(char *, RefObj **, Value *);
};
struct GASStageCtorFunction : GASObject
{
    bool FUN_009BD890(char *, RefObj **, Value *);
};

void *__fastcall FUN_00930D10(char *);

GASValue *__cdecl FUN_009BD810(GASValue *, char *, float *);
// Retrieves the stage rectangle properties or delegates to the base object.
// FUNCTION: 0x009BD890
bool GASStageCtorFunction::FUN_009BD890(char *context, RefObj **name, Value *out)
{
    union {
        Rect r;
        GASValue v;
    };
    union {
        Rect tmp;
        GASValue v2;
    };
    ContextOwner *owner = (ContextOwner *)(context + 0x78);
    if (owner->p->unk294 == 1)
    {
        if (owner->FUN_0092A6D0(name, "visibleRect"))
        {
            void *root = FUN_00930D10(context);
            (*(Rect * (__thiscall ***)(void *, Rect *)) root)[26](root, &tmp);
            out->FUN_00983480(FUN_009BD810(&v, context, (float *)&tmp));
            if (v.type >= 5)
                v.FUN_00983360();
            return true;
        }

        if (owner->FUN_0092A6D0(name, "safeRect"))
        {
            void *root = FUN_00930D10(context);
            (*(Rect * (__thiscall ***)(void *, Rect *)) root)[27](root, &r);
            if (r.x1 >= r.x2 || r.y1 >= r.y2)
            {
                void *root = FUN_00930D10(context);
                Rect *p = (*(Rect * (__thiscall ***)(void *, Rect *)) root)[26](root, &tmp);
                float a = p->x1, b = p->y1, c = p->x2, d = p->y2;
                r.x1 = a;
                r.y1 = b;
                r.x2 = c;
                r.y2 = d;
            }
            out->FUN_00983480(FUN_009BD810(&v2, context, (float *)&r));
            if (v2.type >= 5)
                v2.FUN_00983360();
            return true;
        }
        if (owner->FUN_0092A6D0(name, "originalRect"))
        {
            void *root = FUN_00930D10(context);
            void *obj = (*(void *(__thiscall ***)(void *))root)[1](root);
            (*(Rect * (__thiscall ***)(void *, Rect *)) obj)[9](obj, &r);
            out->FUN_00983480(FUN_009BD810(&v2, context, (float *)&r));
            if (v2.type >= 5)
                v2.FUN_00983360();
            return true;
        }
        goto fallback;
    }
fallback:
    return FUN_009C7860(context, name, out);
}
