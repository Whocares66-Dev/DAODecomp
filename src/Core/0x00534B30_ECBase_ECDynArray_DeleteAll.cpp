#include <vector>
namespace std {
template<> class vector<void*> {
public:
    int unk0; void** first; void** last; void** end;
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}
namespace GraphicsStructures { namespace SpeedTreeForest {
struct ModelGroup { int unk0; std::vector<void*> a, b, c; };
}}
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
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
        std::vector<GraphicsStructures::SpeedTreeForest::ModelGroup*> empty;
        empty.swap(*this);
    } else {
        resize(0, 0);
    }
}

