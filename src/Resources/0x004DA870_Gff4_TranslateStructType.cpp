#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
namespace Gff4 {

struct File {
    void* GetTemplateView(void* out, unsigned int index);
    int FindTemplateByLabel(unsigned int label);
};
bool __stdcall TranslateStructType(void* srcFile, unsigned int typeWord, void* dstFile, unsigned int* out);
}

// FUNCTION: 0x004DA870
bool __stdcall Gff4::TranslateStructType(void* srcFile, unsigned int typeWord, void* dstFile, unsigned int* out)
{
    bool ok = true;
    if ((typeWord & 0xffff) == 0) {
        *out = typeWord;
    } else {
        struct B { int a, b, c, d; } buf;
        ((File*)srcFile)->GetTemplateView(&buf, typeWord & 0xffff);
        unsigned int label = (unsigned int)((TemplateView*)&buf)->GetLabel();
        unsigned int r = (unsigned int)((File*)dstFile)->FindTemplateByLabel(label);
        if (r != 0xffffffff) {
            *out = (r & 0xffff) | typeWord;
        } else {
            ok = false;
        }
    }
    return ok;
}
