#include <windows.h>
#include "ILodRecycler.h"

namespace std {
template<class A, class B> struct pair { A first; B second; };
}


DWORD __stdcall FUN_0041E870();

void __cdecl _invalid_parameter_noinfo();

namespace ECBase {
template<class T> class ECDynArray {
public:
    int unk0;
    T* begin;
    T* end;
    T* cap;
    __forceinline unsigned int size() const {
        return begin ? static_cast<unsigned int>(end - begin) : 0;
    }

    __forceinline T& operator[](unsigned int index) {
        if (!(index < size()))
            _invalid_parameter_noinfo();
        return begin[index];
    }

    void RemoveRange(unsigned int index, unsigned int count);
};
}

typedef ECBase::ECDynArray<std::pair<unsigned int, float> > BandList;
typedef std::pair<unsigned int, float> BandEntry;

class LodManager : public ILodRecycler {
public:
    char pad0[0x2c - 4];
    BandList lists[3];
    char pad1[0x160 - 0x5c];
    int unk160;
    static BandEntry s_defaultEntry;
    void BandOfDistance(float* obj);
    void ClassifyDistancesTimed();
};

// FUNCTION: 0x00618F80
void LodManager::ClassifyDistancesTimed()
{
    DWORD startTick = FUN_0041E870();
    bool timedOut = false;
    int bandIdx = 0;
    do {
        if (timedOut) {
            return;
        }
        unsigned int count = 0;
        {
            unsigned int listSize = lists[bandIdx].size();
            if (listSize != 0) {
                do {
                    if (timedOut) {
                        break;
                    }
                    BandEntry* entry;
                    BandList* arr = &lists[bandIdx];
                    if (count < (arr->begin == 0 ? 0 : (unsigned int)(arr->end - arr->begin))) {
                        if (!(count < (arr->begin == 0 ? 0 : (unsigned int)(arr->end - arr->begin))))
                            _invalid_parameter_noinfo();
                        entry = arr->begin + count;
                    } else {
                        entry = &s_defaultEntry;
                    }
                    BandOfDistance((float*)entry);
                    count = count + 1;
                    if (unk160 != 0) {
                        DWORD now = FUN_0041E870();
                        timedOut = now - startTick > unk160;
                    }
                } while (count < (unsigned int)listSize);
                if (count > 0) {
                    lists[bandIdx].RemoveRange(0, count);
                }

            }
        }
        bandIdx = bandIdx + 1;
    } while (bandIdx < 3);
}
