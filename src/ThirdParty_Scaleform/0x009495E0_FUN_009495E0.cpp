#include "dao_vc8_intrin.h"
#include "gfx/GFxLoadProcess.h"
#include "GFxLineStyle.h"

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
    unsigned count = load->ReadU8();
    char* log = (char*)static_cast<GFxLogBase<GFxLoadProcess>*>(load);
    FUN_009105E0(log, "  GFx_ReadLineStyles: count = %d\n", count);
    if (count == 255) {
        count = load->ReadU16();
        FUN_009105E0(log, "  GFx_ReadLineStyles: count2 = %d\n", count);
    }

    int pos = load->GetStream()->Tell();
    if (array) {
        unsigned old = array->size;
        array->FUN_00947970(old + count);
        for (unsigned i = 0; i < count; ++i) {
            load->AlignStream();
            ((GFxArrayData* volatile&)array)->data[old + i].Read(load, (GFxTagType)(int volatile&)tag);
        }
    } else if (count > 0) {
        FUN_00910580(log, "Error: GFx_ReadLineStyles, trying to read %d linestyles into no-style shape\n", count);
    }
    return pos;
}
