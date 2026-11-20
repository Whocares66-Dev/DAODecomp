class GMatrix2D { public: float M[2][3]; void Swap(GMatrix2D* other); };
// FUNCTION: 0x00402AB0
void GMatrix2D::Swap(GMatrix2D* other)
{
    float first = M[0][0]; M[0][0] = other->M[0][0]; other->M[0][0] = first;
    { float t = M[0][1]; M[0][1] = other->M[0][1]; other->M[0][1] = t; }
    { float t = M[0][2]; M[0][2] = other->M[0][2]; other->M[0][2] = t; }
    { float t = M[1][0]; M[1][0] = other->M[1][0]; other->M[1][0] = t; }
    { float t = M[1][1]; M[1][1] = other->M[1][1]; other->M[1][1] = t; }
    { float t = M[1][2]; M[1][2] = other->M[1][2]; other->M[1][2] = t; }
}
