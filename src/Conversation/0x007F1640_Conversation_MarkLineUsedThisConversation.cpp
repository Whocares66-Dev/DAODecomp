#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
// Isolate the legacy companion declaration bundled with StructReader.h.
#define TemplateView StructReaderTemplateView
#include "Gff4/StructReader.h"  // verified class header (tools/adopt.py)
#undef TemplateView

namespace std {
template<class T>
struct vector {
    void push_back(const T& value);
    int pad[4];
};
}

class Conversation {
public:
    char pad0[0x20];
    void * dlgData;
    Gff4::StructReader * GetLine(void* out, unsigned int index);
    void MarkLineUsedThisConversation(int line);
    char pad1[0x60 - 0x24];
    std::vector<unsigned int> usedLines;
};

// FUNCTION: 0x007F1640
void Conversation::MarkLineUsedThisConversation(int line)
{
    unsigned int local24 = 0;
    int local20[4];
    int local10[4];
    Gff4::StructReader* reader = reinterpret_cast<Conversation*>(&dlgData)->GetLine(local20, line);
    void* field = ((Gff4::TemplateView*)reader->GetTemplateView(local10))->FindFieldById(0x2fae);
    unsigned int r = reader->ReadDword(static_cast<unsigned int*>(field), &local24);
    if (r == 1) {
        usedLines.push_back(reinterpret_cast<const unsigned int&>(line));
    }
}

