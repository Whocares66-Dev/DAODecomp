#include "GraphicsStructures/ObjectNodeCloth.h"
#include "ECBase/ECDynArray.h"
#include <algorithm>
#include <functional>
#include <utility>

namespace D3DDriver {
unsigned int __cdecl GetVertexElementTypeSize(int type);
}

typedef std::pair<unsigned int, unsigned int> RangePair;
typedef ECBase::ECDynArray<RangePair> RangeVec;

// FUNCTION: 0x005651F0
void __stdcall GraphicsStructures::ObjectNodeCloth::CollectVertexRanges(void* elements, int* outOffset, void* ranges)
{
    if (outOffset != 0) {
        *outOffset = -1;
    }

    int* elem = (int*)elements;
    RangeVec* vec = (RangeVec*)ranges;
    bool found = false;

    if (*elem != -1) {
        elem += 3;
        do {
            int usage = elem[0];
            if (usage == 3) {
                if (!found) {
                    if (outOffset != 0) {
                        *outOffset = elem[-2];
                    }
                    found = true;
                }
            } else if (usage == 5 && elem[-3] == 0) {
                RangePair pr;
                pr.second = D3DDriver::GetVertexElementTypeSize(elem[-1]);
                pr.first = elem[-2];
                vec->push_back(pr);
            }
            elem += 6;
        } while (elem[-3] != -1);
    }

    if (vec->size() > 0) {
        std::sort(vec->begin(), vec->end(), std::less<RangePair>());
        int count = (int)vec->size();
        for (int i = 0; i < count - 1; ++i) {
            if ((*vec)[i + 1].first == (*vec)[i].first + (*vec)[i].second) {
                (*vec)[i].second += (*vec)[i + 1].second;
                vec->VectorEraseAt(i + 1);
            }
        }
    }
}
