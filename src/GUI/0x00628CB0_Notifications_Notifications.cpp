// Candidate for 0x00628CB0 Notifications::~Notifications.
#include "Notifications.h"

template<> inline __declspec(noinline)
void std::vector<Alert*>::_Tidy()
{
    if (_Myfirst != 0) {
        _Destroy(_Myfirst, _Mylast);
        this->_Alval.deallocate(_Myfirst, _Myend - _Myfirst);
    }
    _Myfirst = 0;
    _Mylast = 0;
    _Myend = 0;
}

static __forceinline unsigned int AlertCount(ECBase::ECDynArray<Alert*>& array)
{
    Alert** first = array.RawFirst();
    if (!first)
        return 0;

    Alert** last;
    const unsigned char* from = reinterpret_cast<const unsigned char*>(&array.RawLastRef());
    unsigned char* to = reinterpret_cast<unsigned char*>(&last);
    for (unsigned int n = 0; n < sizeof(last); ++n)
        to[n] = from[n];

    return static_cast<unsigned int>(last - first);
}

// FUNCTION: 0x00628CB0
Notifications::~Notifications()
{
    unsigned int i = 0;
    ECBase::ECDynArray<Alert*>* arr = alerts.GetValueAddress();
    for (; i < AlertCount(*arr); ++i) {
        pool.Release(reinterpret_cast<void**>(arr->GetOrDefault(i)));
    }
    alerts.GetValueAddress()->Clear(false);
    uberAlerts.GetValueAddress()->DestroyAll(0);
}
