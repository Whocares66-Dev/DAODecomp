#include "GraphicsStructures/ExportValue.h"
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> class vector {
public:
    int unk0;
    T* first;
    T* last;
    T* end;
    unsigned size() const { return first == 0 ? 0 : (unsigned)(last - first); }
    __forceinline T& operator[](unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); return first[i]; }
};
}
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    __forceinline T& operator[](unsigned i) { if (i < this->size()) return std::vector<T>::operator[](i); return s_default; }
    static T s_default;
};
}
namespace GraphicsStructures {
class Object {
public:
    void ReleaseTrackRow(unsigned slot);
    int pad0[0x19c/4];
    ECBase::ECDynArray<int> rowIndex;
    int pad1[(0x1d4-0x1ac)/4];
    ECBase::ECDynArray<ExportValue> exportValues;
};
}
// FUNCTION: 0x00546E20
void GraphicsStructures::Object::ReleaseTrackRow(unsigned slot)
{
    unsigned row = slot / exportValues.size();
    if (row < rowIndex.size()) rowIndex[row] = 0;
}
