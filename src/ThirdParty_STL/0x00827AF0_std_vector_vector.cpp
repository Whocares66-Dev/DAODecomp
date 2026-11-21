#include <vector>

struct Elem12A {
    int op0, op1, op2;
    Elem12A() : op0(0), op1(0), op2(0) {}
};

namespace ECBase {
template<class T>
class ECDynArray : public std::vector<T> {
public:
    explicit ECDynArray(unsigned int count) {
        if (count > 0)
            this->resize(count);
    }
};
}

// FUNCTION: 0x00827AF0 ECBase::ECDynArray<Elem12A>::ECDynArray
template ECBase::ECDynArray<Elem12A>::ECDynArray(unsigned int);

