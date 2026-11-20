class GMatrix2D { public: void SetIdentity(); void FUN_0097B040(GMatrix2D*); GMatrix2D* FUN_0092AB10(GMatrix2D*); };
// Forwards matrix setup to GMatrix2D and a helper.
// FUNCTION: 0x0092AB10
GMatrix2D* GMatrix2D::FUN_0092AB10(GMatrix2D* matrix) {
    matrix->SetIdentity();
    FUN_0097B040(matrix);
    return matrix;
}
