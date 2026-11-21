
// best attempt, score 19 (0 = match), GPT-6.1 Terra (Codex): Score 19; only difference at +0xa2 to +0xbe: outClassId load into esi occurs before ReadDword rather than after. Temporary LocString with forced inline copy and alias preserves all other bytes; splitting call and assignment moves the load after the call but chooses ecx then moves to esi, adding two bytes. Tested argument evaluation order, references, volatile pointer, aliases and block variations without matching.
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

class C2DASource {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual bool GetIntByRowId(unsigned int rowId, unsigned int columnHash, int* out);
};

class GdaStore {
public:
    C2DASource* FindTable(unsigned int tableId);
};

struct Rules {
    int pad0;
    GdaStore* gdaStore;
};
extern Rules* g_rules;

namespace Gff4 {
class TemplateView {
public:
    void* FindFieldById(unsigned int fieldId);
};
class StructReader {
public:
    TemplateView* GetTemplateView(void* out);
    unsigned int ReadDword(void* field, unsigned int* out);
};
}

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
    void* field = reader->GetTemplateView(buf)->FindFieldById(0x41a3);
    unsigned int value = reader->ReadDword(field, (unsigned int*)&destLocString);
    unsigned int* id = outClassId;
    *id = value;
    C2DASource* table = g_rules->gdaStore->FindTable(3);
    if (table != 0) {
        if (table->GetIntByRowId(*id, 0x3273f70d, (int*)&outClassId)) {
            *d = LocString((unsigned int)outClassId);
        }
    }
}

