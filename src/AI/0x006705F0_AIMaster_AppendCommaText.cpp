#include "ECBase/ECString.h"

class AIMaster {
public:
    void AppendCommaText(const ECBase::ECString& text);
    char pad0[0x74];
    int recordScriptNames;
    ECBase::ECString scriptNames;
};

// FUNCTION: 0x006705F0
void AIMaster::AppendCommaText(const ECBase::ECString& text)
{
    if (recordScriptNames != 0) {
        scriptNames = (scriptNames + text) + L',';
    }
}
