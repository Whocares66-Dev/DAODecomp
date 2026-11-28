struct Rect
{
    float x1, y1, x2, y2;
};
struct Record
{
    char pad[0x44];
    unsigned char flags;
    char pad2[3];
};
struct Data
{
    char pad[0x14];
    Record *records;
    unsigned count;
};
class GFxButtonCharacter
{
  public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual Rect *v73(Rect *, void *, unsigned);
    char pad[0x94];
    Data *data;
    char pad2[0x18];
    int state;
    Rect *FUN_00971580(Rect *, void *);
};
// Computes the union of bounds for the active button records.
// FUNCTION: 0x00971580
Rect *GFxButtonCharacter::FUN_00971580(Rect *__restrict out, void *matrix)
{
    out->x1 = 0.0f;
    out->y1 = 0.0f;
    Data *d = data;
    out->x2 = 0.0f;
    out->y2 = 0.0f;
    bool found = false;
    for (unsigned i = 0; i < d->count; ++i)
    {
        Record *r = &d->records[i];
        if (state == 0)
        {
            if (r->flags & 8)
                goto active;
            goto next;
        }
        else if (state == 1)
        {
            if (r->flags & 2)
                goto active;
            goto next;
        }
        else if (state == 2)
        {
            if (!(r->flags & 4))
                goto next;
        }
        else
            goto next;
    active: {
        Rect temp;
        Rect *p = v73(&temp, matrix, i);
        Rect a;
        a.x1 = p->x1;
        a.y1 = p->y1;
        a.x2 = p->x2;
        a.y2 = p->y2;
        if (a.x2 != a.x1 || a.y2 != a.y1)
        {
            if (!found)
            {
                found = true;
                out->x1 = a.x1;
                out->y1 = a.y1;
                out->x2 = a.x2;
                out->y2 = a.y2;
            }
            else
            {
                Rect b;
                b.x1 = out->x1 > a.x1 ? a.x1 : out->x1;
                b.x2 = a.x2 < out->x2 ? out->x2 : a.x2;
                b.y1 = out->y1 > a.y1 ? a.y1 : out->y1;
                b.y2 = a.y2 < out->y2 ? out->y2 : a.y2;
                out->x1 = b.x1;
                out->y1 = b.y1;
                out->x2 = b.x2;
                out->y2 = b.y2;
            }
        }
    }
    next:
        d = data;
    }
    return out;
}
