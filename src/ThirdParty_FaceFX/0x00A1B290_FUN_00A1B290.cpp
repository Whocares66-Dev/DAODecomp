namespace OC3Ent
{
namespace Face
{
void __cdecl FxFree(void *, unsigned);
class FxName
{
  public:
    void *entry;
    FxName();
    FxName(const char *);
    ~FxName();
    FxName &FUN_00A099C0(const FxName &);
};
class FxFaceGraphNodeUserProperty;
template <class T> struct FxArray
{
    T *data;
    unsigned capacity, size;
    FxArray() : data(0), capacity(0), size(0)
    {
    }
    ~FxArray();
    void FUN_00A1A6E0(unsigned);
    void append(const T &);
};
} // namespace Face
} // namespace OC3Ent
using namespace OC3Ent::Face;
void *__fastcall FUN_00A09010(FxName **);
struct ArrayLike
{
    float *ptr;
    unsigned capacity, size;
};
struct Destination
{
    float *ptr;
    unsigned capacity, size;
    Destination *Copy(const ArrayLike *);
    Destination(const ArrayLike &src)
    {
        Copy(&src);
    }
    ~Destination()
    {
        FxFree(ptr, capacity * 4);
    }
};
struct Object
{
    unsigned a, b;
    Destination sub;
    Object(unsigned x, unsigned y, const ArrayLike &d) : a(x), b(y), sub(d)
    {
    }
};
struct Container
{
    Object *ptr;
    unsigned capacity, size;
    Container() : ptr(0), capacity(0), size(0)
    {
    }
    ~Container();
    void FUN_00A1ABD0(unsigned);
    void FUN_00A1ACD0(const Object *);
};
struct Table
{
    bool FUN_00A1A920(const char *, unsigned *);
};
class Stub
{
  public:
    virtual void vf();
    unsigned GetDword_0x40();
};
int __stdcall FUN_00A19AC0(Stub *);
struct SourceEntry
{
    int unk0[2];
    FxName *name;
    int unkC[2];
    unsigned val;
    ArrayLike data;
};
struct Source : Stub
{
    FxName name;
    int unk8[2];
    float x, y;
    unsigned unk18;
    SourceEntry *entries;
    unsigned unk20, count;
    int FUN_00A14000(int);
};
struct Context
{
    int unk0[3];
    Table *dummy;
};
class FUN_00A1B290_this
{
  public:
    int type;
    FxName name;
    float x, invx, y, invy, a, b, c;
    unsigned val;
    unsigned mode, unk2c;
    Container entries;
    FxArray<FxFaceGraphNodeUserProperty> props;
    int FUN_00A19AC0(Stub *);
    FUN_00A1B290_this(Source *, Context *);
};
// Initializes a mapping from a source's properties and named entries.
// FUNCTION: 0x00A1B290
FUN_00A1B290_this::FUN_00A1B290_this(Source *src, Context *ctx)
{
    type = FUN_00A19AC0(src);
    name.FUN_00A099C0(src->name);
    float t = src->x;
    x = t;
    invx = (t > 0.0f || t < 0.0f) ? 1.0f / t : 1.0f;
    t = src->y;
    y = t;
    invy = (t > 0.0f || t < 0.0f) ? 1.0f / t : 1.0f;
    a = b = c = 0.0f;
    unsigned value = src->unk18;
    val = value;
    mode = 3;
    unk2c = 0;
    unsigned count = src->GetDword_0x40();
    props.FUN_00A1A6E0(count);
    for (unsigned i = 0; i < count; ++i)
        props.append(*(FxFaceGraphNodeUserProperty *)src->FUN_00A14000(i));
    count = src->count;
    entries.FUN_00A1ABD0(count);
    for (unsigned i = 0; i < count; ++i)
    {
        SourceEntry &s = src->entries[i];
        FxName n((const char *)FUN_00A09010(&s.name));
        unsigned v = s.val;
        unsigned index = ~0u;
        ((Table *)((char *)ctx + 12))->FUN_00A1A920((const char *)FUN_00A09010((FxName **)&n), &index);
        Object obj(index, v, s.data);
        entries.FUN_00A1ACD0(&obj);
    }
}
