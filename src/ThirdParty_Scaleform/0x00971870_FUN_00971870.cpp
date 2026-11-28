struct Rect
{
    float x1, y1, x2, y2;
};
struct Record
{
    char pad[0x44];
    unsigned char flags;
    char tail[3];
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
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual Rect *vfunction74(Rect *, void *, unsigned);
    char pad[0x94];
    Data *data;
    Rect FUN_00971870(void *, int);
};
// Combines bounds of button records matching the requested state.
// FUNCTION: 0x00971870
Rect GFxButtonCharacter::FUN_00971870(void *arg, int state)
{
    Rect result = {0.0f, 0.0f, 0.0f, 0.0f};
    for (unsigned i = 0; i < data->count; ++i)
    {
        Record *rec = &data->records[i];
        if ((state == 3 && (rec->flags & 1)) || (state == 2 && (rec->flags & 2)) || (state == 1 && (rec->flags & 4)) ||
            (state == 0 && (rec->flags & 8)))
        {
            Rect tmp;
            Rect *ptr = vfunction74(&tmp, arg, i);
            Rect r;
            r.x1 = ptr->x1;
            r.y1 = ptr->y1;
            r.x2 = ptr->x2;
            r.y2 = ptr->y2;
            if (r.x2 != r.x1 || r.y2 != r.y1)
            {
                if (result.x2 == result.x1 && result.y2 == result.y1)
                {
                    result.x1 = r.x1;
                    result.y1 = r.y1;
                    result.x2 = r.x2;
                    result.y2 = r.y2;
                }
                else
                {
                    Rect merged;
                    merged.x1 = result.x1 > r.x1 ? r.x1 : result.x1;
                    merged.x2 = r.x2 < result.x2 ? result.x2 : r.x2;
                    merged.y1 = result.y1 > r.y1 ? r.y1 : result.y1;
                    merged.y2 = r.y2 < result.y2 ? result.y2 : r.y2;
                    result.x1 = merged.x1;
                    result.y1 = merged.y1;
                    result.x2 = merged.x2;
                    result.y2 = merged.y2;
                }
            }
        }
    }
    return result;
}
