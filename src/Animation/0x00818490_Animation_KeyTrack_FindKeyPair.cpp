#include <string.h>
#include <stdlib.h>
#include <xmmintrin.h>

extern "C" void* memcpy(void* dst, const void* src, size_t count);

__forceinline float FastRecip(float x)
{
    float rc;
    _mm_store_ss(&rc, _mm_rcp_ss(_mm_load_ss(&x)));
    rc = (float)(rc * (2.0 - rc * x));
    return rc;
}

class Animation {
public:
    class KeyTrack {
    public:
        int count;     // +0
        unsigned int unk4;
        unsigned char* data;     // +8
        unsigned int stride;     // +0xc
        __forceinline unsigned short* Key(unsigned int i) {
            return (unsigned short*)(data + i * stride);
        }
        void FindKeyPair(unsigned int* timePtr, float* keyOut, float* blendOut, unsigned int timeValue, unsigned short* cacheValue);
        void FindKeyPair(void* key0, void* key1, float* blend, unsigned short time, unsigned short* cache);
    };
};

// FUNCTION: 0x00818490
void Animation::KeyTrack::FindKeyPair(void* key0, void* key1, float* blend, unsigned short time, unsigned short* cache)
{
    unsigned short idx = *cache;
    unsigned short* p7 = Key(idx);
    unsigned short* p5 = Key((idx + 1) % (unsigned int)count);
    int sd = (int)time - (int)*p7;
    if ((0x7fff < abs(sd)) ^ (sd < 0)) {
        if (time > *p7) {
            idx = (unsigned short)(count - 1);
            p5 = p7;
            p7 = Key(idx);
        }
        while (idx > 0 && *p7 > time) {
            --idx;
            p5 = p7;
            p7 = Key(idx);
        }
    } else {
        if (time < *p7) {
            p5 = p7;
            p7 = (unsigned short*)data;
            idx = 0;
        }
        while ((int)(idx + 1) < count && *p7 < time) {
            ++idx;
            p5 = p7;
            p7 = Key(idx);
        }
    }
    float b = (float)((int)time - (int)*p5) * FastRecip((float)((int)*p7 - (int)*p5));
    memcpy(key0, p5 + 1, stride - 2);
    memcpy(key1, p7 + 1, stride - 2);
    *blend = b;
    *cache = idx;
}
