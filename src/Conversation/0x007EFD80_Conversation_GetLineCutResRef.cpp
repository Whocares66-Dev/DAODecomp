namespace Gff4 {
class StructReader;
class TemplateView {
public:
    int GetLabel();
    void* FindFieldById(unsigned int fieldId);
};
struct RawRef { void* a; unsigned int b, c; unsigned short d; };
class GenericRef {
public:
    GenericRef(RawRef* r) : w0((unsigned int)r->a), w1(r->b), w2(r->c), w3(r->d) {}
    unsigned int w0;
    unsigned int w1;
    unsigned int w2;
    unsigned int w3;
    void GetStructReader(StructReader* out);
};
class StructReader {
public:
    int pad0[3];
    void* dataPtr;
    void* GetValueRefById(void* out, unsigned int fieldId);
    void* GetTemplateView(void* out);
    void* ReadStringPtr(void* field, void* defaultValue);
};
}

extern unsigned short DAT_00adef14;

class Conversation {
public:
    char pad0[0x20];
    Gff4::StructReader* GetLine(void* out, unsigned int index);
    void* GetLineCutResRef(unsigned int line);
};

// FUNCTION: 0x007EFD80
void* Conversation::GetLineCutResRef(unsigned int line)
{

    Gff4::StructReader sr;
    struct {
        int local20[4];
        Gff4::StructReader lineReader;
    } bufs;
    Gff4::StructReader& lineReader = bufs.lineReader;
    unsigned int* p = (unsigned int*)GetLine(&lineReader, line)->GetValueRefById(&bufs.local20, 0x2fb3);
    Gff4::GenericRef((Gff4::RawRef*)p).GetStructReader(&sr);
    if (sr.dataPtr != 0) {
        Gff4::TemplateView* tv = (Gff4::TemplateView*)sr.GetTemplateView(&lineReader);
        if (tv->GetLabel() == 0x52545543) {
            line = (unsigned int)&DAT_00adef14;
            void* field = ((Gff4::TemplateView*)sr.GetTemplateView(&lineReader))->FindFieldById(0x2fb2);
            return sr.ReadStringPtr(field, &line);
        }
    }
    return &DAT_00adef14;
}


