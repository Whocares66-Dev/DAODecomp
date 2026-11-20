namespace Gff4 {

struct TypeWord {
    unsigned int v;
    TypeWord(unsigned int x) { v = x; }
    TypeWord(const TypeWord& o) { v = o.v; }
};

struct FieldRef {
    unsigned int unk0;
    unsigned int flags;   // +4
    bool IsStructRef() const { return ((flags >> 29) & 1) != 0; }
    static unsigned int Lo(unsigned int w) { return (unsigned short)w; }
    static bool Bit30(unsigned int w) { return ((w >> 30) & 1) != 0; }
    bool IsOffset() const { return ((flags >> 30) & 1) != 0; }
    unsigned int Code() const { return flags & 0xffff; }
};

struct FlatFile {
    int pad0[12];
    unsigned int unk30;
    unsigned int unk34;
};

struct FlatRef {
    FlatFile* file;
    unsigned int offset;
    unsigned int field8;
    void* GetDataPtr();
    void SetOffsetField(void* field, unsigned int value);
    void SetGenericRef(void* field, TypeWord a, unsigned int b);
    void SetStructRefField(FieldRef* field, FlatRef* target);
};

}

void _invalid_parameter_noinfo();

// FUNCTION: 0x00A2AAC0
void Gff4::FlatRef::SetStructRefField(Gff4::FieldRef* field, Gff4::FlatRef* target) {
    if (field != 0 && field->IsStructRef()) {
        FlatFile* f = this->file;
        unsigned int base = f->unk30;
        if (base == 0 || f->unk34 - base == 0) {
            base = 0;
        } else {
            if (base > f->unk34) {
                _invalid_parameter_noinfo();
            }
            if (!(base < f->unk34)) {
                _invalid_parameter_noinfo();
            }
        }
        unsigned int off = (unsigned int)target->GetDataPtr() - base;
        unsigned int w = field->flags;
        if (((w << 16) >> 16) == 0xffff) {
            TypeWord t(target->offset | 0x40000000);
            this->SetGenericRef(field, t, off);
            return;
        }
        if (FieldRef::Bit30(w) && (unsigned int)(unsigned short)w == target->offset) {
            this->SetOffsetField(field, off);
        }
    }
}
