namespace Gff4 {
    struct FieldType {
        unsigned int raw;
        FieldType(unsigned int r) : raw(r) {}
        FieldType(const FieldType& o) : raw(o.raw) {}
    };
    struct File {
        unsigned int GetTypeSize(FieldType type);
        unsigned int GetTypeAlignment(FieldType type);
    };
    bool __stdcall GetTypeLayout(File* file, unsigned int typeWord, unsigned int count, unsigned int offset, unsigned int* outSize, unsigned int* outPadded, unsigned int* outAlign);
}

// FUNCTION: 0x004DA8E0
bool __stdcall Gff4::GetTypeLayout(File* file, unsigned int typeWord, unsigned int count, unsigned int offset, unsigned int* outSize, unsigned int* outPadded, unsigned int* outAlign)
{
    unsigned int pad = 0;
    unsigned int align = 0;
    unsigned int base = pad;
    unsigned int size;
    unsigned char flag = (unsigned char)(typeWord >> 31);
    if (typeWord != 0xe && !(flag & 1)) {
        size = file->GetTypeSize(FieldType(typeWord));
        align = file->GetTypeAlignment(FieldType(typeWord));

    } else {
        unsigned int elementSize = 0;
        base = 4;
        if (typeWord == 0xe) { elementSize = 2; align = 2; }
        else if (((unsigned char)(typeWord >> 31)) & 1) {
            elementSize = file->GetTypeSize(FieldType(typeWord & 0x7fffffff));
            align = file->GetTypeAlignment(FieldType(typeWord & 0x7fffffff));
        }
        size = elementSize * count + base;
        pad = -(int)offset & 3;
    }
    *outSize = size;
    *outPadded = (align - (pad + base + offset) % align) % align + pad;
    *outAlign = align;
    return true;
}
