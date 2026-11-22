
// best attempt, score 19 (0 = match), GPT-6.1 Terra (Codex): Score 19; only difference at +0xa2 to +0xbe: outClassId load into esi occurs before ReadDword rather than after. Temporary LocString with forced inline copy and alias preserves all other bytes; splitting call and assignment moves the load after the call but chooses ecx then moves to esi, adding two bytes. Tested argument evaluation order, references, volatile pointer, aliases and block variations without matching.
#include "C2DASource.h"  // verified class header (tools/adopt.py)
#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
// Isolate incomplete companion declarations supplied by StructReader.h.
#define TemplateView StructReaderTemplateView
#define wstring StructReaderWString
#include "Gff4/StructReader.h"  // verified class header (tools/adopt.py)
#undef wstring
#undef TemplateView
__forceinline void* operator new(unsigned int, void* p) { return p; }

namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    wstring& operator=(const wstring& other);
    int pad[7];
};
}

class LocString {
public:
    LocString();
    LocString(unsigned int stringId);
    ~LocString() {}
    LocString& operator=(const LocString& other);
    unsigned char resolved;
    char pad0[3];
    unsigned int stringId;
    std::wstring text;
    unsigned char tlkFlag;
    unsigned char hasText;
    unsigned char isLiteral;
};

// raw storage for a LocString built in place (placement new); its destructor destroys the text
struct LocStorage {
    int w0, w1, w2, w3, w4, w5, w6, w7, w8, w9;
    ~LocStorage();
};

inline LocStorage::~LocStorage() { ((LocString*)this)->text.~wstring(); }



class GdaStore {
public:
    C2DASource* FindTable(unsigned int tableId);
};

struct Rules {
    int pad0;
    GdaStore* gdaStore;
};
extern Rules* g_rules;



__forceinline LocString* CopyLoc(const LocString* src, LocString* d) {
    d->resolved = src->resolved;
    d->stringId = src->stringId;
    d->text = src->text;
    d->tlkFlag = src->tlkFlag;
    d->hasText = src->hasText;
    d->isLiteral = src->isLiteral;
    return d;
}

class SaveLoadProxy {
public:
    static void __stdcall ReadMetaClass(unsigned int s0, unsigned int s1, unsigned int s2, unsigned int s3, void* destLocString, unsigned int* volatile outClassId);
};

// FUNCTION: 0x006CC300
void __stdcall SaveLoadProxy::ReadMetaClass(unsigned int s0, unsigned int s1, unsigned int s2, unsigned int s3, void* destLocString, unsigned int* volatile outClassId)
{
    int buf[4];
    LocString* d;
    d = CopyLoc(&LocString(), (LocString*)destLocString);
    destLocString = 0;
    Gff4::StructReader* reader = (Gff4::StructReader*)&s0;
    void* field = ((Gff4::TemplateView*)reader->GetTemplateView(buf))->FindFieldById(0x41a3);
    unsigned int value = reader->ReadDword((unsigned int*)field, (unsigned int*)&destLocString);
    unsigned int* id = outClassId;
    *id = value;
    C2DASource* table = g_rules->gdaStore->FindTable(3);
    if (table != 0) {
        if (table->GetIntByRowId(*id, 0x3273f70d, (int*)&outClassId)) {
            *d = LocString((unsigned int)outClassId);
        }
    }
}

