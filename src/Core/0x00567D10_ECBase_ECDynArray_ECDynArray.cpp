#include <string>
#include "GraphicsStructures/ModelExport.h"
#include <vector>
#include "ECBase/ECDynArray.h"




// FUNCTION: 0x00567D10
ECBase::ECDynArray<GraphicsStructures::ModelExport>::ECDynArray(unsigned int count) {
    if (count > 0)
        resize(count, GraphicsStructures::ModelExport());
}

