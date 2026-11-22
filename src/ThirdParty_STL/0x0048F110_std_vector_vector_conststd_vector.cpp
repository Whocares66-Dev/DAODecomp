#include "Online/DatedRecord.h"  // verified class header (tools/adopt.py)

namespace std {
template<class T> class vector {
public:
    vector() : _Myfirst(0), _Mylast(0), _Myend(0) {}
    ~vector() { _Tidy(); }
    void _Tidy() throw();
    void resize(unsigned int, T);
private:
    int pad0;
    T* _Myfirst;
    T* _Mylast;
    T* _Myend;
};
template<> void vector<Online::DatedRecord>::resize(unsigned int, Online::DatedRecord);
}
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    ECDynArray(unsigned int n);
};
template<> ECDynArray<Online::DatedRecord>::ECDynArray(unsigned int n);
// FUNCTION: 0x0048F110
ECDynArray<Online::DatedRecord>::ECDynArray(unsigned int n) {
    if (n > 0) resize(n, Online::DatedRecord());
}
}
