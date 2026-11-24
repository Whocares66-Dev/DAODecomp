#include <string.h>
#include "Gff4/FlatFile.h"

namespace Animation {
class AnimationTreeBuilder {
public:
    bool FillGff(Gff4::FlatFile* flatFile);
    bool WriteGff(void** outData, unsigned int* outSize, unsigned int platform);
};
}
// FUNCTION: 0x008183A0
bool Animation::AnimationTreeBuilder::WriteGff(void** outData, unsigned int* outSize, unsigned int platform) {
    Gff4::FlatFile file(0x54424e41, 0x302e3156);
    unsigned char* local_c0;
    FillGff(&file);
    file.BuildImage(platform, &local_c0, (int*)outSize);
    void* dst = ::operator new(*outSize);
    *outData = dst;
    memcpy(dst, local_c0, *outSize);
    return true;
}
