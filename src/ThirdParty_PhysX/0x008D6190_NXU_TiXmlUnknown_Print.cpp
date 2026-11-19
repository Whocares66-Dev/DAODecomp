// Candidate for 0x008D6190 NXU::TiXmlUnknown::Print.
#include <stdio.h>

extern char DAT_00B39704[];

int FUN_008C1A60(void* f, const char* fmt, ...);

namespace NXU {
class TiXmlUnknown {
public:
    char pad0[0x20];
    char* unk20;
    void Print(FILE* cfile, int depth) const;
};
}

// FUNCTION: 0x008D6190
void NXU::TiXmlUnknown::Print(FILE* cfile, int depth) const
{
    if (depth > 0) {
        do {
            FUN_008C1A60(cfile, DAT_00B39704);
            depth = depth - 1;
        } while (depth != 0);
    }
    FUN_008C1A60(cfile, "<%s>", this->unk20 + 8);
}
