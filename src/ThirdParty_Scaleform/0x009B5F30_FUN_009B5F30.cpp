class GASEnvironment;
class RefObj
{
  public:
    char *text;
    int unk4, unk8;
    int refs;
    void FUN_009802B0() throw();
};
class GASString
{
  public:
    RefObj *p;
    ~GASString() throw()
    {
        RefObj *q = p;
        --q->refs;
        if (q->refs == 0)
            q->FUN_009802B0();
    }
    operator const char *() const
    {
        return p->text;
    }
};
class GASValue
{
  public:
    unsigned char type;
    int pad[3];
    GASValue() : type(0)
    {
    }
    ~GASValue() throw()
    {
        if (type >= 5)
            FUN_00983360();
    }
    GASString FUN_00983980(GASEnvironment *, int) const throw();
    void FUN_00983360() throw();
};
class RCPtr
{
  public:
    int *p;
    void FUN_0090F6E0(const char *) throw();
    void FUN_0090F970(const char *) throw();
};
struct FUN_009B5F30_Class
{
    int pad[13];
    GASValue **values;
    unsigned count;
    int unk3c;
    RCPtr str;
    const char *FUN_009B5F30(GASEnvironment *, const char *);
};
// Converts the array values to strings and joins them with a separator.
// FUNCTION: 0x009B5F30
const char *FUN_009B5F30_Class::FUN_009B5F30(GASEnvironment *env, const char *separator)
{
    str.FUN_0090F6E0("");
    GASValue empty;
    for (unsigned i = 0; i < count; ++i)
    {
        if (i)
            str.FUN_0090F970(separator);
        if (values[i])
        {
            GASString text = values[i]->FUN_00983980(env, -1);
            str.FUN_0090F970(text);
        }
        else
        {
            GASString text = empty.FUN_00983980(env, -1);
            str.FUN_0090F970(text);
        }
    }
    return (const char *)str.p + 12;
}
