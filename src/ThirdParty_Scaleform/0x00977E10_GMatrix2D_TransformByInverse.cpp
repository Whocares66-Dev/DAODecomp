template<class T> class GPoint { public: T x, y; };
class GMatrix2D {
public:
 float M00, unk4, unk8, M10, unk10, unk14;
 GMatrix2D(const GMatrix2D& m) : M00(m.M00), unk4(m.unk4), unk8(m.unk8), M10(m.M10), unk10(m.unk10), unk14(m.unk14) {}
 void SetInverse(const GMatrix2D& m);
 void Transform(GPoint<float>* out, const GPoint<float>& v) const;
 void TransformByInverse(GPoint<float>* out, const GPoint<float>& v) const;
};
// FUNCTION: 0x00977E10
void GMatrix2D::TransformByInverse(GPoint<float>* out, const GPoint<float>& v) const {
 GMatrix2D inverse(*this);
 inverse.SetInverse(GMatrix2D(inverse));
 inverse.Transform(out, v);
}
