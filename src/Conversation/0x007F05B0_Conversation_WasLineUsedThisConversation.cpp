#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
// Isolate the legacy companion declaration bundled with StructReader.h.
#define TemplateView StructReaderTemplateView
#include "Gff4/StructReader.h"  // verified class header (tools/adopt.py)
#undef TemplateView

namespace std {
template<class T>
struct vector {
    T* first;
    T* last;
    T* end;
    bool VectorContains(unsigned int* value);
};
}

class Conversation {
public:
    char pad0[0x20];
    void * dlgData;
    char pad1[0x60 - 0x24];
    std::vector<unsigned int> usedLines;
    Gff4::StructReader * GetLine(void* out, unsigned int index);
    bool WasLineUsedThisConversation(int line);
};

// FUNCTION: 0x007F05B0
bool Conversation::WasLineUsedThisConversation(int line)
{
    unsigned int value = 0;
    int local20[4];
    int local10[4];
    Gff4::StructReader* reader = reinterpret_cast<Conversation*>(&dlgData)->GetLine(local20, line);
    void* field = reinterpret_cast<Gff4::TemplateView*>(reader->GetTemplateView(local10))->FindFieldById(0x2fae);
    if (reader->ReadDword(static_cast<unsigned int*>(field), &value) == 1) {
        return usedLines.VectorContains((unsigned int*)&line);
    }
    return false;
}


