namespace std {
class wstring {
public:
    int pad[7];
    wstring();
    ~wstring();
};
}

extern unsigned char DAT_00B59404;

namespace SmartData {
class SmartObject { public: virtual void* GetClassInfo(); int pad[(0x8 - 4) / 4]; };
}
namespace Messages {
class MessageObserver { public: virtual void OnNotify(void* message); int pad[(0x14 - 4) / 4]; };
}
typedef SmartData::SmartObject Base18;
typedef Messages::MessageObserver Base20;
class Base34 { public: virtual void vf00(); };
class Base38 { public: virtual void vf00(); int pad[(0x38 - 4) / 4]; };
class Base70 { public: virtual void vf00(); };

class CCRoot { public: virtual ~CCRoot(); int pad[(0x18 - 4) / 4]; };

class CCObject : public CCRoot, public Base18, public Base20, public Base34, public Base38, public Base70 {
public:
    CCObject(unsigned char kind, int id);
    virtual ~CCObject();
    void SetVisible(unsigned char visible);
};

class SoundEventInstance {
public:
    void Stop(unsigned char immediate);
    ~SoundEventInstance();
};

void RemoveFromArea();
void operator_delete(void* p);

class CCSoundObject : public CCObject {
public:
    CCSoundObject(int objectId);
    virtual ~CCSoundObject();
    void RemoveFromArea();
    int pad1[(0x440 - 0x74) / 4];
    SoundEventInstance* eventInstance;
    std::wstring sound;
    std::wstring reverbPreset;
    int pad2[(0x48C - 0x47C) / 4];
    float maxDistanceMult;
    int pad3[(0x4A0 - 0x490) / 4];
    unsigned char active;
    unsigned char playingAsked;
    unsigned char inWorld;
    unsigned char occludable;
    unsigned char field_0x4a4;
};

// FUNCTION: 0x007C27A0
CCSoundObject::~CCSoundObject()
{
    RemoveFromArea();
    if (eventInstance != 0) {
        eventInstance->Stop(0);
        SoundEventInstance* p = eventInstance;
        if (p != 0) {
            p->~SoundEventInstance();
            operator_delete(p);
            eventInstance = 0;
        }
    }
}
