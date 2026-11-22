#include "ECInput/Event.h"
#include <vector>
#include <intrin.h>

struct Stub {
    unsigned int words[4];
    ECInput::Event* ZeroDwords_0_4_8_C();
};

template<> void std::vector<ECInput::Event>::resize(size_type n, ECInput::Event value);

struct Guard {
    std::vector<ECInput::Event>* value;
    Guard(std::vector<ECInput::Event>* v, ECInput::Event*& first,
          ECInput::Event*& last, ECInput::Event*& end) : value(v) {
        _ReadWriteBarrier();
        first = 0;
        last = 0;
        end = 0;
    }
    ~Guard() { if (value) value->~vector(); }
};


// FUNCTION: 0x0087C8C0 std::vector<ECInput::Event>::vector
template<> std::vector<ECInput::Event>::vector(size_type n)
{
    Guard guard(this, _Myfirst, _Mylast, _Myend);
    if (n > 0) {
        Stub value;
        resize(n, *value.ZeroDwords_0_4_8_C());
    }
    guard.value = 0;
}

std::vector<ECInput::Event>* Instantiate(unsigned int n) {
    return new std::vector<ECInput::Event>(n);
}




