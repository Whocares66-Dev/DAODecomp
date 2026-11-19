namespace Quaternion {
void* __cdecl Slerp(void* out, void* a, void* b, float t);
}

namespace Animation {
void __cdecl DecodeRotation32(unsigned int packed, float* out);
void __cdecl DecodeRotation48(unsigned short* packed, float* out);
void __cdecl DecodeRotation64(unsigned int low, unsigned int high, float* out);

class KeyTrack {
public:
    void FindKeyPair(void* key0, void* key1, float* blend, unsigned short time, unsigned short* cache);
};

class ModelAnimationNode {
public:
    void* SampleRotation(void* out, unsigned short time, unsigned short* cache, int unk4);
private:
    int unk0;
    int unk4;
    int unk8;
    int keyType;
};
}

// FUNCTION: 0x008118D0
void* Animation::ModelAnimationNode::SampleRotation(void* out, unsigned short time, unsigned short* cache, int unk4)
{
    float local_38;
    float local_34[8];
    unsigned char keys[2][8];

    local_34[0] = 0.0f;
    local_34[1] = 0.0f;
    local_34[2] = 0.0f;
    local_34[3] = 1.0f;
    local_34[7] = 1.0f;
    local_34[4] = 0.0f;
    local_34[5] = 0.0f;
    local_34[6] = 0.0f;
    if (keyType == 0x12) {
        ((KeyTrack*)this)->FindKeyPair(local_34, local_34 + 4, &local_38, time, cache);
    }
    else if (keyType == 10) {
        ((KeyTrack*)this)->FindKeyPair(keys[0], keys[1], &local_38, time, cache);
        Animation::DecodeRotation64(*(unsigned int*)keys[0], *(unsigned int*)(keys[0] + 4), local_34);
        Animation::DecodeRotation64(*(unsigned int*)keys[1], *(unsigned int*)(keys[1] + 4), local_34 + 4);
    }
    else if (keyType == 8) {
        ((KeyTrack*)this)->FindKeyPair(keys[0], keys[1], &local_38, time, cache);
        Animation::DecodeRotation48((unsigned short*)keys[0], local_34);
        Animation::DecodeRotation48((unsigned short*)keys[1], local_34 + 4);
    }
    else if (keyType == 6) {
        ((KeyTrack*)this)->FindKeyPair(keys[1], keys[0], &local_38, time, cache);
        Animation::DecodeRotation32(*(unsigned int*)keys[1], local_34);
        Animation::DecodeRotation32(*(unsigned int*)keys[0], local_34 + 4);
    }
    else {
        ((float*)out)[0] = local_34[0];
        ((float*)out)[1] = local_34[1];
        ((float*)out)[2] = local_34[2];
        ((float*)out)[3] = local_34[3];
        return out;
    }
    Quaternion::Slerp(out, local_34, local_34 + 4, local_38);
    return out;
}
