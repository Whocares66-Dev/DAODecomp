// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxArray.h"

// Copying a GASArraySortOnFunctor (sortOn) copies its per-field comparators.
// FUNCTION: 0x009B6780 std::garray_base<GASArraySortFunctor,std::garray<GASArraySortFunctor> >::operator=
template void GTL::garray_base<GASArraySortFunctor, GTL::garray<GASArraySortFunctor> >::operator=(
    const GTL::garray_base<GASArraySortFunctor, GTL::garray<GASArraySortFunctor> > &);

// FUNCTION: 0x009B6A50
void GASArrayObject::PopFront()
{
    if (Elements.size())
    {
        delete Elements[0];
        for (unsigned i = 1; i < Elements.size(); i++)
            Elements[i - 1] = Elements[i];
        Elements[Elements.size() - 1] = 0;
        Elements.resize(Elements.size() - 1);
    }
}

// FUNCTION: 0x009B6D50
bool GASArrayObject::SetMember(GASEnvironment *penv, const GASValue &name, const GASValue &val,
                               const GASPropFlags &flags)
{
    if (name.IsNumber())
    {
        int index = (int)name.ToNumber(penv);
        if (index >= 0)
        {
            if (index >= GetSize())
                Resize(index + 1);
            if (!Elements[index])
                Elements[index] = new GASValue;
            *Elements[index] = val;
            return true;
        }
    }
    return GASObject::SetMember(penv, name, val, flags);
}
