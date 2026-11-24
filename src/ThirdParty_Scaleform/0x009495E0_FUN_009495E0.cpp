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
#include "GFxLoaderTask.h"
#include "GFxLoadProcess.h"

// Operations not yet present in the partial verified interfaces.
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

// Reads line styles into the shape's optional array and returns their starting stream position.
// FUNCTION: 0x009495E0
int GFx_ReadLineStyles(GFxArrayData* array, GFxLoadProcess* load, int tag) {
    GFxStream* s = GetStream(load);
    unsigned count = s->ReadU8();
    char* log = (char*)static_cast<GFxLogBase<GFxLoadProcess>*>(load);
    FUN_009105E0(log, "  GFx_ReadLineStyles: count = %d\n", count);
    if (count == 255) {
        s = GetStream(load);
        count = s->ReadU16();
        FUN_009105E0(log, "  GFx_ReadLineStyles: count2 = %d\n", count);
    }

    s = GetStream(load);
    int pos = s->Tell();
    if (array) {
        unsigned old = array->size;
        array->FUN_00947970(old + count);
        for (unsigned i = 0; i < count; ++i) {
            s = GetStream(load);
            s->Align();
            static_cast<GFxLineStyleOperations*>(&((GFxArrayData* volatile&)array)->data[old + i])->FUN_009CFAF0(load, (int volatile&)tag);
        }
    } else if (count > 0) {
        FUN_00910580(log, "Error: GFx_ReadLineStyles, trying to read %d linestyles into no-style shape\n", count);
    }
    return pos;
}
