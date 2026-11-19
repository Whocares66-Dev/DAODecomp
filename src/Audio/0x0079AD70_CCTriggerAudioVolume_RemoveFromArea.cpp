// Candidate for 0x0079AD70 CCTriggerAudioVolume::RemoveFromArea.

extern unsigned int DAT_00c34aa0;

class CCSoundObject {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C();
    virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4C();
    virtual void vf50(); virtual void vf54(); virtual void vf58(); virtual void vf5C();
    virtual void vf60(); virtual void vf64(); virtual void vf68(); virtual void vf6C();
    virtual void vf70(); virtual void vf74(); virtual void vf78(); virtual void vf7C();
    virtual void vf80(); virtual void vf84(); virtual void vf88(); virtual void vf8C();
    virtual void vf90(); virtual void vf94(); virtual void vf98(); virtual void vf9C();
    virtual void vfA0(); virtual void vfA4(); virtual void vfA8(); virtual void vfAC();
    virtual void vfB0(); virtual void vfB4(); virtual void vfB8(); virtual void vfBC();
    virtual void vfC0(); virtual void vfC4(); virtual void vfC8(); virtual void vfCC();
    virtual void vfD0(); virtual void vfD4(); virtual void vfD8(); virtual void vfDC();
    virtual void vfE0(); virtual void vfE4(); virtual void vfE8(); virtual void vfEC();
    virtual void vfF0(); virtual void vfF4(); virtual void vfF8();
    virtual void RemoveFromArea();  // slot 63 (+0xFC)
};

class CClientExoApp {
public:
    CCSoundObject* GetSoundObjectById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class CCTrigger {
public:
    void RemoveFromArea();
};

class CCTriggerAudioReverb : public CCTrigger {
public:
};

class CCTriggerAudioVolume : public CCTriggerAudioReverb {
public:
    int pad0[0x538 / 4];
    unsigned int* unk538;
    unsigned int unk53c;
    void RemoveFromArea();
};

// FUNCTION: 0x0079AD70
void CCTriggerAudioVolume::RemoveFromArea()
{
    CCTrigger::RemoveFromArea();
    unsigned int n = unk53c;
    for (unsigned int i = 0; i < n; ++i) {
        unsigned int* p;
        if (i >= unk53c) {
            p = &DAT_00c34aa0;
        } else {
            p = &unk538[i];
        }
        CCSoundObject* obj = g_clientExoApp->GetSoundObjectById(*p);
        obj->RemoveFromArea();
    }
}
