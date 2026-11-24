#include "GraphicsStructures/ObjectNode.h"

extern "C" void* memcpy(void* dst, const void* src, unsigned int count);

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
        for (unsigned i = 0; i < exportCopies.size(); ++i) {
            ExportCopy& e = exportCopies[i];
            memcpy(e.destination, e.source, e.size);
        }
    }
}
