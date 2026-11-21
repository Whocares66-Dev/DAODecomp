#include <vector>
namespace ECBase { template<class T> class ECDynArray : public std::vector<T> { public: void RemoveAt(unsigned int index); }; }
// FUNCTION: 0x004A62E0
template<class T> void ECBase::ECDynArray<T>::RemoveAt(unsigned int index) {
 if (index < this->size()) this->erase(this->begin() + index, this->begin() + index + 1);
}
template class ECBase::ECDynArray<unsigned int>;
