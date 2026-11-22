// Object::UpdatePhase calls slot 52 with the update time.
#define vf52() UpdateBoundsBoxAndExports(double unused); struct ExportCopy
#include "GraphicsStructures/ObjectNode.h"
#undef vf52

extern "C" void* memcpy(void* dst, const void* src, unsigned int count);

namespace GraphicsStructures {
struct Object::ExportCopy {
    unsigned char size;
    void* source;
    void* destination;
};

class ObjectBounds : public Object {
public:
    char padF0[0x140 - 0xf0];
    __m128 boundsMin;
    __m128 boundsMax;
    char pad160[0x1e4 - 0x160];
    ECBase::ECDynArray<ExportCopy> exportCopies;
    char pad1F4[0x250 - 0x1f4];
    ObjectBounds* boundsBox;
};
}

// FUNCTION: 0x005476A0
void GraphicsStructures::Object::UpdateBoundsBoxAndExports(double unused)
{
    ObjectBounds* object = static_cast<ObjectBounds*>(this);
    ObjectBounds* volatile& box = object->boundsBox;
    if (object->boundsBox != 0) {
        __m128 maximum = object->boundsMax;
        __m128 minimum = object->boundsMin;
        *reinterpret_cast<__m128*>(&(*reinterpret_cast<ObjectNode**>(&box->pad30[(0x58 - 0x30) / 4]))->localScale) = _mm_sub_ps(maximum, minimum);
        ObjectNode* node = (*reinterpret_cast<ObjectNode**>(&box->pad30[(0x58 - 0x30) / 4]));
        *reinterpret_cast<__m128*>(&node->restTranslation) = object->boundsMin;
    }
    if (unkEC == true) {
        ECBase::ECDynArray<ExportCopy>& copies = object->exportCopies;
        ExportCopy* volatile& begin = copies.first;
        for (unsigned i = 0; ; ++i) {
            ExportCopy* first = begin;
            if (i >= (first == 0 ? 0u : unsigned(copies.last - first))) break;
            first = begin;
            ExportCopy& e = first == 0 || i >= unsigned(copies.last - first)
                ? copies.s_default : begin[i];
            memcpy(e.destination, e.source, e.size);
        }
    }
}

