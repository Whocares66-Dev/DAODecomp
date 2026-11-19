// Candidate for 0x0067A690 CCTrigger::Create.

class CCTrigger {
public:
    CCTrigger();
    virtual ~CCTrigger();
    char pad0[0x510 - 4];
    static void* Create(int type);
};

class CCTriggerTrap : public CCTrigger {
public:
    CCTriggerTrap();
    char pad1[0x530 - 0x510];
};

class CCTriggerAreaTransition : public CCTrigger {
public:
    CCTriggerAreaTransition();
    char pad1[0x520 - 0x510];
};

class CCTriggerAudioReverb : public CCTrigger {
public:
    CCTriggerAudioReverb();
    char pad1[0x530 - 0x510];
};

class CCTriggerAudioVolume : public CCTrigger {
public:
    CCTriggerAudioVolume();
    char pad1[0x540 - 0x510];
};

class CCTriggerAudioMusicVolume : public CCTrigger {
public:
    CCTriggerAudioMusicVolume();
    char pad1[0x530 - 0x510];
};

// FUNCTION: 0x0067A690
void* CCTrigger::Create(int type)
{
    switch (type) {
    case 0:
        return new CCTrigger();
    case 2:
        return new CCTriggerTrap();
    case 1:
        return new CCTriggerAreaTransition();
    case 3:
        return new CCTriggerAudioReverb();
    case 4:
        return new CCTriggerAudioVolume();
    case 5:
        return new CCTriggerAudioMusicVolume();
    default:
        return new CCTrigger();
    }
}
