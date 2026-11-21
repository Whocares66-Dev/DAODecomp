#include <xmmintrin.h>

namespace ECBase {
template<class T> class ECDynArray {
public:
    T* volatile begin;
    T* end;
    static T s_default;
    int size() const { T* p = begin; return p == 0 ? 0 : (int)(end - p); }
    T& operator[](unsigned i) {
        T* p = begin; if (p == 0 || i >= (unsigned)((end - p))) return s_default;
        return begin[i];
    }
};
}

namespace GraphicsStructures {
class ObjectNode {
public:
    char pad0[0x100];
    __m128 restTranslation;
    __m128 localScale;
};

class Object;


class Object {
public:
    struct ExportCopy {
        unsigned char size;
        void* source;
        void* destination;
    };
    void UpdateBoundsBoxAndExports(double unused);
private:
    char pad0[0x58];
    ObjectNode* rootNode;
    char pad1[0xec - 0x5c];
    bool placeChanged;
    char pad2[0x140 - 0xed];
    __m128 boundsMin;
    __m128 boundsMax;
    char pad3[0x1e8 - 0x160];
    ECBase::ECDynArray<ExportCopy> exportCopies;
    char pad4[0x250 - 0x1f0];
    Object* boundsBox;
};
}

extern "C" void* memcpy(void* dst, const void* src, unsigned int count);

// FUNCTION: 0x005476A0
void GraphicsStructures::Object::UpdateBoundsBoxAndExports(double unused)
{
    if (boundsBox != 0) {
        __m128 maximum = boundsMax; __m128 minimum = boundsMin;
        (*(Object* volatile*)&boundsBox)->rootNode->localScale = _mm_sub_ps(maximum, minimum);
        ObjectNode* n = (*(Object* volatile*)&boundsBox)->rootNode;
        *(__m128*)&n->restTranslation = boundsMin;
    }
    if (placeChanged == true) {
        for (unsigned i = 0; i < (unsigned)exportCopies.size(); ++i) {
            ExportCopy& e = exportCopies[i];
            memcpy(e.destination, e.source, e.size);
        }
    }
}






