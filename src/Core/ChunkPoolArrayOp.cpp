#include "PCH/CorePCH.h"
#include "ChunkPool.h"
#include "CameraRigBehaviour.h"

// The exe calls the record array's element access out of line in Acquire (the
// other functions inline it), and its resize(n) out of line in Grow.
// FUNCTION: 0x00616C40 ECBase::ECDynArray<CameraRigBehaviour*>::operator[]
template __declspec(noinline) CameraRigBehaviour *&ECBase::ECDynArray<CameraRigBehaviour *>::operator[](unsigned int);
