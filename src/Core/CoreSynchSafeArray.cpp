#include "PCH/CorePCH.h"
#include "ECBase/ECDynArray.h"
#include "GraphicsStructures/Morph.h"
#include "GraphicsStructures/ObjectBlueprint.h"
#include "Multithreading/SynchSafePointer.h"

typedef Multithreading::SynchSafePointer<GraphicsStructures::Morph> MorphPointer;
typedef Multithreading::SynchSafePointer<GraphicsStructures::ObjectBlueprint> BlueprintPointer;

// FUNCTION: 0x00574D10 ECBase::ECDynArray<Multithreading::SynchSafePointer<GraphicsStructures::Morph>>::Back
template MorphPointer &ECBase::ECDynArray<MorphPointer>::Back();

// FUNCTION: 0x00574D70 ECBase::ECDynArray<Multithreading::SynchSafePointer<GraphicsStructures::ObjectBlueprint>>::Back
template BlueprintPointer &ECBase::ECDynArray<BlueprintPointer>::Back();
