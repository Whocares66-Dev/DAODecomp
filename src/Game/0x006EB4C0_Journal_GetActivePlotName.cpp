#include "ECBase/ECString.h"

class Stub {
public:
    void* GetAddress_0xC();
};

struct JournalEntry {
    int pad0[0x58 / 4];
    Stub resRef;
};

namespace SmartData {
template <class T>
struct Attribute {
    T Get();
};
}

class Journal {
public:
    int pad0[0xd8 / 4];
    SmartData::Attribute<JournalEntry*> activePlot;
    void* GetActivePlotName(void* outString);
};

// FUNCTION: 0x006EB4C0
void* Journal::GetActivePlotName(void* outString) {
    volatile int tmp = 0;
    ECBase::ECString* out = (ECBase::ECString*)outString;
    if (activePlot.Get()) {
        void* source = ((Stub*)((char*)activePlot.Get() + 0x58))->GetAddress_0xC();
        out->ECBase::ECString::ECString(*(ECBase::ECString*)source);
        return outString;
    }
    out->ECBase::ECString::ECString((const char*)"");
    return outString;
}
