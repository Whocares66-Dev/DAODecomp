// Candidate for 0x005B6AB0 SoundEventInstance::SetEventProperties.

void* operator_new(unsigned int size);

struct EventProperties {
    int v[0x14];
};

class SoundEventInstance {
public:
    char pad0[0x74];
    EventProperties* cachedProperties;
    bool ApplyEventProperties();
    bool SetEventProperties(EventProperties* block);
};

// FUNCTION: 0x005B6AB0
bool SoundEventInstance::SetEventProperties(EventProperties* block)
{
    if (block)
    {
        if (cachedProperties == 0)
            cachedProperties = (EventProperties*)operator_new(0x50);
        *cachedProperties = *block;
        return ApplyEventProperties();
    }
    return false;
}
