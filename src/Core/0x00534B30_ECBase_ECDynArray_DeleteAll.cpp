#define vector runtime_vector
#include <vector>
#undef vector
#include "GraphicsStructures/SpeedTreeForest/ModelGroup.h"

namespace std {
template<class T> vector<T>::~vector() throw()
{
    reinterpret_cast<runtime_vector<T>*>(this)->~runtime_vector();
}
}
namespace ECBase {
template<class T> class ECDynArray : public std::runtime_vector<T> {
public:
    void DeleteAll(bool freeStorage);
};
}
// FUNCTION: 0x00534B30
void ECBase::ECDynArray<GraphicsStructures::SpeedTreeForest::ModelGroup*>::DeleteAll(bool freeStorage)
{
    unsigned count = size();
    for (unsigned i = 0; i < count; ++i)
        delete (*this)[i];
    if (freeStorage) {
        clear();
        std::runtime_vector<GraphicsStructures::SpeedTreeForest::ModelGroup*> empty;
        empty.swap(*this);
    } else {
        resize(0, 0);
    }
}
