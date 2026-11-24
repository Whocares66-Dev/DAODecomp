#include "GraphicsStructures/ObjectNode.h"

extern "C" void* memcpy(void* dst, const void* src, unsigned int count);

// exportCopies (+0x1E4) is an ECDynArray<ExportCopy>; Object.h keeps it as raw storage for now.
#define EXPORT_COPIES (*reinterpret_cast<ECBase::ECDynArray<ExportCopy>*>(exportCopies))

// FUNCTION: 0x005476A0
void GraphicsStructures::Object::UpdateBoundsBoxAndExports(double unused)
{
    Object* volatile& box = boundsBox;
    if (boundsBox != 0) {
        __m128 maximum = boundsMax.v;
        __m128 minimum = boundsMin.v;
        *reinterpret_cast<__m128*>(&box->rootNode->localScale) = _mm_sub_ps(maximum, minimum);
        ObjectNode* node = box->rootNode;
        *reinterpret_cast<__m128*>(&node->restTranslation) = boundsMin.v;
    }
    if (placeChanged == true) {
        for (unsigned i = 0; i < EXPORT_COPIES.size(); ++i) {
            ExportCopy& e = EXPORT_COPIES[i];
            memcpy(e.destination, e.source, e.size);
        }
    }
}
