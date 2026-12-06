// Bucket B ECDynArray GetSize instantiations for GraphicsStructures::Object (0x00546850..0x00546870).

#include "PCH/CorePCH.h"
#include "ECBase/ECDynArray.h"
#include "GraphicsStructures/ExportValue.h"
#include "ScriptVariableTable.h"

using ECBase::ECDynArray;

typedef GraphicsStructures::ExportValue ExportValue;

// FUNCTION: 0x00546850 ECBase::ECDynArray<ExportValue>::GetSize
template unsigned int ECDynArray<ExportValue>::GetSize();

// FUNCTION: 0x00546870 ECBase::ECDynArray<ScriptVariable >::GetSize
template unsigned int ECDynArray<ScriptVariable>::GetSize();
