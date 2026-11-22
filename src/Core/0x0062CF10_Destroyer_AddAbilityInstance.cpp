#include "Destroyer/DestroyerHelper.h"

namespace std {
template<class T> struct list {
    void push_back(const T& v);
};
}

namespace Destroyer {
typedef std::list<DestroyerHelperBase*> HelperList;

__forceinline void Add(HelperList* helpers, DestroyerHelperBase* helper)
{
    helpers->push_back(helper);
}

// FUNCTION: 0x0062CF10
void __fastcall AddAbilityInstance(HelperList* helpers, void*, AbilityInstance* instance)
{
    Add(helpers, new DestroyerHelper<AbilityInstance>(instance));
}
}

