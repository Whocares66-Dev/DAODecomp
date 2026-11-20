struct GMatrix2D { void Prepend(const GMatrix2D&); };
typedef struct { int pad[9]; void* parent; int pad2[8]; float matrix[6]; void FUN_0097B040(GMatrix2D*); } AnonymousThis;
// FUNCTION: 0x0097B040
void AnonymousThis::FUN_0097B040(GMatrix2D* out) {
    if (parent) {
        ((AnonymousThis*)parent)->FUN_0097B040(out);
        out->Prepend(*reinterpret_cast<GMatrix2D*>(matrix));
        return;
    }
    float* dst = reinterpret_cast<float*>(out);
    dst[0] = matrix[0]; dst[1] = matrix[1]; dst[2] = matrix[2];
    dst[3] = matrix[3]; dst[4] = matrix[4]; dst[5] = matrix[5];
}
