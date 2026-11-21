#include <xmmintrin.h>

extern int g_materialApplyGeneration;
void _invalid_parameter_noinfo();

namespace std { template<class T> struct vector { int proxy; T* first; T* last; T* end; __forceinline unsigned size() const { return first ? last-first : 0; } __forceinline T& operator[](unsigned i) {  return first[i]; } }; }
namespace Renderer {
class LightState {
public:
    int pad0[0x11c/4];
    std::vector<void*> blocks;
    int pad1[(0x1fc - 0x12c)/4];
    int filledGeneration;
    static void* s_defaultIrradiancePtr;
    void Fill(void* ambient);
    void ProvideLightProbeIrradiance(void* node, void** outData, unsigned int* outSize, void* ambient);
};
}

static __forceinline void CopyIrradianceBlock(__m128* d, const __m128* s)
{
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
    d[3] = s[3];
}

// FUNCTION: 0x0046BC40
void Renderer::LightState::ProvideLightProbeIrradiance(void* node, void** outData, unsigned int* outSize, void* ambient)
{
    static __m128 s_irradiance[12];
    if (g_materialApplyGeneration != filledGeneration) {
        Fill(ambient);
    }
    unsigned int count;
    void** p;
    if (blocks.first == 0 || (count = blocks.last - blocks.first) == 0) {
        p = &s_defaultIrradiancePtr;
    } else {
        if (!(count > 0)) {
            _invalid_parameter_noinfo();
        }
        p = blocks.first;
    }
    CopyIrradianceBlock(s_irradiance, (const __m128*)*p);

    p=&(blocks.size()>1 ? blocks[1] : s_defaultIrradiancePtr);
    CopyIrradianceBlock(s_irradiance + 4, (const __m128*)*p);

    p=&(blocks.size()>2 ? blocks[2] : s_defaultIrradiancePtr);
    CopyIrradianceBlock(s_irradiance + 8, (const __m128*)*p);

    *outData = s_irradiance;
    *outSize = 0xc0;
}


