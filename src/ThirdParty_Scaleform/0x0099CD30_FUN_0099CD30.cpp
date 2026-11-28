struct Entry
{
    char pad[9];
    unsigned char flags;
    char rest[14];
};
struct Table
{
    unsigned pad;
    unsigned count;
    Entry entries[1];
};
struct Result
{
    Table **table;
    unsigned index;
};
struct Value
{
    int pad;
    unsigned char type;
};
class GASStringContext;
class GASString;
class GASObject
{
  public:
    char pad[4];
    Result *FUN_00938E40(Result *, unsigned *, int);
    void FUN_0099BB80(unsigned *);
    virtual bool DeleteMember(GASStringContext *, const GASString &);
};
// Removes a property when its entry is present and permits removal.
// FUNCTION: 0x0099CD30
bool GASObject::DeleteMember(GASStringContext *psc, const GASString &name)
{
    Value *value = (Value *)psc;
    unsigned *key = (unsigned *)&name;
    Result result;
    bool mode = value->type > 6;
    GASObject *members = (GASObject *)((char *)this + 8);
    Result *found = members->FUN_00938E40((Result *)&result, key, *(int *)&mode);
    Table **table = found->table;
    unsigned index = found->index;
    bool valid = table && *table && index <= (*table)->count;
    if (!valid)
        return false;
    if ((*table)->entries[index].flags & 2)
        return false;
    members->FUN_0099BB80(key);
    return true;
}
