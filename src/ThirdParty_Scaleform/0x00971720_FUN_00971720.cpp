struct Rect
{
    float x1, y1, x2, y2;
    Rect()
    {
    }
    Rect(const Rect &r) : x1(r.x1), y1(r.y1), x2(r.x2), y2(r.y2)
    {
    }
};
struct GMatrix2D;
struct Context
{
    char pad[0x18];
    unsigned count;
};

class GFxButtonCharacter
{
  public:
    char pad[0x98];
    Context *data;
    Rect *FUN_00970E90(Rect *, const GMatrix2D *, int);
    Rect *FUN_00971720(Rect *, const GMatrix2D *);
};
// Combines the nonempty bounds of the button's records.
// FUNCTION: 0x00971720
Rect *GFxButtonCharacter::FUN_00971720(Rect *__restrict out, const GMatrix2D *matrix)
{
    out->x1 = 0.0f;
    out->y1 = 0.0f;
    out->x2 = 0.0f;
    out->y2 = 0.0f;
    unsigned i = 0;
    bool found = false;
    while (i < data->count)
    {
        Rect temp;
        Rect r(*FUN_00970E90(&temp, matrix, i));
        Rect *p = &r;
        float x1 = p->x1, y1 = p->y1, x2 = p->x2, y2 = p->y2;
        if (x2 != x1 || y2 != y1)
        {
            if (!found)
            {
                found = true;
                out->x1 = x1;
                out->y1 = y1;
                out->x2 = x2;
                out->y2 = y2;
            }
            else
            {
                Rect result;
                result.x1 = out->x1 > x1 ? x1 : out->x1;
                result.x2 = out->x2 > x2 ? out->x2 : x2;
                result.y1 = out->y1 > y1 ? y1 : out->y1;
                result.y2 = out->y2 > y2 ? out->y2 : y2;
                out->x1 = result.x1;
                out->y1 = result.y1;
                out->x2 = result.x2;
                out->y2 = result.y2;
            }
        }
        ++i;
    }
    return out;
}
