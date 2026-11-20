struct GRefCountBaseImpl {
    int refs;
    char pad[8];
    GRefCountBaseImpl();
    virtual void vf0();
};

struct GFxShapeNoStyles;
struct GFxPathData;

struct PathSource;

struct PathData {
    char pad0[0x18];
    unsigned pos;
    unsigned end;
    char pad20[4];
    PathData(PathSource* s);
    void FUN_00946C10(unsigned* a, unsigned* b, unsigned* c);
};

struct PathCursor {
    int unk0;
    int unk4;
    int unk8;
    int count;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    float scale;
    PathCursor() {}
    PathCursor(PathData* d);
};

template <class S, class P>
struct GFxVirtualPathIterator : public GRefCountBaseImpl {
    PathData data;
    PathCursor cur;
    int state;
    float fx;
    float fy;
    unsigned a;
    unsigned b;
    unsigned c;
    GFxVirtualPathIterator(PathSource* s);
};

// FUNCTION: 0x009476B0
template <class S, class P>
GFxVirtualPathIterator<S, P>::GFxVirtualPathIterator(PathSource* s) : data(s)
{
    PathCursor* p = &cur;
    p->unk0 = 0;
    p->unk8 = 0;
    PathData* d = &data;
    if (d->pos >= d->end) {
        state = 4;
        return;
    }
    state = 0;
    data.FUN_00946C10(&a, &b, &c);
    PathCursor t(&data);
    *p = t;
    fx = (float)p->count * p->scale;
    fy = (float)p->unk10 * p->scale;
}

template struct GFxVirtualPathIterator<GFxShapeNoStyles, GFxPathData>;
