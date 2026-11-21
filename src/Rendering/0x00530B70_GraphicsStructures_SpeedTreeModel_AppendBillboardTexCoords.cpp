#include "Math/VectorUA4f.h"  // verified class header (tools/adopt.py)
namespace Math {

}

namespace ECBase {
template<class T> class ECDynArray {
public:
    static Math::VectorUA4f s_default;
};
}

namespace GraphicsStructures {

struct Quad {
    float v0, v1, v2, v3;
};

struct BillboardLibrary {
    int pad0[0x208 / 4];
    int begin;
    int end;
    int pad1[(0x218 - 0x210) / 4];
    unsigned int index;
};

class SpeedTreeModel {
public:
    int pad0[0xfc / 4];
    unsigned int index;
    int pad1[(0x9e4 - 0x100) / 4];
    unsigned int billboardCount;
    int billboardData;
    void AppendBillboardTexCoords(BillboardLibrary* library);
};

// FUNCTION: 0x00530B70
void SpeedTreeModel::AppendBillboardTexCoords(BillboardLibrary* library)
{
    unsigned int idx = library->index;
    BillboardLibrary* lib = library;
    this->index = idx;
    if (billboardCount > 0) {
        unsigned int elemOff = idx << 4;
        unsigned int offset = 0;
        library = (BillboardLibrary*)billboardCount;
        do {
            Math::VectorUA4f* dst;
            Quad tmp;
            float* data = (float*)(billboardData + offset);
            tmp.v0 = data[4];
            int begin = lib->begin;
            tmp.v1 = data[5];
            tmp.v2 = data[0];
            tmp.v3 = data[1];
            int count = (lib->end - begin) >> 4;
            if (begin == 0 || idx >= (unsigned int)count) {
                dst = &ECBase::ECDynArray<Math::VectorUA4f>::s_default;
            } else {
                dst = (Math::VectorUA4f*)(begin + elemOff);
            }
            idx = idx + 1;
            elemOff = elemOff + 0x10;
            dst->VectorUA4f::VectorUA4f(&tmp);
            lib->index = lib->index + 1;
            offset = offset + 0x20;
            library = (BillboardLibrary*)((int)library - 1);
        } while (library != 0);
    }
}

}
