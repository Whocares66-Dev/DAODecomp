class GMatrix2D {
public:
 float M[2][3];
 void SetLerp(const GMatrix2D&, const GMatrix2D&, float);
};
__forceinline float Lerp(float a, float b, float t) { return a + (b - a) * t; }
// FUNCTION: 0x009779D0
void GMatrix2D::SetLerp(const GMatrix2D& a, const GMatrix2D& b, float t) {
 M[0][0] = Lerp(a.M[0][0], b.M[0][0], t);
 M[1][0] = Lerp(a.M[1][0], b.M[1][0], t);
 M[0][1] = Lerp(a.M[0][1], b.M[0][1], t);
 M[1][1] = Lerp(a.M[1][1], b.M[1][1], t);
 M[0][2] = Lerp(a.M[0][2], b.M[0][2], t);
 M[1][2] = Lerp(a.M[1][2], b.M[1][2], t);
}
