struct GFxConstShapeNoStyles
{
    void FUN_00948F80(float *bounds);
};

struct ScaleformObject
{
    int pad0[8];
    unsigned char state;
    int pad24[2];
    int x, y;
    int pad34[14];
    float scale;
    unsigned char flags;
    int unk74;

    ScaleformObject(GFxConstShapeNoStyles *);
    void FUN_00946A30();
};

struct Result
{
    float controlX, controlY;
    float endX, endY;
    bool isCurve;
};

struct Reader
{
    ScaleformObject *data;
    int count;

    Reader *FUN_00946A50(ScaleformObject *);
    void FUN_00945810(float *x, float *y);
    void FUN_00945840(Result *, bool);

    __forceinline bool HasEdge() const
    {
        if (data->state != 1)
        {
            if (data->state & 0x80)
                return true;
        }
        return false;
    }
};

void Reader::FUN_00945810(float *x, float *y)
{
    *x = (float)data->x;
    *y = (float)data->y;
    if (data->flags & 0x80)
    {
        *x = *x * data->scale;
        *y = data->scale * *y;
    }
}

__forceinline float Min(float a, float b)
{
    return a < b ? a : b;
}
__forceinline float Max(float a, float b)
{
    return a > b ? a : b;
}

__forceinline void IncludePoint(float *bounds, float x, float y)
{
    bounds[0] = Min(bounds[0], x);
    bounds[1] = Min(bounds[1], y);
    bounds[2] = Max(bounds[2], x);
    bounds[3] = Max(bounds[3], y);
}

__forceinline float Extremum(float start, float control, float end)
{
    float denominator = 2.0 * control - start - end;
    return denominator == 0.0f ? -1.0f : (control - start) / denominator;
}

__forceinline float Lerp(float start, float end, float t)
{
    return start + (end - start) * t;
}

__forceinline void BoundPath(float *bounds, ScaleformObject &path)
{
    struct
    {
        Result edge;
        Reader reader;
    } segment;
    Reader &reader = segment.reader;
    Result &edge = segment.edge;
    reader.FUN_00946A50(&path);

    float x, y;
    reader.FUN_00945810(&x, &y);
    IncludePoint(bounds, x, y);
    while (reader.HasEdge())
    {
        reader.FUN_00945840(&edge, false);
        if (edge.isCurve)
        {
            float t = Extremum(x, edge.controlX, edge.endX);
            if (t > 0.0f && t < 1.0f)
            {
                float curveX = Lerp(x, edge.controlX, t);
                float curveY = Lerp(y, edge.controlY, t);
                curveX = Lerp(curveX, Lerp(edge.controlX, edge.endX, t), t);
                curveY = Lerp(curveY, Lerp(edge.controlY, edge.endY, t), t);
                IncludePoint(bounds, curveX, curveY);
            }
            t = Extremum(y, edge.controlY, edge.endY);
            if (t > 0.0f && t < 1.0f)
            {
                float curveX = Lerp(x, edge.controlX, t);
                float curveY = Lerp(y, edge.controlY, t);
                curveX = Lerp(curveX, Lerp(edge.controlX, edge.endX, t), t);
                curveY = Lerp(curveY, Lerp(edge.controlY, edge.endY, t), t);
                IncludePoint(bounds, curveX, curveY);
            }
        }
        IncludePoint(bounds, edge.endX, edge.endY);
        x = edge.endX;
        y = edge.endY;
    }
}

// Computes the shape's bounds from path endpoints and interior quadratic
// extrema.
// FUNCTION: 0x00948F80
void GFxConstShapeNoStyles::FUN_00948F80(float *bounds)
{
    bounds[0] = 10000000000.0f;
    bounds[1] = 10000000000.0f;
    bounds[2] = -10000000000.0f;
    bounds[3] = -10000000000.0f;
    __declspec(align(8)) ScaleformObject path(this);
    while (path.state != 1)
    {
        if (path.state == 2)
            path.FUN_00946A30();
        else
            BoundPath(bounds, path);
    }
}
