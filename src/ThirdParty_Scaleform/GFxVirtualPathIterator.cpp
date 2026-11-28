#include "GFxVirtualPathIterator.h"

__forceinline void GFxVirtualPathIterator<GFxConstShapeNoStyles, GFxSwfPathData>::Advance()
{
    switch (((Record *)&unk8C)->type)
    {
    case 0:
    case 3:
        if (((Reader *)&bounds)->End())
        {
            ((Record *)&unk8C)->type = 2;
            return;
        }
        goto readSegment;
    readSegment: {
        Result r;
        ((Reader *)&bounds)->FUN_00945840(&r, false);
        ((Record *)&unk8C)->x1 = r.x1;
        ((Record *)&unk8C)->type = 3;
        ((Record *)&unk8C)->y1 = r.y1;
        *(bool *)&((Record *)&unk8C)->flag = r.flag;
        ((Record *)&unk8C)->x2 = r.x2;
        ((Record *)&unk8C)->y2 = r.y2;
    }
    break;
    case 2:
        if (((ScaleformObject *)&data)->state == 1)
        {
            ((Record *)&unk8C)->type = 4;
            return;
        }
        if (((ScaleformObject *)&data)->state == 2)
            ((ScaleformObject *)&data)->Next();
        ScaleformObject *obj = (ScaleformObject *)&data;
        _ReadWriteBarrier();
        *(volatile int *)&((Record *)&unk8C)->type = 0;
        *(volatile int *)&((Record *)&unk8C)->x2 = ((volatile ScaleformObject *)obj)->styles.a;
        *(volatile int *)&((Record *)&unk8C)->y2 = ((volatile ScaleformObject *)obj)->styles.b;
        *(volatile int *)&((Record *)&unk8C)->flag = ((volatile ScaleformObject *)obj)->styles.c;
        {
            Reader tmp;
            ScaleformObject *p = ((ScaleformObject *)&tmp)->FUN_00946A50(obj);
            *(Reader *)&bounds = *(Reader *)p;
        }
        ((FUN_00945810_Object *)&bounds)->GetSize(&((Record *)&unk8C)->x1, &((Record *)&unk8C)->y1);
        break;
    }
}

// From src/ThirdParty_Scaleform/0x009476B0_FUN_009476B0.cpp
// FUNCTION: 0x009476B0
GFxVirtualPathIterator<GFxShapeNoStyles, GFxPathData>::GFxVirtualPathIterator(PathSource *s) throw() : data(s)
{
    PathCursor *p = &cur;
    p->unk0 = 0;
    p->unk8 = 0;
    PathData *d = &data;
    if (d->pos >= d->end)
    {
        state = 4;
        return;
    }
    state = 0;
    data.FUN_00946C10((unsigned *)&a, (unsigned *)&b, &c);
    PathCursor t(&data);
    *p = t;
    fx = (float)p->count * p->scale;
    fy = (float)p->unk10 * p->scale;
}

// From src/ThirdParty_Scaleform/0x00947750_FUN_00947750.cpp
// FUNCTION: 0x00947750
bool GFxVirtualPathIterator<GFxShapeNoStyles, GFxPathData>::GetNext(StateInfo *outInfo)
{
    unsigned *out = (unsigned *)outInfo;
    struct Output
    {
        unsigned state;
        float x, y, a, b;
        unsigned c;
    };
    *(Output *)out = *(Output *)&state;
    struct Locals
    {
        Result r;
        State s;
    } local;

    switch (state)
    {
    case 0:
    case 3: {
        Stream *path = &cur;
        if (path->pos >= path->end)
        {
            state = 2;
            data.FUN_00946CB0((InputRecord *)path);
        }
        else
        {
            path->FUN_00945AF0(&local.r, false);
            fx = local.r.x;
            state = 3;
            fy = local.r.y;
            *(unsigned char *)&c = local.r.c;
            a = local.r.a;
            b = local.r.b;
        }
        break;
    }
    case 2: {
        PathData *reader = &data;
        if (reader->pos >= reader->end)
        {
            state = 4;
            break;
        }
        if (!(*data.ptr & 7))
            FUN_00947120((unsigned *)reader);
        state = 0;
        reader->FUN_00946C10(&a, &b, &c);
        State *src = local.s.FUN_00946AB0((Input *)reader);
        Stream *path = &cur;
        *path = *(Stream *)src;
        fx = (float)path->x * path->scale;
        fy = (float)path->y * path->scale;
        break;
    }
    }
    return out[0] != 4;
}

// From src/ThirdParty_Scaleform/0x00948D40_FUN_00948D40.cpp
// FUNCTION: 0x00948D40
GFxVirtualPathIterator<GFxConstShapeNoStyles, GFxSwfPathData>::GFxVirtualPathIterator(int arg) throw() : data(arg)
{

    if (data.unk20 == 1)
    {
        unk8C = 4;
        return;
    }
    unk8C = 0;
    SwfIteratorData *p = &data;
    unk98 = p->unk14;
    unk9C = p->unk18;
    unkA0 = p->unk1C;
    struct Pair
    {
        int unk0, unk4;
    } temp;
    ((ScaleformObject *)&temp)->FUN_00946A50((ScaleformObject *)p);
    FUN_00945810_Object *b = &bounds;
    b->unk0 = temp.unk0;
    b->unk4 = temp.unk4;
    b->GetSize(&unk90, &unk94);
}

// From src/ThirdParty_Scaleform/0x00948DF0_FUN_00948DF0.cpp
// FUNCTION: 0x00948DF0
bool GFxVirtualPathIterator<GFxConstShapeNoStyles, GFxSwfPathData>::GetNext(StateInfo *outInfo)
{
    Record *out = (Record *)outInfo;
    *out = *(Record *)&unk8C;
    Advance();
    return out->type != 4;
}
