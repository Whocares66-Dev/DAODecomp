class CCArea;

class SoundEventInstance {
public:
    void SetReverbPresetName(void* name);
    bool Start(int startArg, bool cutsceneScale);
};

class CCArea {
public:
    void GetReverbPresetAtPoint(void* point, void* outName);
};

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
    virtual CCArea* GetArea();  // slot 40 (+0xA0)

    char pad0[0x120 - 4];
    int pointPos[3];                       // +0x120
    char pad1[0x440 - 0x12C];
    SoundEventInstance* eventInstance;     // +0x440
    char pad2[0x460 - 0x444];
    int reverbPreset[7];                   // +0x460 (std::wstring)
    char pad3[0x4A1 - 0x47C];
    unsigned char playingAsked;            // +0x4A1

    void Play();
};

// FUNCTION: 0x007C20F0
void CCSoundObject::Play()
{
    if (eventInstance != 0) {
        playingAsked = 1;
        CCArea* area = GetArea();
        if (area != 0) {
            area->GetReverbPresetAtPoint(pointPos, reverbPreset);
            eventInstance->SetReverbPresetName(reverbPreset);
        }
        eventInstance->Start(0, false);
    }
}
