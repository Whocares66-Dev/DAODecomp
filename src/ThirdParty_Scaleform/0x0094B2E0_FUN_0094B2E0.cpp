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
