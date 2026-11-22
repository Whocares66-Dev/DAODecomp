#include "ECBase/ECString.h"

class ScriptDebugger {
public:
    void ToggleExpanded(ECBase::ECString name);
private:
    char pad[0x7c];
    int count;
    int* flagsA;
    int* unk84;
    int* flagsB;
    char pad2[0x98 - 0x8c];
    ECBase::ECString* names;
};

#pragma inline_depth(0)

// FUNCTION: 0x00A3D370
void ScriptDebugger::ToggleExpanded(ECBase::ECString name)
{
    int i = 0;
    if (count > 0) {
        int j = 0;
        do {
            if (flagsA[i] == 0) {
                if (((ECBase::ECString*)((char*)names + j))->operator==((const ECBase::ECString&)name)) {
                    flagsB[i] = (flagsB[i] != 1);
                }
            }
            ++i;
            j += 0x1c;
        } while (i < count);
    }
}
