class Animation {
public:
    class KeyTrack {
    public:
        void FindKeyPair(unsigned int* timePtr, float* keyOut, float* blendOut, unsigned int timeValue, unsigned short* cacheValue);
    };

    float SampleFloatTrack(unsigned int time, unsigned short* cache, void* entry);
};

// FUNCTION: 0x00811330
float Animation::SampleFloatTrack(unsigned int time, unsigned short* cache, void* entry)
{
    float local;
    reinterpret_cast<KeyTrack*>(this)->FindKeyPair((unsigned int*)&time, &local, (float*)&cache, time, cache);
    float x = *(float*)&cache;
    float t = *(float*)&time;
    return (1.0f - x) * t + local * x;
}
