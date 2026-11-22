#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
// Isolate the legacy companion declaration bundled with StructReader.h.
#define TemplateView StructReaderTemplateView
#include "Gff4/StructReader.h"  // verified class header (tools/adopt.py)
#undef TemplateView

namespace std {
template<class T>
struct vector {
    int VectorIndexOf(const T* value);
    void push_back(const T& value);
    int pad[4];
};
}

inline void PushBackUnique(std::vector<unsigned int>& v, unsigned int value)
{
    if (v.VectorIndexOf(&value) == -1)
        v.push_back(value);
}

class LocString { public: LocString(); int a; unsigned int b; std::wstring text; int c; };

class CCParty {
public:
    char pad0[0x2f0];
    std::vector<unsigned int> seenLines;
};

class CClientExoApp {
public:
    CCParty * GetParty();
};

extern CClientExoApp* g_clientExoApp;

class Conversation {
public:
    char pad0[0x20];
    void * dlgData;
    Gff4::StructReader * GetLine(void* out, unsigned int index);
    LocString GetLineText(unsigned int line);
    void MarkLineSeenInGame(int line);
};

// FUNCTION: 0x007F1700
void Conversation::MarkLineSeenInGame(int line)
{
    unsigned int dw = 0;
    int buf1[4];
    int buf2[4];
    Conversation* dlg = reinterpret_cast<Conversation*>(&dlgData);
    Gff4::StructReader* reader = dlg->GetLine(buf1, line);
    void* field = ((Gff4::TemplateView*)reader->GetTemplateView(buf2))->FindFieldById(0x2fae);
    if (reader->ReadDword(static_cast<unsigned int*>(field), &dw) == 2) {
        CCParty* party = g_clientExoApp->GetParty();
        if (party != 0) {
            PushBackUnique(party->seenLines, dlg->GetLineText(line).b);
        }
    }
}
