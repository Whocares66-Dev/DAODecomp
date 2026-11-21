#include <stdlib.h>
void __cdecl _invalid_parameter_noinfo();
namespace ECBase {
template<class T> class ECDynArray {
public:
    int pad0; T* begin; T* end;
    static T s_default;
    __forceinline T& operator[](unsigned int index) {
        unsigned int n = begin == 0 ? 0 : (unsigned int)(end - begin);
        if (index < n) {
            if (!begin) _invalid_parameter_noinfo();
            if (index >= (unsigned int)(end - begin)) _invalid_parameter_noinfo();
            return begin[index];
        }
        return s_default;
    }
};
}
template<class K, class V> class Map { public: V* FindValue(const K& key); int unk0[5]; };
class CombatAnimTable { public: Map<int, ECBase::ECDynArray<int>*> rowsByKey; unsigned int PickRandomRow(unsigned int key); };
// FUNCTION: 0x00A3A4A0
unsigned int CombatAnimTable::PickRandomRow(unsigned int key)
{
    ECBase::ECDynArray<int>* list = *rowsByKey.FindValue((int&)key);
    int count;
    if (list == 0 || list->begin == 0 || (unsigned int)(count = ((int)list->end - (int)list->begin) >> 2) < 1)
        return 0;
    unsigned int index = 0; if ((unsigned int)count > 1) index = (unsigned int)rand() % (unsigned int)count;
    return (*list)[index];
}

