#include <stdlib.h>
#include <intrin.h>
namespace NXU {
class NxSimpleTriangleMesh {
public:
    void* unk00; void* unk04; void* unk08; void* unk0C; void* unk10; void* unk14; void* unk18;
    ~NxSimpleTriangleMesh();
};
}
// FUNCTION: 0x008CF2A0
NXU::NxSimpleTriangleMesh::~NxSimpleTriangleMesh() {
    if (unk10) free(unk10);
    unk10 = 0; unk14 = 0; unk18 = 0;
    _ReadWriteBarrier();
    if (unk00) free(unk00);
    unk00 = 0; unk04 = 0; unk08 = 0;
}
