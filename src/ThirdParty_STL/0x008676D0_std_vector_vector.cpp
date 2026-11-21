#include <vector>

struct Elem12A {
    int d[3];
    bool operator==(const Elem12A& other) const { return d[0] == other.d[0]; }
    bool operator<(const Elem12A& other) const { return d[0] < other.d[0]; }
};

// Graphics::ExternalDeviceCaps::displayModes at +0x14 is recorded as
// ECBase::ECDynArray<DisplayModeWHR> and is constructed by this address.
// This is the array wrapper's constructor, rather than std::vector's count
// constructor: it constructs an empty vector, then calls resize if needed.
namespace ECBase {
    template<class T> class ECDynArray : public std::vector<T> {
    public:
        ECDynArray(unsigned int n) : std::vector<T>() {
            if (n > 0)
                this->resize(n);
        }
    };
}

// FUNCTION: 0x008676D0 ECBase::ECDynArray<Elem12A>::ECDynArray
template ECBase::ECDynArray<Elem12A>::ECDynArray(unsigned int);
