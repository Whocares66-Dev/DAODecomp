#include "CCArea.h"
#include "CCObject.h"

// FUNCTION: 0x0067CD00
int CCArea::FindObjectIndexByX(unsigned int* outIndex, float x)
{
    int last = objectIds.InlineSize() - 1;
    int hi = last;
    int lo = 0;
    for (;;) {
        if (lo >= hi && lo != last) {
            if (lo == hi) {
                *outIndex = lo;
                return 1;
            }
            return 0;
        }
        int mid = (lo + hi) >> 1;
        CCObject* obj = GetCCObjectById(objectIds[mid]);
        if (obj == 0)
            break;
        if (obj->position.x >= x) {
            if (mid == hi) {
                *outIndex = mid;
                return 1;
            }
            hi = mid;
        } else {
            lo = mid + 1;
        }
    }
    return 0;
}
