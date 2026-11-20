struct GMatrix2D {
    float a,b,c,d,e,f;
    void SetIdentity();
    GMatrix2D& Prepend(const GMatrix2D&);
};
struct Rect { float a,b,c,d; };
struct Node {
    virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3();
    virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7();
    virtual void f8(); virtual void f9(); virtual void f10();
    virtual Rect* GetBounds(Rect*, const GMatrix2D&);
    char pad[0x44]; GMatrix2D matrix;
};
struct Context { char pad[0xa0]; Node** nodes; };
// Initializes the output bounds and computes transformed bounds for the selected entry.
// FUNCTION: 0x00970E90
Rect* __fastcall FUN_00970E90(Context* self, void*, Rect* out, const GMatrix2D* input, int index) {
    out->a = 0.0f; out->b = 0.0f; out->c = 0.0f; out->d = 0.0f;
    GMatrix2D matrix;
    matrix.SetIdentity();
    if (self->nodes[index]) {
        matrix.a = input->a; matrix.b = input->b; matrix.c = input->c; matrix.d = input->d; matrix.e = input->e; matrix.f = input->f;
        matrix.Prepend(self->nodes[index]->matrix);
        Rect result; Rect* bounds = self->nodes[index]->GetBounds(&result, matrix);
        out->a = bounds->a; out->b = bounds->b; out->c = bounds->c; out->d = bounds->d;
    }
    return out;
}


