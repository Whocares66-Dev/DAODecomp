#include "Animation/BlendNode.h"
#include "ECBase/ECDynArray.h"
#include <string.h>



namespace ECBase {
struct Hdr {
    Hdr() {}
    ~Hdr();
    int v;
};
}

// FUNCTION: 0x0054C9E0 ECBase::ECDynArray<Animation::BlendNode>::ECDynArray
template ECBase::ECDynArray<Animation::BlendNode>::ECDynArray(unsigned int count);
