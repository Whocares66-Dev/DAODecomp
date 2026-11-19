// Candidate for 0x005B6180 SoundEventInstance::LessByDistance.

class SoundEventInstance {
public:
    char pad0[0xc4];
    float listenerDistance;
};

// FUNCTION: 0x005B6180
bool __cdecl LessByDistance(void* a, void* b)
{
    if (((SoundEventInstance*)a)->listenerDistance < ((SoundEventInstance*)b)->listenerDistance)
        return true;
    return false;
}
