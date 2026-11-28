struct Point
{
    float x, y;
};
struct ArrayData
{
    unsigned size, capacity, unk8;
    Point **pages;
};
struct Count
{
    int unk0, count;
};
struct Object
{
    int pad0[2];
    ArrayData array;
    int pad18[6];
    Count *count;
};
struct Result
{
    float x1, y1, x2, y2;
    bool flag;
};
struct ScaleformObject
{
    int pad0[5];
    int unk14, unk18, unk1C;
    unsigned char state;
    void FUN_0094A210(Object *);
};
struct Reader
{
    ScaleformObject *data;
    int count;
    Reader *FUN_00946A50(ScaleformObject *);
    void GetSize(float *, float *);
    void FUN_00945840(Result *, bool);
    __forceinline bool Done()
    {
        return data->state == 1 || !(data->state & 0x80);
    }
};
void __fastcall FUN_00947070(ArrayData *, void *, unsigned);
void __fastcall FUN_009D6050(Object *, void *, int, int, int, float, float);
void __fastcall FUN_009D63C0(Object *, void *, float, float, float, float);
// Reads segments and appends their coordinates to the output.
// FUNCTION: 0x0094A210
void ScaleformObject::FUN_0094A210(Object *out)
{
    Reader reader;
    Point p;
    float y;
    Result result;
    reader.FUN_00946A50(this);
    reader.GetSize(&p.x, &y);
    ((void(__thiscall *)(Object *, int, int, int, float, float))FUN_009D6050)(out, unk14 - 1, unk18 - 1, unk1C - 1, p.x,
                                                                              y);
    while (!reader.Done())
    {
        reader.FUN_00945840(&result, false);
        if (result.flag)
            ((void(__thiscall *)(Object *, float, float, float, float))FUN_009D63C0)(out, result.x1, result.y1,
                                                                                     result.x2, result.y2);
        else
        {
            p.x = result.x2;
            p.y = result.y2;
            ArrayData *arr = &out->array;
            unsigned page = arr->size >> 8;
            if (page >= arr->capacity)
                ((void(__thiscall *)(ArrayData *, unsigned))FUN_00947070)(arr, page);
            arr->pages[page][arr->size & 255] = p;
            ++arr->size;
            ++out->count->count;
        }
    }
}
