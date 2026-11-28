struct GFxTextFormat;
struct RefObj
{
    int pad[3];
    int refs;
    void FUN_009802B0() throw();
};
struct GStringData
{
    unsigned length;
    int pad[2];
    char text[1];
};
struct GString
{
    GStringData *p;
    __forceinline unsigned GetLength() const
    {
        return p->length & 0x7fffffff;
    }
    __forceinline const char *GetText() const
    {
        return p->text;
    }
    int FUN_0090EEA0() throw();
};
struct GFxTextFormat
{
    char pad[0x10];
    GString font, url;
    int unk18, unk1c;
    unsigned color;
    short spacing;
    unsigned short size;
    unsigned char flags, unk29;
    unsigned short presence;
    bool Hpcolor() const
    {
        return ((unsigned char)(presence >> 0) & 1) != 0;
    }
    bool Hpspacing() const
    {
        return ((unsigned char)(presence >> 1) & 1) != 0;
    }
    bool Hpfont() const
    {
        return ((unsigned char)(presence >> 2) & 1) != 0;
    }
    bool Hpsize() const
    {
        return ((unsigned char)(presence >> 3) & 1) != 0;
    }
    bool Hpbold() const
    {
        return ((unsigned char)(presence >> 4) & 1) != 0;
    }
    bool Hpitalic() const
    {
        return ((unsigned char)(presence >> 5) & 1) != 0;
    }
    bool Hpunderline() const
    {
        return ((unsigned char)(presence >> 6) & 1) != 0;
    }
    bool Hpkerning() const
    {
        return ((unsigned char)(presence >> 7) & 1) != 0;
    }
    unsigned Hpurl() const
    {
        return presence & 0x100;
    }
    GFxTextFormat &FUN_00925AC0(const GFxTextFormat &) throw();
    const GString &FUN_009A0850() const throw();
};
#pragma pack(push, 4)
float FUN_00915B20(float) throw();
struct Arg;
struct Environment;
struct StringHandle
{
    RefObj *p;
    StringHandle()
    {
    }
    __forceinline StringHandle &Create(Environment &, const GString &);
    StringHandle(RefObj *q) : p(q)
    {
        ++p->refs;
    }
    ~StringHandle()
    {
        if (!--p->refs)
            p->FUN_009802B0();
    }
};
struct Value
{
    union {
        unsigned char type;
        int header;
    };
    union {
        bool boolean;
        double number;
        RefObj *object;
    } data;
    int tail;
    void FUN_00983360() throw();
    Value()
    {
    }
    enum NullTag
    {
        Null
    };
    Value(NullTag) : type(1)
    {
    }
    Value(bool b) : type(2)
    {
        data.boolean = b;
    }
    Value &SetBool(bool b)
    {
        type = 2;
        data.boolean = b;
        return *this;
    }
    Value(double n) : type(3)
    {
        data.number = n;
    }
    Value &SetTwips(int n)
    {
        type = 3;
        data.number = FUN_00915B20((float)n);
        return *this;
    }
    Value &SetNumber(double n)
    {
        type = 3;
        data.number = n;
        return *this;
    }
    Value &SetString(const StringHandle &s)
    {
        type = 5;
        data.object = s.p;
        ++s.p->refs;
        return *this;
    }
    Value(const StringHandle &s) : type(5)
    {
        data.object = s.p;
        ++s.p->refs;
    }
    Value(float n) : type(3)
    {
        data.number = FUN_00915B20(n);
    }
    ~Value()
    {
        if (type >= 5)
            FUN_00983360();
    }
};
struct Pool
{
    RefObj *FUN_009803E0(const char *, unsigned) throw();
};
struct Environment
{
    char pad[0x22c];
    Pool pool;
    __forceinline StringHandle CreateString(const GString &s)
    {
        return StringHandle(pool.FUN_009803E0(s.p->text, s.p->length & 0x7fffffff));
    }
};
struct Context
{
    char pad[0x10];
    Environment env;
    char pad2[0x57];
    char mode;
};
struct Arg
{
    Context *context;
};
__forceinline StringHandle &StringHandle::Create(Environment &env, const GString &s)
{
    unsigned length = s.GetLength();
    const char *text = s.GetText();
    p = env.pool.FUN_009803E0(text, length);
    ++p->refs;
    return *this;
}
struct Object
{
    bool FUN_00920270(Arg *, const char *, const Value &) throw();
};
float FUN_00915B20(float) throw();
struct ScaleformTextFormatObject
{
    char pad[0x10];
    Object object;
    char pad2[0x1f];
    GFxTextFormat format;
    void FUN_009A2710(Arg *, GFxTextFormat *);
};
// Copies text formatting fields into script properties.
// FUNCTION: 0x009A2710
void ScaleformTextFormatObject::FUN_009A2710(Arg *arg, GFxTextFormat *fmt)
{
    format.FUN_00925AC0(*fmt);
    Value undefined(Value::Null);
    const Value *missing = &undefined;
    object.FUN_00920270(arg, "bold", fmt->Hpbold() ? (const Value &)Value().SetBool((fmt->flags & 1) != 0) : *missing);
    object.FUN_00920270(arg, "italic",
                        fmt->Hpitalic() ? (const Value &)Value().SetBool(((fmt->flags >> 1) & 1) != 0) : *missing);
    object.FUN_00920270(arg, "underline",
                        fmt->Hpunderline() ? (const Value &)Value().SetBool(((fmt->flags >> 2) & 1) != 0) : *missing);
    object.FUN_00920270(arg, "size", fmt->Hpsize() ? (const Value &)Value().SetTwips(fmt->size) : *missing);
    object.FUN_00920270(
        arg, "font",
        fmt->Hpfont() ? (const Value &)Value().SetString(StringHandle().Create(arg->context->env, fmt->FUN_009A0850()))
                      : *missing);
    object.FUN_00920270(arg, "color",
                        fmt->Hpcolor() ? (const Value &)Value().SetNumber((double)(fmt->color & 0xffffff)) : *missing);
    object.FUN_00920270(arg, "letterSpacing",
                        fmt->Hpspacing() ? (const Value &)Value().SetTwips(fmt->spacing) : *missing);
    object.FUN_00920270(arg, "kerning",
                        fmt->Hpkerning() ? (const Value &)Value().SetBool(((fmt->flags >> 3) & 1) != 0) : *missing);
    object.FUN_00920270(arg, "url",
                        fmt->Hpurl() && fmt->url.FUN_0090EEA0()
                            ? (const Value &)Value().SetString(StringHandle().Create(arg->context->env, fmt->url))
                            : *missing);
    if (arg->context->mode == 1)
        object.FUN_00920270(
            arg, "alpha",
            fmt->Hpcolor() ? (const Value &)Value().SetNumber((double)(fmt->color >> 24) * 100.0 / 255.0) : *missing);
}
