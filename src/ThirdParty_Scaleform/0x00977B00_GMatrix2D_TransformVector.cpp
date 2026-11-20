template<class T>
class GPoint {
public:
    T x;
    T y;
};

class GMatrix2D {
public:
    float M00;
    float unk4;
    float unk8;
    float M10;
    float unk10;
    float unk14;
    void TransformVector(GPoint<float>* out, const GPoint<float>& v) const;
};

// FUNCTION: 0x00977B00
void GMatrix2D::TransformVector(GPoint<float>* out, const GPoint<float>& v) const
{
    out->x = v.x * M00 + unk4 * v.y;
    out->y = unk10 * v.y + M10 * v.x;
}
