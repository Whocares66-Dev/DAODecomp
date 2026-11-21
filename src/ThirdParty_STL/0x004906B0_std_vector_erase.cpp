#include <vector>
struct OnlineRec40A { int data[16]; ~OnlineRec40A(); OnlineRec40A& operator=(const OnlineRec40A&); };
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public: void RemoveAt(unsigned int index);
};
}
// FUNCTION: 0x004906B0
template<> void ECBase::ECDynArray<OnlineRec40A>::RemoveAt(unsigned int index) {
    if (index < size()) erase(begin() + index, begin() + index + 1);
}

