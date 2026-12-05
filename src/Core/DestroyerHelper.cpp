#include "PCH/CorePCH.h"
#include "Destroyer/DestroyerHelper.h"
#include "AbilityInstance.h"
#include <list>

template __declspec(noinline) void std::list<Destroyer::DestroyerHelperBase *>::push_back(
    Destroyer::DestroyerHelperBase *const &);

// From src/Core/0x0062A100_Destroyer_DestroyerHelper_Destroy.cpp
namespace Destroyer
{
// FUNCTION: 0x0062A100
template <class T> void DestroyerHelper<T>::Destroy()
{
    delete instance;
}

} // namespace Destroyer

template class Destroyer::DestroyerHelper<AbilityInstance>;

namespace Destroyer
{
typedef std::list<DestroyerHelperBase *> HelperList;

__forceinline void Add(HelperList *helpers, DestroyerHelperBase *helper)
{
    helpers->push_back(helper);
}

// FUNCTION: 0x0062CF10
void __fastcall AddAbilityInstance(HelperList *helpers, void *, AbilityInstance *instance)
{
    Add(helpers, new DestroyerHelper<AbilityInstance>(instance));
}
} // namespace Destroyer
