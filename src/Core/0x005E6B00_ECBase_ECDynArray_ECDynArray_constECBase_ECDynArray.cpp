#include "ECBase/ECString.h"
#include <vector>

namespace std {
template <> vector<vector<wstring> >& vector<vector<wstring> >::operator=(const vector<vector<wstring> >&);
template <> vector<vector<ECBase::ECString> >::~vector();
}

namespace ECBase {
template <class T>
class ECDynArray : public std::vector<T> {
public:
    ECDynArray(const ECDynArray& source);
};
}

// FUNCTION: 0x005E6B00
template <>
ECBase::ECDynArray<ECBase::ECDynArray<ECBase::ECString> >::ECDynArray(const ECBase::ECDynArray<ECBase::ECDynArray<ECBase::ECString> >& source)
{
    typedef std::vector<std::vector<std::wstring> > Array;
    ((Array*)this)->operator=(*(const Array*)&source);
}
