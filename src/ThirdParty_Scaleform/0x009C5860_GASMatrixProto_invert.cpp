class GMatrix2D { public: float M[2][3]; void SetInverse(const GMatrix2D&); };
struct FUN_00982E40 { void Run(int, int, int); };
struct FUN_00982E20 { bool Test(int); };
struct FUN_009C4CB0 { GMatrix2D* Run(GMatrix2D*, int); };
struct FUN_009C4DF0 { void Run(int, GMatrix2D*); };
class GASMatrixProto { public: static void invert(void*); };
// FUNCTION: 0x009C5860
void GASMatrixProto::invert(void* param_1) {
    if (!((FUN_00982E20*)param_1)->Test(15)) {
        ((FUN_00982E40*)param_1)->Run((int)"Matrix", 0, 0);
        return;
    }
    int next = ((int*)param_1)[2];
    if (next != 0) {
        FUN_009C4CB0* self = (FUN_009C4CB0*)(next - 0x10);
        if (self != 0) {
            GMatrix2D local;
            GMatrix2D* m = self->Run(&local, ((int*)param_1)[6]);
            GMatrix2D copy;
            copy.M[0][0] = m->M[0][0];
            copy.M[0][1] = m->M[0][1];
            copy.M[0][2] = m->M[0][2];
            copy.M[1][0] = m->M[1][0];
            copy.M[1][1] = m->M[1][1];
            copy.M[1][2] = m->M[1][2];
            m->SetInverse(copy);
            ((FUN_009C4DF0*)self)->Run(((int*)param_1)[6], m);
        }
    }
}

