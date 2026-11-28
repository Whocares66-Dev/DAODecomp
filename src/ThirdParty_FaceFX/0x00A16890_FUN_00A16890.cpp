struct FaceFxCopy20
{
    float time, value, inSlope, outSlope, unk10;
    __forceinline float GetTime() const
    {
        return time;
    }
    FaceFxCopy20();
    ~FaceFxCopy20();
    FaceFxCopy20 &operator=(const FaceFxCopy20 &);
};
namespace OC3Ent
{
namespace Face
{
template <class T> struct FxArray
{
    T *data;
    unsigned capacity, size;
    __forceinline unsigned Length() const
    {
        return size;
    }
    __forceinline const T &Back() const
    {
        return data[size - 1];
    }
    __forceinline T &operator[](unsigned index)
    {
        return data[index];
    }
};
struct FxAnimCurve
{
    int pad0[3];
    FxArray<FaceFxCopy20> keys;
    unsigned last;
    int mode;
    float FUN_00A16890(float time);
};
} // namespace Face
} // namespace OC3Ent
// Evaluates a keyed curve at a given time.
// FUNCTION: 0x00A16890
float OC3Ent::Face::FxAnimCurve::FUN_00A16890(float time)
{
    float result = 0.0f;
    unsigned num = keys.Length();
    if (num > 0)
    {
        FaceFxCopy20 *k = keys.data;
        if (time <= k[0].GetTime())
            result = k[0].value;
        else if (time >= keys.Back().GetTime())
            result = keys.Back().value;
        else if (num == 1)
            result = k[0].value;
        else
        {
            FaceFxCopy20 a, b;
            unsigned cached = last;
            unsigned numKeys = keys.Length();
            unsigned i = 0;
            unsigned end = numKeys - 1;
            if (cached != -1 && keys[cached].GetTime() <= time)
                i = cached;
            for (; i < end; ++i)
            {
                if (keys[i].GetTime() <= time && time < keys[i + 1].GetTime())
                    break;
            }
            if (i != end)
            {
                a = keys[i];
                b = keys[i + 1];
            }
            else
            {
                a = keys[i - 1];
                b = keys[i];
            }
            last = i;
            if (mode == 0)
            {
                float dt = b.time - a.time;
                float t = (time - a.time) / dt;
                float m0 = a.outSlope * dt, m1 = b.inSlope * dt;
                result = t * (t * (t * ((a.value * 2.0 - b.value * 2.0) + m0 + m1) +
                                   ((b.value * 3.0 - a.value * 3.0) - m0 * 2.0 - m1)) +
                              m0) +
                         a.value;
            }
            else if (mode == 1)
            {
                float dt = b.time - a.time;
                float t = (time - a.time) / dt;
                result = t * (b.value - a.value) + a.value;
            }
        }
    }
    return result;
}
