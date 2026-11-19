// Candidate for 0x0079B7D0 CCTriggerAudioVolume::SetLocation.

class CCTrigger {
public:
    void SetLocation(void* area, void* position, void* orientation);
    int pad[0x530 / 4];
};

class CCSoundObject {
public:
    void AddToArea(void* area);
};

class CClientExoApp {
public:
    void* GetSoundObjectById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;
extern unsigned int DAT_00C34AA0[];

class CCTriggerAudioVolume : public CCTrigger {
public:
    float unk530;
    float unk534;
    unsigned int* unk538;
    unsigned int unk53c;
    void SetLocation(void* area, void* position, void* orientation);
};

// FUNCTION: 0x0079B7D0
void CCTriggerAudioVolume::SetLocation(void* area, void* position, void* orientation)
{
    CCTrigger::SetLocation(area, position, orientation);
    unsigned int count = unk53c;
    unsigned int i = 0;
    if (count > 0) {
        do {
            unsigned int* p;
            if (i >= unk53c)
                p = &DAT_00C34AA0[0];
            else
                p = &unk538[i];
            CCSoundObject* so = (CCSoundObject*)g_clientExoApp->GetSoundObjectById(*p);
            so->AddToArea(area);
            ++i;
        } while (i < count);
    }
}
