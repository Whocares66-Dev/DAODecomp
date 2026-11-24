#include "Math/Vector4f.h"
#include "Math/Float4.h"
#include "ECBase/ECDynArray.h"


// SpeedTreeLibrary uses this default constructor callback for its Vector4f arrays.
// FUNCTION: 0x00535280 ECBase::ECDynArray<Math::Float4>::`default constructor closure'
void InstantiateVector4fArrayConstructor()
{
    ECBase::ECDynArray<Math::Float4> arrays[5];
}
