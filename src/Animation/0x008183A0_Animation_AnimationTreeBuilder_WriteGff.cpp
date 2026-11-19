// Candidate for 0x008183A0 Animation::AnimationTreeBuilder::WriteGff

namespace Gff4 {
class FlatFile {
public:
    ~FlatFile();
    char buf[0xac];
};
class File : public FlatFile {
public:
    File(unsigned int fileType, unsigned int version) throw();
    void BuildImage(unsigned int platform, unsigned char** outData, int* outSize);
};
}

void* operator_new(unsigned int size);
void* memcpy(void* dst, const void* src, unsigned int count);

namespace Animation {
class AnimationTreeBuilder {
public:
    bool FillGff(void* flatFile);
    bool WriteGff(void** outData, unsigned int* outSize, unsigned int platform);
};
}

// FUNCTION: 0x008183A0
bool Animation::AnimationTreeBuilder::WriteGff(void** outData, unsigned int* outSize, unsigned int platform) {
    Gff4::File file(0x54424e41, 0x302e3156);
    unsigned char* local_c0;
    FillGff(&file);
    file.BuildImage(platform, &local_c0, (int*)outSize);
    void* dst = operator_new(*outSize);
    *outData = dst;
    memcpy(dst, local_c0, *outSize);
    return true;
}
