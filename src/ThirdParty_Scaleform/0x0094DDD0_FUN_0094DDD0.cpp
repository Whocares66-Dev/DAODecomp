struct GMatrix2D {
 void SetIdentity();
 void FUN_0097B090(GMatrix2D*);
 GMatrix2D* FUN_0094DDD0(GMatrix2D*);
};
// Sets the supplied matrix to identity, then applies it to this matrix.
// FUNCTION: 0x0094DDD0
GMatrix2D* GMatrix2D::FUN_0094DDD0(GMatrix2D* m) { m->SetIdentity(); FUN_0097B090(m); return m; }
