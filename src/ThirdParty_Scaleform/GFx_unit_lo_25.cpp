#include "GASFnCall.h" // verified class header (tools/adopt.py)

struct GFxHolder;
struct Value;
struct PathData
{
    int pad[3];
    int refs;
};
struct PathRef
{
    PathData *data;
};
struct Vtable
{
    void(__fastcall *add)(void *);
    void(__fastcall *release)(void *, void *);
};
struct Ref
{
    int pad[2];
    Vtable *table;
    char padc[0x60];
};
struct Value
{
    unsigned char type;
    int pad[3];
    void FUN_00983360();
    int FUN_00983120(GFxHolder *);
    int FUN_00982CA0(GFxHolder *);
    void FUN_00982CD0(Value *);
    void FUN_00980CD0(void *, int) throw();
    bool FUN_00983070(GFxHolder *, void *, Value *);
};
struct Args
{
    PathRef *path;
    Value *value;
    int a, b, c, d;
};
struct Stack
{
    Value *top;
    Value *base;
    Value *end;
    int pad[2];
    int index;
    void FUN_00925520();
    void FUN_00926290();
};
struct Root
{
    char pad[0xe0];
    PathRef path;
};
struct GFxHolder
{
    char pad[8];
    Stack stack;
    char pad20[0x54];
    Ref *ref;
    Root *root;
    bool FUN_00933650(Args *);
    bool FUN_0093CD50(Args *);
    bool FUN_0093D7E0(PathRef *, Value &, int, int, int, int);
};
void __fastcall FUN_00980BA0(State *, void *, void *, unsigned char) throw();
void __fastcall FUN_00980BF0(State *) throw();
void __fastcall FUN_00980CD0(Value *, void *, void *, int) throw();
bool __fastcall FUN_00983070(Value *, void *, GFxHolder *, void *, Value *);
inline GASFnCall::GASFnCall(int a, int b, int c, int d, int e) : unk04(a), unk08(b)
{
    unk0C.FUN_00980BA0(0, 0);
    unk18 = c;
    unk1C = d;
    unk20 = e;
}
inline GASFnCall::~GASFnCall()
{
    FUN_00980BF0(&unk0C);
}
__forceinline Ref *Retain(Ref *p)
{
    if (p)
        p->table->add(p);
    return p;
}
// Resolves a value and invokes its accessor when necessary.
// From src/ThirdParty_Scaleform/0x0093D7E0_FUN_0093D7E0.cpp
// FUNCTION: 0x0093D7E0
bool GFxHolder::FUN_0093D7E0(PathRef *path, Value &value, int a, int b, int c, int d)
{
    Args args;
    Value temp;
    void *context;
    Ref *obj;
    args.path = path;
    args.value = &value;
    args.a = a;
    args.b = b;
    args.c = c;
    args.d = d;
    bool result = FUN_00933650(&args);
    if (result && value.type == 9)
    {
        context = 0;
        temp.type = 0;
        args.path = &root->path;
        args.value = &temp;
        args.a = a;
        args.b = 0;
        args.c = 0;
        args.d = 0;
        if (FUN_0093CD50(&args))
        {
            int p = temp.FUN_00983120(this);
            context = p ? (void *)(p + 16) : 0;
            obj = Retain((Ref *)temp.FUN_00982CA0(this));
        }
        else
            obj = Retain(ref);
        void *target = obj ? (char *)obj + 0x6c : context;
        Value *output = (&value);
        output->FUN_00983070(this, target, output);
        if (temp.type >= 5)
            temp.FUN_00983360();
        if (obj)
            obj->table->release(obj, 0);
    }
    else if (value.type == 12)
    {
        Value &local = *(Value *)&args;
        PathRef *rootPath = &root->path;
        b = 0;
        local.type = 0;
        if (FUN_0093D7E0(rootPath, local, a, 0, 0, 0))
        {
            int p = local.FUN_00983120(this);
            b = p ? p + 16 : 0;
            obj = Retain((Ref *)local.FUN_00982CA0(this));
        }
        else
            obj = Retain(ref);
        value.FUN_00982CD0(&temp);
        Stack &st = stack;
        ++st.top;
        if (st.top >= st.end)
            st.FUN_00925520();
        Value *top = st.top;
        if (top)
        {
            top->type = 5;
            PathData *data = path->data;
            *(PathData **)&top->pad[0] = data;
            ++data->refs;
        }
        value.FUN_00983360();
        value.type = 0;
        context = obj ? (char *)obj + 0x6c : (void *)b;
        int index = (st.top - st.base) + st.index * 32 - 32;
        {
            GASFnCall call((int)&value, (int)context, (int)this, 1, index);
            temp.FUN_00980CD0(&call, 0);
        }
        if (st.top->type >= 5)
            st.top->FUN_00983360();
        --st.top;
        if (st.top < st.base)
            st.FUN_00926290();
        FUN_00980BF0((State *)&temp);
        if (local.type >= 5)
            local.FUN_00983360();
        if (obj)
            obj->table->release(obj, 0);
    }
    return result;
}

struct Input;
struct Result
{
    float controlX, controlY, endX, endY;
    bool curved;
};
struct InputRecord
{
    unsigned char *unk0;
    unsigned count, end;
    int x, y, flags;
    unsigned mask;
    short *p16;
    int *p32;
    float scale;
    void FUN_00946AB0(Input *) throw();
    void FUN_00945AF0(Result *, bool) throw();
};
struct Input
{
    int unk0;
    unsigned char *data;
    int pad[4];
    unsigned pos, end;
    float scale;
    void FUN_00946C10(unsigned *, unsigned *, unsigned *) throw();
    void FUN_00946CB0(InputRecord *) throw();
};
struct Point
{
    float x, y;
};
struct ArrayData
{
    unsigned count, capacity, unk8;
    Point **pages;
    unsigned growth;
    void FUN_00947070(unsigned) throw();
};
struct Path
{
    int unk0;
    unsigned count, start;
    int unkC, unk10, index;
};
struct PathArray
{
    unsigned count, capacity, unk8;
    Path **pages;
    unsigned growth;
};
struct FUN_009D0C90
{
    int data[5];
    void Dispose() throw();
};
struct Object
{
    float value;
    float unk4;
    ArrayData points;
    PathArray paths;
    Path *current;
    int pad[7];
    __forceinline ~Object() throw()
    {
        ((FUN_009D0C90 *)((char *)this + 28))->Dispose();
        ((FUN_009D0C90 *)((char *)this + 8))->Dispose();
    }
    void FUN_009D5830() throw();
    bool FUN_009D5DC0(float, float, bool) throw();
    void FUN_009D5810(float) throw();
    void FUN_009D6050(int, int, int, float, float) throw();
    void FUN_009D63C0(float, float, float, float) throw();
};
struct ScaleformSettings00947160
{
    int data[20];
};
struct Shape
{
    int data[20];
    void FUN_009D5810(float) throw();
    bool FUN_009D5DC0(float, float, bool) throw();
};
struct FUN_009CDD70_this
{
    float width, absWidth;
    int join, cap1, cap2;
    float miter;
    int rest[4], limit;
    char flag;
    __forceinline ~FUN_009CDD70_this() throw()
    {
        ((FUN_009D0C90 *)((char *)this + 24))->Dispose();
    }
    void FUN_009CDD70(Path *, float *, bool) throw();
};
struct Matrix
{
    void FUN_009D42A0(float *, float *) throw();
};
struct Style
{
    int unk0;
    unsigned short width;
    char pad[10];
    unsigned short flags;
    short pad2;
    float miter;
};
struct ScaleformObject
{
    virtual void f0() throw();
    virtual void f1() throw();
    virtual void f2() throw();
    virtual void f3() throw();
    virtual void f4() throw();
    virtual void f5() throw();
    virtual void f6() throw();
    virtual void f7() throw();
    virtual void f8() throw();
    virtual void f9() throw();
    virtual void f10() throw();
    virtual Style *f11(int *) throw();
    char pad[40];
    unsigned char flags;
    bool FUN_0094B2E0(Input *, Matrix *, float, float) throw();
};
extern void __fastcall FUN_00945E70(Input *) throw();
extern bool FUN_00945FE0(float, float, float, float, float, float, float, float) throw();
extern InputRecord *__fastcall FUN_00946AB0(InputRecord *, void *, Input *) throw();
extern void __fastcall FUN_00946CF0(Input *) throw();
extern void __fastcall FUN_00947070(ArrayData *, void *, unsigned) throw();
extern ScaleformSettings00947160 *__fastcall FUN_00947160(ScaleformSettings00947160 *) throw();

extern void __fastcall FUN_009D5830(Shape *) throw();
extern void __fastcall FUN_009D6050(Object *, void *, int, int, int, float, float) throw();
extern void __fastcall FUN_009D63C0(Object *, void *, float, float, float, float) throw();
void Input::FUN_00946C10(unsigned *a, unsigned *b, unsigned *c) throw()
{
    unsigned char *p = data;
    unsigned char t = *p;
    if ((t & 1) == 0 && (t & 6) != 2)
    {
        if ((t & 7) != 0)
        {
            if ((t & 6) == 4)
            {
                unsigned short *w = (unsigned short *)((unsigned)(p + 2) & ~1u);
                *a = *w++;
                *b = *w++;
                *c = *w;
                return;
            }
            unsigned *d = (unsigned *)((unsigned)(p + 4) & ~3u);
            *a = *d++;
            *b = *d++;
            *c = *d;
        }
    }
    else
    {
        *a = *++p;
        *b = *++p;
        *c = *++p;
    }
}

// Tests a point against packed shape paths and their strokes.
// From src/ThirdParty_Scaleform/0x0094B2E0_FUN_0094B2E0.cpp
// FUNCTION: 0x0094B2E0
bool ScaleformObject::FUN_0094B2E0(Input *input, Matrix *matrix, float x, float y) throw()
{
    int count = 0;
    Style *styles = f11(&count);
    bool stroke = count && (flags & 0x40);
    FUN_009CDD70_this settings;
    settings.width = 1;
    settings.absWidth = 1;
    settings.join = 3;
    settings.cap1 = 2;
    settings.miter = 4;
    settings.cap2 = 2;
    settings.rest[0] = 0;
    settings.rest[1] = 0;
    settings.rest[2] = 0;
    settings.rest[3] = 0;
    settings.limit = 64;
    settings.flag = 0;
    Object object;
    Object shape;
    FUN_00947160((ScaleformSettings00947160 *)&object);
    FUN_00947160((ScaleformSettings00947160 *)&shape);
    object.FUN_009D5810(20.0f);
    shape.FUN_009D5810(object.value);
    unsigned inside = 0;
    while (input->pos < input->end)
    {
        if (!(*input->data & 7))
        {
            if (inside)
                return true;
            if (input->pos < input->end)
            {
                ++input->data;
                ++input->pos;
                FUN_00945E70(input);
            }
            inside = 0;
        }
        else
        {
            unsigned aa, bb, c;
            input->FUN_00946C10(&aa, &bb, &c);
            unsigned b = bb, a = aa;
            if (!(c > 0) && ((!a) == (!b)))
                FUN_00946CF0(input);
            else
            {
                InputRecord state;
                state.FUN_00946AB0(input);
                float sx = state.x * state.scale, sy = state.y * state.scale;
                if (matrix)
                    matrix->FUN_009D42A0(&sx, &sy);
                if (stroke && c > 0)
                    object.FUN_009D6050(-1, -1, c - 1, sx, sy);
                while (state.count < state.end)
                {
                    Result edge;
                    state.FUN_00945AF0(&edge, false);
                    if (matrix)
                        matrix->FUN_009D42A0(&edge.endX, &edge.endY);
                    float x0 = sx, y0 = sy, x1 = edge.endX, y1 = edge.endY;
                    if (edge.endY < sy)
                    {
                        x0 = edge.endX;
                        x1 = sx;
                        y0 = edge.endY;
                        y1 = sy;
                    }
                    if (edge.curved)
                    {
                        if (matrix)
                            matrix->FUN_009D42A0(&edge.controlX, &edge.controlY);
                        if ((!a) != (!b) && FUN_00945FE0(x0, y0, edge.controlX, edge.controlY, x1, y1, x, y))
                            inside ^= 1;
                    }
                    else if (((!a) != (!b)) && y >= y0 && y < y1)
                    {
                        x0 = (y1 - y0) * (x - x1) - (y - y1) * (x1 - x0);
                        if (x0 > 0.0f)
                            inside ^= 1;
                    }
                    if (stroke && c > 0)
                    {
                        if (edge.curved)
                            object.FUN_009D63C0(edge.controlX, edge.controlY, edge.endX, edge.endY);
                        else
                        {
                            unsigned page = object.points.count >> 8;
                            Point point = {edge.endX, edge.endY};
                            if (page >= object.points.capacity)
                                object.points.FUN_00947070(page);
                            object.points.pages[page][object.points.count & 255] = point;
                            ++object.points.count;
                            ++object.current->count;
                        }
                    }
                    sx = edge.endX;
                    sy = edge.endY;
                }
                input->FUN_00946CB0(&state);
            }
        }
    }
    if (inside)
        return true;
    for (unsigned i = 0; i < object.paths.count; ++i)
    {
        Path *path = &object.paths.pages[i >> 6][i & 63];
        Style *style = &styles[path->index];
        float width = style->width < 20.0 ? 20.0f : (float)style->width;
        settings.width = width * 0.5;
        settings.absWidth = settings.width < 0 ? -settings.width : settings.width;
        unsigned v = style->flags & 0x30;
        int join;
        switch (v)
        {
        case 0x10:
            join = 4;
            break;
        default:
            join = v == 0x20 ? 0 : 3;
            break;
        }
        settings.join = join;
        v = style->flags & 0xc0;
        int cap1;
        switch (v)
        {
        case 0x40:
            cap1 = 0;
            break;
        case 0x80:
            cap1 = 1;
            break;
        default:
            cap1 = 2;
            break;
        }
        settings.cap1 = cap1;
        v = (style->flags >> 2) & 0xc0;
        int cap2;
        switch (v)
        {
        case 0x40:
            cap2 = 0;
            break;
        case 0x80:
            cap2 = 1;
            break;
        default:
            cap2 = 2;
            break;
        }
        settings.cap2 = cap2;
        if ((style->flags & 0x30) == 0x20)
            settings.miter = style->miter;
        shape.FUN_009D5830();
        settings.FUN_009CDD70(path, (float *)&shape, true);
        if (shape.FUN_009D5DC0(x, y, true))
            return true;
    }
    return false;
}

#include <new>

struct Element
{
    int x, y, x2, y2;
    unsigned char flag;
    Element(int a, int b) : x(a), y(b), x2(a), y2(b), flag(1)
    {
    }
};
static struct
{
    int pad0[5];
    int unk14, unk18;
    struct
    {
        Element *data;
        unsigned size, capacity;
        void FUN_00947A50(unsigned);
        __forceinline void Append(const Element &e)
        {
            unsigned n = size + 1;
            FUN_00947A50(n);
            data[n - 1] = e;
        }
    } array;
    unsigned unk28, unk2c, unk30;
    unsigned char unk34;
    // Appends a coordinate pair and updates the bit width and totals.
    // From src/ThirdParty_Scaleform/0x0094BE20_FUN_0094BE20.cpp
    // FUNCTION: 0x0094BE20
    void FUN_0094BE20(int x, int y, unsigned bits)
    {
        Element e(x, y);
        if (unk28 < array.size)
        {
            Element *p = &array.data[unk28];
            *p = e;
        }
        else
        {
            array.Append(e);
        }
        unsigned char old = unk34;
        ++unk28;
        ++unk30;
        unsigned char result = (unsigned char)bits;
        if (bits > old)
            unk34 = result;
        else if (bits == 0)
        {
            unsigned a, b;
            if (x == 0)
                a = 0;
            else
                a = (x < 0 ? -x : x) * 2;
            if (y == 0)
                b = 0;
            else
                b = (y < 0 ? -y : y) * 2;
            unsigned v = a | b;
            if (v < 0x8000)
            {
                if (v < 0x80)
                {
                    if (v < 8)
                    {
                        if (v < 2)
                            bits = v < 1 ? 0 : 1;
                        else
                            bits = v < 4 ? 2 : 3;
                    }
                    else if (v < 0x20)
                        bits = v < 0x10 ? 4 : 5;
                    else
                        bits = v < 0x40 ? 6 : 7;
                }
                else if (v < 0x800)
                {
                    if (v < 0x200)
                        bits = v < 0x100 ? 8 : 9;
                    else
                        bits = v < 0x400 ? 10 : 11;
                }
                else if (v < 0x2000)
                    bits = v < 0x1000 ? 12 : 13;
                else
                    bits = v < 0x4000 ? 14 : 15;
            }
            else if (v < 0x800000)
            {
                if (v < 0x80000)
                {
                    if (v < 0x20000)
                        bits = v < 0x10000 ? 16 : 17;
                    else
                        bits = v < 0x40000 ? 18 : 19;
                }
                else if (v < 0x200000)
                    bits = v < 0x100000 ? 20 : 21;
                else
                    bits = v < 0x400000 ? 22 : 23;
            }
            else if (v < 0x8000000)
            {
                if (v < 0x2000000)
                    bits = v < 0x1000000 ? 24 : 25;
                else
                    bits = v < 0x4000000 ? 26 : 27;
            }
            else if (v < 0x20000000)
                bits = v < 0x10000000 ? 28 : 29;
            else if (v < 0x40000000)
                bits = 30;
            else
                bits = v < 0x80000000 ? 31 : 32;
            result = (unsigned char)bits;
            if (old >= result)
                result = old;
            unk34 = result;
        }
        unk14 += x;
        unk18 += y;
    }
} instance;
void Emit(int x, int y, unsigned b)
{
    instance.FUN_0094BE20(x, y, b);
}

#include <new>

struct LineStylePlacement
{
};
__forceinline void *operator new(size_t, void *p, LineStylePlacement) throw()
{
    return p;
}
#include "GFxLineStyle.h" // verified class header (tools/adopt.py)
class FUN_009CF450
{
  public:
    char data[40];
    FUN_009CF450 *Init(unsigned char *);
};

class GFxArrayData
{
  public:
    void *data;
    unsigned size, capacity;
    void FUN_009478A0(unsigned);
    void FUN_00947970(unsigned);
};
class GFxConstShapeWithStyles
{
  public:
    char pad[0x38];
    FUN_009CF450 *fills;
    GFxLineStyle *lines;
    unsigned fillCount, lineCount;
    void FUN_00949740(int, int, int, int, GFxArrayData *, GFxArrayData *, void *);
    void FUN_0094CC10(int, int, int, int);
};
// Copies fill and line styles from temporary arrays.
// From src/ThirdParty_Scaleform/0x0094CC10_FUN_0094CC10.cpp
// FUNCTION: 0x0094CC10
void GFxConstShapeWithStyles::FUN_0094CC10(int a, int b, int c, int d)
{
    GFxArrayData fillsTmp = {0, 0, 0};
    GFxArrayData linesTmp = {0, 0, 0};
    FUN_00949740(a, b, c, d, &fillsTmp, &linesTmp, 0);
    unsigned i = 0;
    if (fillsTmp.size)
    {
        fillCount = fillsTmp.size;
        fills = (FUN_009CF450 *)GMemory::Alloc(fillCount * 40);
        if (i < fillCount)
        {
            FUN_009CF450 *p = fills;
            int delta = (int)fillsTmp.data - (int)fills;
            do
            {
                if (p)
                    p->Init((unsigned char *)((int)p + delta));
                ++i;
                ++p;
            } while (i < fillCount);
        }
    }
    i = 0;
    if (linesTmp.size)
    {
        lineCount = linesTmp.size;
        lines = (GFxLineStyle *)GMemory::Alloc(lineCount * 24);
        if (i < lineCount)
        {
            GFxLineStyle *p = lines;
            int delta = (int)linesTmp.data - (int)lines;
            do
            {
                if (p)
                    new (p, LineStylePlacement()) GFxLineStyle(*(GFxLineStyle *)((int)p + delta));
                ++i;
                ++p;
            } while (i < lineCount);
        }
    }
    linesTmp.FUN_00947970(0);
    if (linesTmp.data)
        GMemory::Free(linesTmp.data);
    fillsTmp.FUN_009478A0(0);
    if (fillsTmp.data)
        GMemory::Free(fillsTmp.data);
}
