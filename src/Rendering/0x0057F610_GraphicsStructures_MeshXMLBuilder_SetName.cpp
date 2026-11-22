// Candidate for 0x0057F610 GraphicsStructures::MeshXMLBuilder::SetName. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
namespace ECBase {

}

namespace GraphicsStructures {
class MeshXMLBuilder {
public:
    char pad0[8];
    ECBase::ECString name;
    void SetName(const wchar_t* n);
};
}

// FUNCTION: 0x0057F610
void GraphicsStructures::MeshXMLBuilder::SetName(const wchar_t* n)
{
    name.Assign(n);
}
