namespace Gff4 {

struct FlatFile {
    char pad0[0x2c];
    unsigned int unk2c;
    unsigned int unk30;
    unsigned int unk34;
    int AddString(void* name);
};

struct FlatRef {
    FlatFile* file;
    unsigned int offset;
    void SetStringElement(unsigned int index, void* text);
};

}

void __cdecl _invalid_parameter_noinfo();

// FUNCTION: 0x0056C5F0
void Gff4::FlatRef::SetStringElement(unsigned int index, void* text) {
    int s = file->AddString(&text);
    unsigned int* p = &file->unk2c;
    unsigned int n = p[1];
    unsigned int off;
    unsigned int cap;
    if (n == 0 || (cap = p[2]) - n == 0) {
        off = 0;
    } else {
        if (n > cap) {
            _invalid_parameter_noinfo();
        }
        if (n < p[2]) {
            off = n;
        } else {
            _invalid_parameter_noinfo();
            off = n;
        }
    }
    *(int*)(offset + index * 4 + 4 + off) = s;
}
