struct GMatrix2D { float m[6]; void SetIdentity(); void Prepend(const GMatrix2D&); };
struct TransformNode { int pad0[9]; TransformNode* child; int pad28[8]; GMatrix2D matrix; void FUN_0097B090(GMatrix2D*); };
// FUNCTION: 0x0097B090
void TransformNode::FUN_0097B090(GMatrix2D* out) {
    if (child) {
        child->FUN_0097B090(out);
        out->Prepend(matrix);
        return;
    }
    GMatrix2D identity;
    identity.SetIdentity();
    out->m[0] = identity.m[0];
    out->m[1] = identity.m[1];
    out->m[2] = identity.m[2];
    out->m[3] = identity.m[3];
    out->m[4] = identity.m[4];
    out->m[5] = identity.m[5];
}

