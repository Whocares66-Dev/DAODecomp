#include "../../include/Destroyer/DestroyerHelper.h"
#include "AbilityInstance.h"

// From src/Core/0x0062A100_Destroyer_DestroyerHelper_Destroy.cpp
namespace Destroyer {
// FUNCTION: 0x0062A100
template <class T>
void DestroyerHelper<T>::Destroy()
{
    delete instance;
}

}

template class Destroyer::DestroyerHelper<AbilityInstance>;
