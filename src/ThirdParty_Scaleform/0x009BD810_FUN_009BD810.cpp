struct Object;
struct Dispatch
{
    void *unk0;
    void(__fastcall *release)(Object *, int);
};
struct Object
{
    int unk0, unk4;
    Dispatch *unk8;
};
struct GASValue
{
    unsigned char type;
    void FUN_00984200(Object *);
};
Object *FUN_0093ACF0();
void FUN_009A60A0();
typedef Object *(__thiscall *CreateObject)(void *, Object *, void *, int, int);
typedef void(__thiscall *SetRect)(Object *, char *, double *);
struct Rect
{
    double x, y, z, w;
};
__forceinline Rect convert(float *v)
{
    Rect r = {v[0], v[1], v[2], v[3]};
    return r;
}
// Creates a rectangle object, fills its properties, and assigns it to the
// result.
// FUNCTION: 0x009BD810
GASValue *__cdecl FUN_009BD810(GASValue *out, char *context, float *values)
{
    out->type = 0;
    char *data = *(char **)(context + 0x78);
    Object *value = ((CreateObject)FUN_0093ACF0)(context, *(Object **)(data + 0x280), data + 0x4c, 0, -1);
    Rect d = convert(values);
    ((SetRect)FUN_009A60A0)(value, context, &d.x);
    out->FUN_00984200(value);
    if (value)
        value->unk8->release(value, 0);
    return out;
}
