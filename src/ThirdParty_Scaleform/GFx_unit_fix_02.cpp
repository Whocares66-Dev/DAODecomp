// FLAGS: /O2 /Ob1 /Oy /GS- /EHsc /Gy /GF /MT /GR
template <class T> class __declspec(novtable) GFxLogBase;
#include "GFile.h"
#include "GFxLog.h"
#include "GASFnCall.h" // verified class header (tools/adopt.py)

class GFxEditTextCharacter;
struct GFxCharacterHandle;
class GFxMovieRoot;
struct GFxTextState;
struct GFxTextDefinition;
template <class T> struct GPoint
{
    T x, y;
    __forceinline GPoint &operator=(const GPoint &r)
    {
        x = r.x;
        y = r.y;
        return *this;
    }
};
struct GMatrix2D
{
    float a, b, c, d, e, f;
    void Transform(GPoint<float> *, const GPoint<float> &) const;
    void TransformByInverse(GPoint<float> *, const GPoint<float> &) const;
};
#pragma pack(push, 4)
struct Value_92B910
{
    unsigned char type;
    unsigned char pad1, pad2, pad3;
    double number;
    void FUN_00983360();
    double FUN_00983A20(int *);
};
#pragma pack(pop)
class GFxASCharacter
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual GFxMovieRoot *vfunction17();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual int *vfunction24();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual void vfA0();
    virtual void vfA4();
    virtual void vfA8();
    virtual void vfAC();
    virtual void vfB0();
    virtual void vfB4();
    virtual void vfB8();
    virtual void vfBC();
    virtual void vfC0();
    virtual void vfC4();
    virtual void vfC8();
    virtual void vfCC();
    virtual void vfD0();
    virtual void vfD4();
    virtual void vfD8();
    virtual void vfDC();
    virtual void vfE0();
    virtual void vfE4();
    virtual void vfE8();
    virtual void vfEC();
    virtual void vfF0();
    virtual void vfF4();
    virtual void vfF8();
    virtual void vfFC();
    virtual void vf100();
    virtual void vf104();
    virtual void vf108();
    virtual void vf10C();
    virtual void vf110();
    virtual void vf114();
    virtual void vf118();
    virtual void vf11C();
    virtual void vf120();
    virtual void vfunction74(int, int);
    char pad4[0x44];
    GMatrix2D matrix;
    char pad60[0x24];
    int *unk84;
    char pad88[0x10];
    GFxTextDefinition *unk98;
    GFxTextState *unk9C;
    char padA0[0x24];
    unsigned short unkC4;
    unsigned char SetStandardMember(int, Value_92B910 *, char);
    void OnFocus(int, int, int);
    GFxCharacterHandle *GetCharacterHandle();
};
struct GFxCharacterHandle
{
    int refs;
    ~GFxCharacterHandle();
};
struct Event_92DDF0
{
    int type;
    int unk4;
    short key;
    char padA[3];
    unsigned char unkD;
};
class GFxEditTextCharacter : public GFxASCharacter
{
  public:
    bool SetStandardMember(int, Value_92B910 *, char);
    void FUN_0092BF00(int, int, int);
    unsigned char FUN_00920730();
    unsigned char FUN_0092ABE0();
    bool OnKeyEvent(Event_92DDF0 *, unsigned *);
    bool OnCharEvent(int);
};
struct Tail
{
    int a, b, c;
    void FUN_00924FF0(const Tail &);
    void FUN_00926EA0();
    void FUN_00926260(const void *);
};
struct ActionRef
{
    int unk0, unk4;
    struct Dispatch
    {
        void *unk0;
        void(__fastcall *release)(ActionRef *, unsigned);
    } *unk8;
};
struct Action
{
    int unk0, type;
    GFxCharacterHandle *volatile pair;
    ActionRef *volatile ref;
    char pad[0x1c];
    void (*volatile callback)();
    Tail tail;
};
class GFxMovieRoot
{
  public:
    struct ActionQueueType
    {
        Action *InsertEntry(int);
    };
    char pad0[0x9ca];
    char unk9CA;
    char pad9CB[0xa18 - 0x9cb];
    ActionQueueType actions;
    bool FUN_0092B830(GFxEditTextCharacter *);
};
struct FUN_009966E0_owner
{
    int *FUN_009966E0();
};
struct Rect
{
    float x1, y1, x2, y2;
    __forceinline Rect(const Rect &r)
    {
        float y = r.y1, z = r.x2, w = r.y2;
        x1 = r.x1;
        y1 = y;
        x2 = z;
        y2 = w;
    }
};
class ScaleformUnknown
{
  public:
    int FUN_009884B0();
};
class Holder
{
  public:
    void FUN_00994170(unsigned, unsigned);
};
class ScaleformObject
{
  public:
    char pad0[0x10];
    Holder *unk10;
    char pad14[0x50];
    unsigned char unk64a : 1, unk64b : 1, unk64rest : 6;
    void FUN_00998740(bool, bool);
};
struct Flags
{
    int pad[25];
    volatile unsigned char bits;
    __forceinline bool IsEnabled() const
    {
        bool r = bits & 1;
        return r;
    }
    __forceinline bool IsAllowed() const
    {
        bool r = (unsigned char)(bits >> 1) & 1;
        return r;
    }
};
struct GFxTextState : FUN_009966E0_owner
{
    char pad0[0x10];
    ScaleformUnknown *unk10;
    char pad14[0x108];
    union {
        ScaleformObject *unk11C;
        Flags *flags;
    };
    void FUN_00991E80(const Rect &, int);
};

// From src/ThirdParty_Scaleform/0x00913F80_FUN_00913F80.cpp
typedef void(__thiscall *Fn0)(GFile *);
typedef void(__fastcall *Fn1)(GFile *, int);
struct Vt8
{
    Fn0 f0;
    Fn1 f1;
};

__forceinline void Read32(GFile *source, unsigned &v)
{
    v = 0;
    source->Read((UByte *)&v, 4);
}
struct Info
{
    char pad[0x14];
    int flags;
};
struct GFxZlibState
{
    virtual void vf0();
    virtual GFile *Create(GFile *);
};
struct GFxStream;
struct Record
{
    int ptr;
    int pad4, pad8;
    unsigned short version;
    void FUN_00913E50(GFxStream *, int);
};
__forceinline Record *GetRecord(Record *r)
{
    return r->ptr ? r : 0;
}
struct GFxStream
{
    virtual ~GFxStream() throw();
    int unk4;
    Info *info;
    int unkC;
    GFile *src;
    char flag14, flag15;
    char pad16[0x12];
    int pos, size, offset;
    unsigned char *buffer;
    int capacity;
    char storage[0x200];
    void Initialize(GFile *, GFxLog *, Info *);
    bool FUN_00915C40(int);
    void FUN_009165C0(float *);
    int FUN_00916220();
    void FUN_00915E80();
};
struct GFxSWFProcessInfo
{
    GFxStream Stream;
    int start, end, length, version;
    float bounds[4];
    float rate;
    unsigned frames, flags;
    Record record;
    bool Initialize(GFile *, GFxLog *, GFxZlibState *, Info *, bool);
};
// Reads an SWF header and initializes the stream.
// FUNCTION: 0x00913F80
bool GFxSWFProcessInfo::Initialize(GFile *file, GFxLog *log, GFxZlibState *zlib, Info *info, bool verbose)
{
    GFile *source = file;
    start = source->Tell();
    volatile unsigned hdr;
    volatile unsigned rawlen;
    Read32(source, (unsigned &)hdr);
    Read32(source, (unsigned &)rawlen);
    unsigned len = rawlen;
    end = start + len;
    flags = 0;
    unsigned header = hdr;
    unsigned ver = header >> 24;
    bool compressed = (unsigned char)header == 'C';
    unsigned magic = header & 0xffffff;
    length = len;
    version = ver;
    if (magic != 0x535746 && magic != 0x535743 && magic != 0x584647 && magic != 0x584643)
    {
        if (log)
            log->LogError("Error: GFxLoader read failed - file does not start with a "
                          "SWF header\n");
        return false;
    }
    if ((header & 0xff0000) == 0x580000)
        flags = 0x10;
    if (compressed)
        flags |= 1;
    if (!log || !info || !(info->flags & 1))
        verbose = false;
    if (verbose)
        log->LogMessageByType(GFxLog::Log_Parse, "SWF File version = %d, File length = %d\n", ver, len);
    ((Vt8 *)source->pRefCountImpl)->f0(source);
    GFile *stream = source;
    if (compressed)
    {
        if (!zlib)
        {
            if (log)
                log->LogError("Error: GFxLoader - unable to read compressed SWF data; "
                              "GFxZlibState is not set.\n");
            ((Vt8 *)source->pRefCountImpl)->f1(source, 0);
            return false;
        }
        if (verbose)
            log->LogMessageByType(GFxLog::Log_Parse, "SWF file is compressed.\n");
        stream = zlib->Create(source);
        ((Vt8 *)source->pRefCountImpl)->f1(source, 0);
        end = length - 8;
    }
    Stream.Initialize(stream, log, info);
    Stream.FUN_009165C0(bounds);
    Stream.flag15 = 0;
    if (Stream.size - Stream.pos < 2)
        Stream.FUN_00915C40(2);
    int p = (volatile int &)Stream.pos;
    unsigned char *&bytes = Stream.buffer;
    unsigned short r = (bytes[p + 1] << 8) | bytes[p];
    Stream.pos = p + 2;
    Stream.flag15 = 0;
    rate = (float)(r * 0.00390625);
    if (Stream.size - Stream.pos < 2)
        Stream.FUN_00915C40(2);
    p = Stream.pos;
    unsigned short n = (Stream.buffer[p + 1] << 8) | Stream.buffer[p];
    Stream.pos = p + 2;
    frames = n;
    if ((flags & 0x10) && (unsigned)(Stream.offset - Stream.size + Stream.pos) < (unsigned)end)
    {
        if (Stream.FUN_00916220() == 1000)
        {
            record.FUN_00913E50(&Stream, 1000);
            if (((unsigned)GetRecord(&record)->version & 0xffffff00u) != 0x200)
            {
                if (log)
                    log->LogError("Error: GFxLoader read failed - incompatible GFX file, "
                                  "version 2.x expected\n");
                if (stream)
                    ((Vt8 *)stream->pRefCountImpl)->f1(stream, 0);
                return false;
            }
            Stream.FUN_00915E80();
        }
        else
        {
            if (log)
                log->LogError("Error: GFxLoader read failed - no ExporterInfo tag in "
                              "GFX file header\n");
            if (stream)
                ((Vt8 *)stream->pRefCountImpl)->f1(stream, 0);
            return false;
        }
    }
    if (stream)
        ((Vt8 *)stream->pRefCountImpl)->f1(stream, 0);
    return true;
}

// From src/ThirdParty_Scaleform/0x0092B910_FUN_0092B910.cpp
__forceinline GPoint<float> Inverse(const GMatrix2D &m, const GPoint<float> &p)
{
    GPoint<float> r;
    m.TransformByInverse(&r, p);
    return r;
}
__forceinline GPoint<float> Transform(const GMatrix2D &m, const GPoint<float> &p)
{
    GPoint<float> r;
    m.Transform(&r, p);
    return r;
}
double FUN_00920140(double);
float FUN_00915B20(float);
// Updates position or text bounds for an edit text property.
// FUNCTION: 0x0092B910
bool GFxEditTextCharacter::SetStandardMember(int property, Value_92B910 *value, char flag)
{
    __declspec(align(64)) int alignment;
    GMatrix2D m;
    switch (property)
    {
    case 0: {
        m.a = matrix.a;
        m.b = matrix.b;
        m.c = matrix.c;
        m.d = matrix.d;
        m.e = matrix.e;
        m.f = matrix.f;
        double n = FUN_00920140(value->FUN_00983A20(vfunction24()));
        GPoint<float> p;
        p.y = (float)n;
        p.x = (float)n;
        p = Inverse(m, p);
        const float *bounds = (float *)unk9C->FUN_009966E0();
        p.x -= bounds[0];
        p = Transform(m, p);
        Value_92B910 v;
        v.number = FUN_00915B20(p.x);
        v.type = 3;
        if (GFxASCharacter::SetStandardMember(0, &v, 0))
        {
            if (unk84)
                unk84[0] = (int)(n > 0.0 ? n + 0.5 : n - 0.5);
            if (v.type >= 5)
                v.FUN_00983360();
            return true;
        }
        if (v.type >= 5)
            v.FUN_00983360();
        return false;
    }
    case 1: {
        double n = FUN_00920140(value->FUN_00983A20(vfunction24()));
        m.a = matrix.a;
        m.b = matrix.b;
        m.c = matrix.c;
        m.d = matrix.d;
        m.e = matrix.e;
        m.f = matrix.f;
        GPoint<float> p;
        p.x = 0.0f;
        p.y = (float)n;
        p = Inverse(m, p);
        const float *bounds = (float *)unk9C->FUN_009966E0();
        p.y -= bounds[1];
        p = Transform(m, p);
        Value_92B910 v;
        v.number = FUN_00915B20(p.y);
        v.type = 3;
        if (GFxASCharacter::SetStandardMember(1, &v, 0))
        {
            if (unk84)
                unk84[1] = (int)(n > 0.0 ? n + 0.5 : n - 0.5);
            if (v.type >= 5)
                v.FUN_00983360();
            return true;
        }
        if (v.type >= 5)
            v.FUN_00983360();
        return false;
    }
    case 8: {
        float n = (float)FUN_00920140(value->FUN_00983A20(vfunction24()));
        Rect r = *(Rect *)unk9C->FUN_009966E0();
        r.x2 = r.x1 + n;
        unk9C->FUN_00991E80(r, 1);
        unkC4 |= 0x2000;
        return true;
    }
    case 9: {
        float n = (float)FUN_00920140(value->FUN_00983A20(vfunction24()));
        Rect r = *(Rect *)unk9C->FUN_009966E0();
        r.y2 = r.y1 + n;
        unk9C->FUN_00991E80(r, 1);
        unkC4 |= 0x2000;
        return true;
    }
    case 2:
    case 3:
    case 10:
        unkC4 |= 0x2000;
    default:
        return GFxASCharacter::SetStandardMember(property, value, flag) ? true : false;
    }
}

// From src/ThirdParty_Scaleform/0x0092BF00_FUN_0092BF00.cpp
void __fastcall FUN_00998960(ScaleformObject *);
void __fastcall FUN_00998980(ScaleformObject *);
struct GFxTextDefinition
{
    char pad0[0x50];
    unsigned char unk50a : 3, unk50b : 1, unk50c : 1, unk50d : 1, unk50rest : 2;
};
// Updates focus-related text state and forwards the event to the base
// character.
// FUNCTION: 0x0092BF00
void GFxEditTextCharacter::FUN_0092BF00(int a, int b, int c)
{
    ScaleformObject *obj = unk9C->unk11C;
    if ((obj ? obj->unk64b : unk98->unk50d))
    {
        if (a == 1)
        {
            unsigned char flags = (unsigned char)(unkC4 >> 10);
            if (!(flags & 1) && c != a)
            {
                int value = unk9C->unk10->FUN_009884B0();
                vfunction74(0, value);
            }
            obj = unk9C->unk11C;
            if (obj)
            {
                FUN_00998960(obj);
                GFxMovieRoot *root = vfunction17();
                if (root)
                    root->unk9CA = 1;
            }
        }
        else if (a == 0 && obj)
        {
            unsigned char flags = (unsigned char)(unkC4 >> 9);
            if (!(flags & 1))
                obj->unk10->FUN_00994170(a, a);
            FUN_00998980(unk9C->unk11C);
            GFxMovieRoot *root = vfunction17();
            if (root)
                root->unk9CA = 1;
        }
    }
    obj = unk9C->unk11C;
    if ((obj ? obj->unk64a : unk98->unk50b))
    {
        if (!((obj ? obj->unk64b : unk98->unk50d)))
            return;
    }
    if (a == 1 && obj)
    {
        obj->FUN_00998740(a, a);
        GFxMovieRoot *root = vfunction17();
        if (root)
            root->unk9CA = 1;
    }
    GFxASCharacter::OnFocus(a, b, c);
}

// From src/ThirdParty_Scaleform/0x0092DDF0_FUN_0092DDF0.cpp
struct Value_92DDF0
{
    unsigned char type;
    int data;
    int extra1, extra2;
    void FUN_00983360();
};
void FUN_0092B280();
// Handles a keyboard event and queues an action.
// FUNCTION: 0x0092DDF0
bool GFxEditTextCharacter::OnKeyEvent(Event_92DDF0 *event, unsigned *flags)
{
    if (!(*flags & 0x20))
    {
        GFxMovieRoot *root = vfunction17();
        if (root && root->FUN_0092B830(this))
        {
            int type = event->type;
            if (type == 0x40 || type == 0x80)
            {
                if (unk9C->unk11C && (!FUN_00920730() || FUN_0092ABE0()))
                {
                    int key = event->key;
                    Tail args = {0, 0, 0};
                    key |= (event->unkD << 16);
                    Value_92DDF0 v;
                    v.type = 4;
                    if (type == 0x40)
                    {
                        v.data = 0;
                        args.FUN_00926260(&v);
                    }
                    else
                    {
                        v.data = 1;
                        args.FUN_00926260(&v);
                    }
                    if (v.type >= 5)
                        v.FUN_00983360();
                    v.type = 4;
                    v.data = key;
                    args.FUN_00926260(&v);
                    if (v.type >= 5)
                        v.FUN_00983360();
                    Action *a = root->actions.InsertEntry(4);
                    a->type = 4;
                    GFxCharacterHandle *ref = GetCharacterHandle();
                    if (ref)
                        ++ref->refs;
                    GFxCharacterHandle *old = a->pair;
                    if (old && --old->refs <= 0)
                    {
                        old->~GFxCharacterHandle();
                        GMemory::Free(old);
                    }
                    a->pair = ref;
                    void *obj = a->ref;
                    if (obj)
                    {
                        typedef void(__fastcall * Release)(void *, int);
                        Release f = (*(Release **)((char *)obj + 8))[1];
                        f(obj, 0);
                    }
                    a->ref = 0;
                    a->callback = FUN_0092B280;
                    a->tail.FUN_00924FF0(args);
                    args.FUN_00926EA0();
                }
                *flags |= 0x20;
                return true;
            }
        }
    }
    return false;
}

// From src/ThirdParty_Scaleform/0x0092DF90_FUN_0092DF90.cpp
struct Value_92DF90
{
    union {
        unsigned char type;
        int typeword;
    };
    int data;
    int more[2];
    void FUN_00983360();
    void FUN_00983480(const Value_92DF90 *);
};
void __fastcall FUN_00983480(Value_92DF90 *, void *, const Value_92DF90 *);
struct GFxArrayData_92DF90
{
    Value_92DF90 *data;
    unsigned size, capacity;
    void FUN_00924320(unsigned);
};
// Queues an action with two values when the character permits it.
// FUNCTION: 0x0092DF90
bool GFxEditTextCharacter::OnCharEvent(int arg)
{
    GFxMovieRoot *root = vfunction17();
    if (root)
    {
        Flags *flags = unk9C->flags;
        if (flags && (!flags->IsEnabled() || flags->IsAllowed()))
        {
            GFxArrayData_92DF90 arr = {0, 0, 0};
            Value_92DF90 v;
            v.type = 4;
            v.data = 2;
            arr.FUN_00924320(1);
            arr.data->FUN_00983480(&v);
            if (v.type >= 5)
                v.FUN_00983360();
            unsigned n = arr.size + 1;
            v.type = 4;
            v.data = arg;
            arr.FUN_00924320(n);
            arr.data[n - 1].FUN_00983480(&v);
            if (v.type >= 5)
                v.FUN_00983360();
            Action *a = root->actions.InsertEntry(4);
            a->type = 4;
            GFxCharacterHandle *p = GetCharacterHandle();
            if (p)
                ++p->refs;
            GFxCharacterHandle *old = a->pair;
            if (old && --old->refs <= 0)
            {
                old->~GFxCharacterHandle();
                GMemory::Free(old);
            }
            a->pair = p;
            ActionRef *ref = a->ref;
            if (ref)
                ref->unk8->release(ref, 0);
            a->ref = 0;
            a->callback = FUN_0092B280;
            a->tail.FUN_00924FF0((const Tail &)arr);
            arr.FUN_00924320(0);
            if (arr.data)
                GMemory::Free(arr.data);
        }
    }
    return true;
}

// From src/ThirdParty_Scaleform/0x00934040_FUN_00934040.cpp
struct GFxHolder
{
    virtual void f();
    virtual bool test();
};
struct ValueOps
{
    void FUN_00983360();
    bool FUN_00980F10(int);
    void FUN_00980CD0(GASFnCall *, int) throw();
};
void __fastcall FUN_00980BA0(State *, void *, void *, unsigned char);
void __fastcall FUN_00980BF0(State *);
void __fastcall FUN_00980CD0(GASValue *, void *, GASFnCall *, int);
bool __fastcall FUN_00980F10(GASValue *, void *, int);
void __cdecl FUN_009333D0(GFxHolder *, const char *, ...);
__forceinline GASFnCall::GASFnCall(int r, GASValue *o, unsigned int h, int a, int b) throw() : unk04(r), unk08((int)o)
{
    unk0C.FUN_00980BA0(0, 0);
    unk18 = h;
    unk1C = a;
    unk20 = b;
}
__forceinline GASFnCall::~GASFnCall()
{
    unk0C.FUN_00980BF0();
}

// Invokes a function value and reports a non-function invocation.
// FUNCTION: 0x00934040
bool GAS_Invoke(GASValue *value, GASValue *result, void *object, GFxHolder *holder, int a, int b, int c)
{
    GASValue local;
    value->FUN_00983020(&local, (unsigned)holder);
    if (result)
    {
        ((ValueOps *)result)->FUN_00983360();
        *(char *)result = 0;
    }
    if (((ValueOps *)&local)->FUN_00980F10(0))
    {
        {
            int storage[9];
            GASFnCall *call = (GASFnCall *)storage;
            call->GASFnCall::GASFnCall((int)result, (GASValue *)object, (unsigned)holder, a, b);
            ((ValueOps *)&local)->FUN_00980CD0(call, c);
            call->GASFnCall::~GASFnCall();
        }
        FUN_00980BF0((State *)&local);
        return true;
    }
    if (holder && holder->test())
        FUN_009333D0(holder, "Error: Invoked method is not a function\n");
    FUN_00980BF0((State *)&local);
    return false;
}
