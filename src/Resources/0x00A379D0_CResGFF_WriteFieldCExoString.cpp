#include <string.h>
#include "CResGFF.h"

// FUNCTION: 0x00A379D0
int CResGFF::WriteFieldCExoString(void* structRef, const ECBase::ECString& value, char* label)
{
    if (structRef == 0 || label == 0) {
        return 0;
    }
    if (unk60 != 0) {
        GrowBuffers();
    }
    void* f;
    if (unkB0 == 0 || (f = GetStructField((unsigned int*)structRef, FindFieldIndex((unsigned int*)structRef, label))) == 0) {
        f = AddField((unsigned int*)structRef, label, 10);
        if (f == 0) {
            return 0;
        }
    }
    unsigned int count = value.size();
    unsigned int* data = (unsigned int*)AllocFieldData(-1, 0, count + 4);
    if (data == 0) {
        return 0;
    }
    ((int*)f)[2] = (int)data - (int)unk38;
    *data++ = count;
    memcpy(data, value.ToNarrow().c_str(), count);
    return 1;
}
