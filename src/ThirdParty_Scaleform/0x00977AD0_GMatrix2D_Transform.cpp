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
    void Transform(GPoint<float>* out, const GPoint<float>& v) const;
};

// FUNCTION: 0x00977AD0
void GMatrix2D::Transform(GPoint<float>* out, const GPoint<float>& v) const
{
    out->x = v.x * M00 + unk4 * v.y + unk8;
    out->y = M10 * v.x + unk10 * v.y + unk14;
}
