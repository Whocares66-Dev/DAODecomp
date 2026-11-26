#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
#include "Gff4/File.h"

namespace Gff4 {

    bool __stdcall StructTypesMatch(void* fileA, unsigned int typeA, void* fileB, unsigned int typeB);
}

namespace Gff4 {


bool __stdcall TranslateStructType(void* srcFile, unsigned int typeWord, void* dstFile, unsigned int* out);
}

namespace Gff4 {


    bool __stdcall GetTypeLayout(File* file, unsigned int typeWord, unsigned int count, unsigned int offset, unsigned int* outSize, unsigned int* outPadded, unsigned int* outAlign);
}

// From src/Resources/0x004D9E70_Gff4_StructTypesMatch.cpp
// FUNCTION: 0x004D9E70
bool __stdcall Gff4::StructTypesMatch(void* fileA, unsigned int typeA, void* fileB, unsigned int typeB)
{
    bool result = false;
    do {
        unsigned char hiA = (unsigned char)(typeA >> 30);
        if ((hiA & 1) == 0) {
            break;
        }
        unsigned char hiB = (unsigned char)(typeB >> 30);
        if ((hiB & 1) == 0) {
            break;
        }
        if (((typeA & 0xffff) != 0) || ((typeB & 0xffff) != 0)) {
            Gff4::TemplateView a;
            Gff4::TemplateView b;
            ((File*)fileA)->GetTemplateView(&a, typeA & 0xffff);
            ((File*)fileB)->GetTemplateView(&b, typeB & 0xffff);
            int la = a.GetLabel();
            int lb = b.GetLabel();
            if (la == -1) {
                break;
            }
            if (lb == -1) {
                break;
            }
            if (la != lb) {
                break;
            }
        }
        result = true;
    } while (0);
    return result;
}

// From src/Resources/0x004DA870_Gff4_TranslateStructType.cpp
// FUNCTION: 0x004DA870
bool __stdcall Gff4::TranslateStructType(void* srcFile, unsigned int typeWord, void* dstFile, unsigned int* out)
{
    bool ok = true;
    if ((typeWord & 0xffff) == 0) {
        *out = typeWord;
    } else {
        TemplateView buf;
        ((File*)srcFile)->GetTemplateView(&buf, typeWord & 0xffff);
        unsigned int label = (unsigned int)buf.GetLabel();
        unsigned int r = (unsigned int)((File*)dstFile)->FindTemplateByLabel(label);
        if (r != 0xffffffff) {
            *out = (r & 0xffff) | typeWord;
        } else {
            ok = false;
        }
    }
    return ok;
}

// From src/Resources/0x004DA8E0_Gff4_GetTypeLayout.cpp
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
