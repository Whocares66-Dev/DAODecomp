#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
namespace Gff4 {

class StructReader {
public:
    void * GetValueRefById(void* out, unsigned int fieldId);
    void * GetTemplateView(void* out);
    void * image;
    unsigned int imageSize;
    unsigned int typeIndex;
    void * dataPtr;
};
struct RawRef {
    void * a;
    unsigned int b;
    unsigned int c;
    unsigned short d;
};
class GenericRef {
public:
    GenericRef(RawRef* r) {
        a = r->a;
        b = r->b;
        c = r->c;
        d = r->d;
    }
    void GetStructReader(void* out);
    void * a;
    unsigned int b;
    unsigned int c;
    unsigned int d;
};
}

class Conversation {
public:
    char pad0[0x20];
    void * dlgData;
    Gff4::StructReader * GetLine(void* out, unsigned int index);
    void GetLineCut(void* out, unsigned int line);
};

// FUNCTION: 0x007EFCC0
void Conversation::GetLineCut(void* out, unsigned int line)
{
    struct Bufs { int valueOut[4]; int lineOut[4]; } b;
    Gff4::StructReader sr;
    int* lineOut = b.lineOut;
    int* valueOut = b.valueOut;
    Gff4::RawRef* src = (Gff4::RawRef*)GetLine(lineOut, line)->GetValueRefById(valueOut, 0x2fb3);
    Gff4::GenericRef(src).GetStructReader(&sr);
    if (sr.dataPtr != 0) {
        Gff4::TemplateView* tv = (Gff4::TemplateView*)sr.GetTemplateView(lineOut);
        if (tv->GetLabel() == 0x20545543) {
            *(void**)out = sr.image;
            *((unsigned int*)out + 1) = sr.imageSize;
            *((unsigned int*)out + 2) = sr.typeIndex;
            *((void**)((char*)out + 0xc)) = sr.dataPtr;
            return;
        }
    }
    *((unsigned int*)out + 2) = 0;
    *(unsigned int*)out = 0;
    *((unsigned int*)out + 1) = 0;
    *((unsigned int*)out + 3) = 0;
}
