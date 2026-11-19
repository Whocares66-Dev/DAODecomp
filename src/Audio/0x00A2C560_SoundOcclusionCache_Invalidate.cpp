// Candidate for 0x00A2C560 SoundOcclusionCache::Invalidate.

class SoundOcclusionCache {
public:
    void Invalidate();

private:
    int pad0[0x40 / 4];
    float occlusion0;      // +0x40
    int pad1[(0x70 - 0x44) / 4];
    float occlusion1;      // +0x70
    int pad2[(0xa0 - 0x74) / 4];
    float occlusion2;      // +0xa0
    int pad3[(0xd0 - 0xa4) / 4];
    float occlusion3;      // +0xd0
    int pad4[(0x100 - 0xd4) / 4];
    float occlusion4;      // +0x100
    int pad5[(0x130 - 0x104) / 4];
    float occlusion5;      // +0x130
    int pad6[(0x160 - 0x134) / 4];
    float occlusion6;      // +0x160
    int pad7[(0x190 - 0x164) / 4];
    float occlusion7;      // +0x190
};

// FUNCTION: 0x00A2C560
void SoundOcclusionCache::Invalidate()
{
    occlusion0 = -1.0f;
    occlusion1 = -1.0f;
    occlusion2 = -1.0f;
    occlusion3 = -1.0f;
    occlusion4 = -1.0f;
    occlusion5 = -1.0f;
    occlusion6 = -1.0f;
    occlusion7 = -1.0f;
}
