#include <vector>

namespace Physics {
struct Contact { int unk[8]; Contact(const Contact&) {} Contact() {} };
}

class Core {
public:
    template<class T> void VectorClear(bool release);
};

// FUNCTION: 0x0046DBD0
template<class T> void Core::VectorClear(bool release)
{
    std::vector<T>& v = *(std::vector<T>*)this;
    if (release) {
        v.erase(v.begin(), v.end());
        std::vector<T> tmp;
        tmp.swap(v);
    } else {
        if (!v.empty()) {
            v.resize(0);
        }
    }
}

template void Core::VectorClear<Physics::Contact>(bool);
