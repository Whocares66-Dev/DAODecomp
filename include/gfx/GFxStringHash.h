#ifndef INC_GFxStringHash_H
#define INC_GFxStringHash_H

#include "GFxString.h"

template <class U> class GFxStringHash : public GTL::ghash<GFxString, U, GFxString::NoCaseHashFunctor>
{
    typedef GFxStringHash<U> self;
    typedef GTL::ghash<GFxString, U, GFxString::NoCaseHashFunctor> base_class;

  public:
    void operator=(const self &src)
    {
        base_class::operator=(src);
    }

    bool get_CaseInsensitive(const GFxString &key, U *pvalue) const
    {
        GFxString::NoCaseKey ikey(key);
        return base_class::get_alt(ikey, pvalue);
    }

    const U *get_CaseInsensitive(const GFxString &key) const
    {
        GFxString::NoCaseKey ikey(key);
        return base_class::get_alt(ikey);
    }
    U *get_CaseInsensitive(const GFxString &key)
    {
        GFxString::NoCaseKey ikey(key);
        return base_class::get_alt(ikey);
    }

    typedef typename base_class::iterator base_iterator;

    base_iterator find_CaseInsensitive(const GFxString &key)
    {
        GFxString::NoCaseKey ikey(key);
        return base_class::find_alt(ikey);
    }

    void set_CaseInsensitive(const GFxString &key, const U &value)
    {
        base_iterator it = find_CaseInsensitive(key);
        if (it != base_class::end())
        {
            it->second = value;
        }
        else
        {
            base_class::add(key, value);
        }
    }
};

#endif
