#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
// Isolate the legacy companion declaration bundled with StructReader.h.
#define TemplateView StructReaderTemplateView
#include "Gff4/StructReader.h"  // verified class header (tools/adopt.py)
#undef TemplateView

class Conversation {
public:
    void* GetLine(void* out, unsigned int index);
};

class ConversationFile : public Conversation {
public:
    const wchar_t* LineCondPlotGuid(unsigned int line);
};

// FUNCTION: 0x007EF6B0
const wchar_t* ConversationFile::LineCondPlotGuid(unsigned int line)
{
    struct Bufs { unsigned int lineOut[4]; unsigned int tv[4]; };
    Bufs b;
    Gff4::StructReader* sr = (Gff4::StructReader*)GetLine(b.lineOut, line);
    void* fd = ((Gff4::TemplateView*)sr->GetTemplateView(b.tv))->FindFieldById(0x2fb0);
    Gff4::StructReader sub = sr->GetStructField((Gff4::Field*)fd);
    if (sub.dataPtr != 0) {
        wchar_t* def = (wchar_t*)L"";
        void* fd2 = ((Gff4::TemplateView*)sub.GetTemplateView(b.tv))->FindFieldById(0x300c);
        return (const wchar_t*)sub.ReadStringPtr(fd2, &def);
    }
    return L"";
}
