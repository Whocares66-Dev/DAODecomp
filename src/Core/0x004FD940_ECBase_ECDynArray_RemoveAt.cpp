// ECDynArray<Multithreading::SynchSafePointer<Graphics::MaterialShader> >::RemoveAt (MaterialShaderManager's shader
// lists; the library's ECDynArray<General::SafePointer<?>>, whose callees are SynchSafePointer's): erases the element
// at index when the index is below the size.
#include "Graphics/MaterialShader.h"
#include "Multithreading/SynchSafePointer.h"
#include "ECBase/ECDynArray.h"

// FUNCTION: 0x004FD940 ECBase::ECDynArray<Multithreading::SynchSafePointer<Graphics::MaterialShader> >::RemoveAt
template<> void ECBase::ECDynArray<Multithreading::SynchSafePointer<Graphics::MaterialShader> >::RemoveAt(unsigned int index)
{
    if (index < this->size()) {
        this->erase(this->begin() + index, this->begin() + index + 1);
    }
}
