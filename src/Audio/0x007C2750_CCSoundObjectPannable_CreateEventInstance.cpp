// Candidate for 0x007C2750 CCSoundObjectPannable::CreateEventInstance.

struct EventProperties {
    int v[0x14];
};

class SoundEventInstance {
public:
    bool GetEventProperties(EventProperties* out, bool fromEvent);
    bool SetEventProperties(EventProperties* block);
};

class CCSoundObject {
public:
    int CreateEventInstance();
};

class CCSoundObjectPannable : public CCSoundObject {
public:
    char pad0[0x440 - sizeof(CCSoundObject)];
    SoundEventInstance* eventInstance;
    int CreateEventInstance();
};

// FUNCTION: 0x007C2750
int CCSoundObjectPannable::CreateEventInstance()
{
    int result = CCSoundObject::CreateEventInstance();
    if (eventInstance != 0)
    {
        EventProperties props;
        if (eventInstance->GetEventProperties(&props, false))
        {
            ((float*)&props)[12] = 1.0f;
            props.v[19] = 0;
            eventInstance->SetEventProperties(&props);
        }
    }
    return result;
}
