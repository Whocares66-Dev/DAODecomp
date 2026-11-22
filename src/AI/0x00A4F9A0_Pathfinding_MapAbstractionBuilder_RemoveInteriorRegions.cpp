#include <stddef.h>
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> class vector {
public:
    int proxy;
    T *first, *last, *end;
    vector(unsigned int);
    void resize(unsigned int);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    T& operator[](unsigned int i) { if (!(i < size())) _invalid_parameter_noinfo(); return *(first+i); }
};
}
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    static T s_default;
    ECDynArray() : std::vector<T>(0) {}
    void RemoveAt(unsigned int);
    T& at(unsigned int i) { return i < this->size() ? std::vector<T>::operator[](i) : s_default; }
};
}
namespace Pathfinding {
class MapAbstractionBuilder {
public:
    char pad0[0x10];
    std::vector<std::vector<int> > listB;
    char pad20[0x10];
    int blocksX, blocksY, blockSide, blockArea;
    int RemoveInteriorRegions(unsigned int col, int row);
};
}
using namespace Pathfinding;
// FUNCTION: 0x00A4F9A0
int MapAbstractionBuilder::RemoveInteriorRegions(unsigned int col, int row)
{
    unsigned int block = blocksX * row + col;
    ECBase::ECDynArray<int> used;
    int i;
    for (i = 0; i < blockArea; ++i)
        if ((int)used.size() <= listB[block][i])
            used.resize(listB[block][i] + 1);
    for (i = 0; i < blockArea; ++i)
        if (listB[block][i] > 0 && (i < blockSide || i >= blockArea-blockSide || i % blockSide == 0 || i % blockSide == blockSide-1))
            used.at(listB[block][i]) = 1;
    int removed = 0;
    for (i = 0; i < blockArea; ++i) {
        if (listB[block][i] > 0 && used.at(listB[block][i]) == 0) {
            ++removed;
            unsigned int label = listB[block][i];
            used.RemoveAt(label);
            for (int j = 0; j < blockArea; ++j) {
                if (listB[block][j] == label)
                    listB[block][j] = -1;
                else if (listB[block][j] > (int)label)
                    --listB[block][j];
            }
        }
    }
    return removed;
}


