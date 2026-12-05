#include "PCH/FaceFXPCH.h"
#include "OC3Ent/Face/FxCompiledFaceGraph.h"

namespace OC3Ent
{
namespace Face
{

// FUNCTION: 0x00A0B7E0
int FUN_00A0B7E0(unsigned int mode)
{
    int result = 3;
    switch (mode)
    {
    case 0:
    case 3:
        return 0;
    case 1:
    case 4:
        return 1;
    case 2:
    case 5:
        result = 2;
        break;
    case 6:
        return 3;
    }
    return result;
}

} // namespace Face
} // namespace OC3Ent
