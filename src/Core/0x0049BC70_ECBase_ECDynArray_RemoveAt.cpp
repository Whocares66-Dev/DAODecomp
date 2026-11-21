#include <vector>
struct OfferTag { int unk[9]; };
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    void RemoveAt(unsigned int index);
};
}
// FUNCTION: 0x0049BC70
void ECBase::ECDynArray<OfferTag>::RemoveAt(unsigned int index)
{
    if (index < size()) {
        erase(begin() + index, begin() + index + 1);
    }
}
