#include "ECBase/ECDynArray.h"

// SpeedTreeLibrary passes this compiler-generated callback to __ehvec_ctor
// for each of its two five-element arrays of ECDynArray<float>.
// FUNCTION: 0x00535290 ECBase::ECDynArray<float>::`default constructor closure'
void InstantiateFloatArrayConstructor()
{
    ECBase::ECDynArray<float> arrays[5];
}
