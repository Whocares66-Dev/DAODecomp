#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)


extern int DAT_00adef14;

namespace Graphics {
class IRenderableNode {
public:
    void GetUserParamName(void* out);
};
}

// FUNCTION: 0x00533060
void Graphics::IRenderableNode::GetUserParamName(void* out)
{
    ((ECBase::ECString*)out)->Assign((const wchar_t*)&DAT_00adef14);
}
