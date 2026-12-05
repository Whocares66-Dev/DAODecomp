#include "PCH/GraphicsPCH.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"

// The vector's first element, or null when it is empty; XMLToGff4Converter.cpp calls it out of line (declared there
// without a body), one COMDAT per element type.
namespace GraphicsStructures
{
template <class T> T *__fastcall VectorFrontOrNull(ECBase::ECDynArray<T> *v)
{
    if (!v->empty())
        return &v->front();
    return 0;
}
} // namespace GraphicsStructures

// FUNCTION: 0x00599C40 VectorFrontOrNull
template ECBase::ECString *__fastcall GraphicsStructures::VectorFrontOrNull<ECBase::ECString>(
    ECBase::ECDynArray<ECBase::ECString> *);
