class GMatrix2D {
public:
    void SetIdentity();
};

struct InitData {
    int unk00;
    int unk04;
    double unk08;
    double unk10;
    double unk18;
    GMatrix2D matrix;
};

// FUNCTION: 0x0092A650
InitData* __fastcall FUN_0092A650(InitData* self) {
    self->matrix.SetIdentity();
    self->unk18 = 0.0;
    self->unk04 = 0;
    self->unk10 = 100.0;
    self->unk00 = 0;
    self->unk08 = 100.0;
    return self;
}
