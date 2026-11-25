#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/ExportValue.h"

// out of line in the exe: 0x0054C880 (8-byte elements), 0x005AE960 (4-byte), 0x0054C920 (ExportValue)
template<> void std::vector<unsigned __int64>::resize(size_type newSize);
template<> void std::vector<void*>::resize(size_type newSize);
template<> void std::vector<GraphicsStructures::ExportValue>::resize(size_type newSize);

// FUNCTION: 0x0054CC40
void GraphicsStructures::Object::ClearAnimationArrays()
{
    unk18C.resize(0);
    unk19C.resize(0);
    exportValues.resize(0);
    controllers.DeleteAll(false);
    dependencies.DeleteAll(false);
    boundingShapeObjects.DeleteAll(false);
}
