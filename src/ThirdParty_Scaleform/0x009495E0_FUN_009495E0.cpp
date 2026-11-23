#include "GRefCountBase.h"
// VC8 SDK and CRT intrinsic declarations use different signatures.
#define _interlockedbittestandset sdk_bittestandset
#define _interlockedbittestandreset sdk_bittestandreset
#include <windows.h>
#undef _interlockedbittestandset
#undef _interlockedbittestandreset
#include <intrin.h>
#include "GFxLineStyle.h"
#include "GFxStream.h"
// Isolate the loader header's independent legacy logging declarations.
#include "GFxLoaderTask.h"
namespace LoaderHeader {
#include "GFxLoadProcess.h"
}
using LoaderHeader::GFxLoadProcess;

// Operations not yet present in the partial verified interfaces.
struct GFxStreamOperations : GFxStream {
    void FUN_00915D20();
    bool FUN_00915C40(int bytes);
};
struct GFxLineStyleOperations : GFxLineStyle {
    void FUN_009CFAF0(GFxLoadProcess* load, int tag);
};
__forceinline GFxStream* GetStream(GFxLoadProcess* load) {
    return load->unk310 ? (GFxStream*)load->unk310 : (GFxStream*)&load->stream;
}

class GFxArrayData {
public:
    GFxLineStyle* data;
    unsigned size;
    unsigned capacity;
    void FUN_00947970(unsigned newSize);
};

void FUN_009105E0(char* log, const char* format, ...);
void FUN_00910580(char* log, const char* format, ...);

__forceinline unsigned char ReadByte(GFxStream* s) {
    ((unsigned char*)&s->unk14)[1] = 0;
    if (s->unk2C - s->unk28 < 1)
        static_cast<GFxStreamOperations*>(s)->FUN_00915D20();
    unsigned char value = ((unsigned char*)s->unk34)[s->unk28];
    ++s->unk28;
    return value;
}

__forceinline unsigned short ReadWord(GFxStream* s) {
    ((unsigned char*)&s->unk14)[1] = 0;
    if (s->unk2C - s->unk28 < 2)
        static_cast<GFxStreamOperations*>(s)->FUN_00915C40(2);
    unsigned short value = (unsigned short)(((unsigned char*)s->unk34)[s->unk28] | (((unsigned char*)s->unk34)[s->unk28 + 1] << 8));
    s->unk28 += 2;
    return value;
}

// Reads line styles into the shape's optional array and returns their starting stream position.
// FUNCTION: 0x009495E0
int GFx_ReadLineStyles(GFxArrayData* array, GFxLoadProcess* load, int tag) {
    GFxStream* s = GetStream(load);
    unsigned count = ReadByte(s);
    char* log = (char*)static_cast<LoaderHeader::GFxLogBase<GFxLoadProcess>*>(load);
    FUN_009105E0(log, "  GFx_ReadLineStyles: count = %d\n", count);
    if (count == 255) {
        s = GetStream(load);
        count = ReadWord(s);
        FUN_009105E0(log, "  GFx_ReadLineStyles: count2 = %d\n", count);
    }

    s = GetStream(load);
    int pos = s->unk30 - s->unk2C + s->unk28;
    if (array) {
        unsigned old = array->size;
        array->FUN_00947970(old + count);
        for (unsigned i = 0; i < count; ++i) {
            s = GetStream(load);
            ((unsigned char*)&s->unk14)[1] = 0;
            static_cast<GFxLineStyleOperations*>(&((GFxArrayData* volatile&)array)->data[old + i])->FUN_009CFAF0(load, (int volatile&)tag);
        }
    } else if (count > 0) {
        FUN_00910580(log, "Error: GFx_ReadLineStyles, trying to read %d linestyles into no-style shape\n", count);
    }
    return pos;
}
