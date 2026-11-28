#include "GASFnCall.h" // verified class header (tools/adopt.py)
class GASArrayObject
{
  public:
    char pad[0x34];
    void **values;
    int size;
    __declspec(noinline) void FUN_009B6050();
};
__declspec(noinline) void GASArrayObject::FUN_009B6050()
{
    for (int i = 0, j = size - 1; i < j; ++i, --j)
    {
        void *t = values[i];
        values[i] = values[j];
        values[j] = t;
    }
}
struct GASValueMethods : GASValue
{
    void FUN_00984200(GASArrayObject *);
};
struct GASFnCallMethods : GASFnCall
{
    bool FUN_00982E20(int);
    void FUN_00982E40(const char *, int, int);
};
class GASArrayProto
{
  public:
    static void reverse(GASFnCall *);
};
// FUNCTION: 0x009B6160
void GASArrayProto::reverse(GASFnCall *fn)
{
    if (!static_cast<GASFnCallMethods *>(fn)->FUN_00982E20(7))
    {
        static_cast<GASFnCallMethods *>(fn)->FUN_00982E40("Array", 0, 0);
        return;
    }
    GASArrayObject *a = fn->unk08 ? (GASArrayObject *)((char *)fn->unk08 - 16) : 0;
    a->FUN_009B6050();
    reinterpret_cast<GASValueMethods *>(fn->unk04)->FUN_00984200(a);
}
