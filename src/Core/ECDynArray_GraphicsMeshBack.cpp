#include "PCH/CorePCH.h"
#include "ECBase/ECDynArray.h"
#include "GraphicsStructures/Mesh.h"
#include "Multithreading/SynchSafePointer.h"

typedef Multithreading::SynchSafePointer<GraphicsStructures::Mesh> MeshPointer;

// FUNCTION: 0x00574CB0 ECBase::ECDynArray<Multithreading::SynchSafePointer<GraphicsStructures::Mesh>>::Back
template MeshPointer &ECBase::ECDynArray<MeshPointer>::Back();
