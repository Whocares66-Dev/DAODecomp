#include "DirtySDK/ProtoUpnp.h"
#include "DirtySDK/Util.h"

namespace DirtySDK {

extern char DAT_00c1e61c[16];

// FUNCTION: 0x0044A4A0
static char* ProtoUpnpFormatInt(int value) {
    ds_snzprintf(DAT_00c1e61c, sizeof(DAT_00c1e61c), "%d", value);
    return DAT_00c1e61c;
}

void ProtoUpnpUpdate(ProtoUpnpRef* ref) {
    ProtoUpnpFormatInt((int)ref);
}

}
