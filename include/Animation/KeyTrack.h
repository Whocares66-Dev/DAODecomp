#pragma once

#include <string.h>
#include <stdlib.h>
#include <xmmintrin.h>

class Animation {
public:
    // 0x00694FE0: __thiscall with this unused (CCObject::Play 0x0069B427 sets ecx, ret 8): the blend time for a length
    int BlendLength(int lengthMs, float blend);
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

