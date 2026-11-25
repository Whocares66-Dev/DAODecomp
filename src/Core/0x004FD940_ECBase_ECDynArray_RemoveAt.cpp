#include <vector>
namespace Multithreading { template<class T> class SynchSafePointer { public: T* a; T* b; void Release(); ~SynchSafePointer() { Release(); } SynchSafePointer& operator=(const SynchSafePointer&); }; }
namespace ECBase { template<class T> class ECDynArray : public std::vector<T> { public: void erase_at(unsigned int index); }; }
// FUNCTION: 0x004FD940
template<class T> void ECBase::ECDynArray<T>::erase_at(unsigned int index) {
 if (index < this->size()) this->erase(this->begin() + index, this->begin() + index + 1);
}
template class ECBase::ECDynArray<Multithreading::SynchSafePointer<int> >;
