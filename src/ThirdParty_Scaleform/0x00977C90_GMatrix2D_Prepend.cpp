class GMatrix2D {
public:
 float M00, unk4, unk8, M10, unk10, unk14;
 GMatrix2D(const GMatrix2D& x) : M00(x.M00), unk4(x.unk4), unk8(x.unk8), M10(x.M10), unk10(x.unk10), unk14(x.unk14) {}
 GMatrix2D& Prepend(const GMatrix2D& m);
};
// FUNCTION: 0x00977C90
GMatrix2D& GMatrix2D::Prepend(const GMatrix2D& m)
{
 GMatrix2D t(*this);
 M00 = t.M00 * m.M00 + t.unk4 * m.M10;
 M10 = t.M10 * m.M00 + t.unk10 * m.M10;
 unk4 = t.unk4 * m.unk10 + t.M00 * m.unk4;
 unk10 = t.unk10 * m.unk10 + t.M10 * m.unk4;
 unk8 = t.unk4 * m.unk14 + t.M00 * m.unk8 + t.unk8;
 unk14 = t.unk10 * m.unk14 + t.M10 * m.unk8 + t.unk14;
 return *this;
}


