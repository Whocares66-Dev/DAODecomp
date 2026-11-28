struct Ref
{
    int pad[3];
    int count;
};
struct Key
{
    Ref *p;
    Key(const Key &x) : p(x.p)
    {
        ++p->count;
    }
};
struct State;
void __fastcall FUN_00980BF0(State *);
struct GASValue
{
    int data[3];
    void FUN_00980E00(const GASValue *, unsigned char);
};
struct Obj;
struct Ops
{
    void(__thiscall *add)(Obj *);
    void(__fastcall *release)(Obj *, int);
};
struct Obj
{
    int pad[2];
    Ops *ops;
};
struct Entry
{
    GASValue *(__cdecl *create)(GASValue *, void *);
    Obj *object;
};
Entry *__fastcall FUN_00939010(void *, Key);
// Looks up a cached object and creates it if needed.
// FUNCTION: 0x00939590
Obj *__fastcall FUN_00939590(void *self, void *, const Key &key)
{
    Entry *entry = FUN_00939010(self, key);
    if (entry)
    {
        Obj **result = &entry->object;
        if (!*result)
        {
            GASValue temp, value;
            GASValue *src = entry->create(&temp, self);
            value.FUN_00980E00(src, 0);
            FUN_00980BF0((State *)&temp);
            entry = FUN_00939010(self, key);
            Obj *p = *(Obj **)&value;
            result = &entry->object;
            if (p)
                p->ops->add(p);
            if (*result)
                (*result)->ops->release(*result, 0);
            *result = p;
            FUN_00980BF0((State *)&value);
        }
        return *result;
    }
    return 0;
}
