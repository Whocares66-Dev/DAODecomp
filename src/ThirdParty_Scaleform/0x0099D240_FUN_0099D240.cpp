#include "GRefCountBaseImpl.h" // verified class header (tools/adopt.py)
struct MemberTable
{
    int *table;
    bool FUN_0099C240(int *a, int *b);
    bool FUN_0099C290(int **a, int *b);
};
class GASStringContext;
class GASString;
class GASMember;
struct GASObject
{
    int unk0[1];
    MemberTable memberTable;
    virtual bool FindMember(GASStringContext *, const GASString &, GASMember *);
};
void __fastcall FUN_009808A0(int *self);
// Selects the member-table lookup path based on the environment byte at +4.
// FUNCTION: 0x0099D240
bool GASObject::FindMember(GASStringContext *psc, const GASString &name, GASMember *pmember)
{
    MemberTable *object = &memberTable;
    if (*((unsigned char *)psc + 4) > 6)
        return object->FUN_0099C240((int *)&name, (int *)pmember);
    int *node = *(int **)&name;
    int *key;
    if (node[2] == 0)
    {
        key = (int *)&name;
        FUN_009808A0(node);
    }
    else
    {
        key = (int *)&name;
    }
    return object->FUN_0099C290(&key, (int *)pmember);
}
