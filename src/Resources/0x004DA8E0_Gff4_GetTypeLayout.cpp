#include "Gff4/File.h"
namespace Gff4 {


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
        size = file->GetTypeSize(TypeWord(typeWord));
        align = file->GetTypeAlignment(TypeWord(typeWord));

    } else {
        unsigned int elementSize = 0;
        base = 4;
        if (typeWord == 0xe) { elementSize = 2; align = 2; }
        else if (((unsigned char)(typeWord >> 31)) & 1) {
            elementSize = file->GetTypeSize(TypeWord(typeWord & 0x7fffffff));
            align = file->GetTypeAlignment(TypeWord(typeWord & 0x7fffffff));
        }
        size = elementSize * count + base;
        pad = -(int)offset & 3;
    }
    *outSize = size;
    *outPadded = (align - (pad + base + offset) % align) % align + pad;
    *outAlign = align;
    return true;
}
