namespace FMOD {
class EventParameter;
class Event {
public:
    static int __stdcall getParameterByIndex(Event* self, int index, EventParameter** out);
};
class EventParameter {
public:
    static int __stdcall setSeekSpeed(EventParameter* self, float speed);
    static int __stdcall setVelocity(EventParameter* self, float velocity);
    static int __stdcall setValue(EventParameter* self, float value);
};
}

namespace EclipsePrivate {
class CContent_FMOD {
public:
    virtual ~CContent_FMOD();
    int pad0[0x29];
    FMOD::Event* unkA8;
    bool SetParameterByIndex(int index, const void* param);
};
}

// FUNCTION: 0x005BF820
bool EclipsePrivate::CContent_FMOD::SetParameterByIndex(int index, const void* param)
{
    if (unkA8 != 0) {
        FMOD::EventParameter* p = 0;
        if (FMOD::Event::getParameterByIndex(unkA8, index, &p) == 0) {
            const float* rec = (const float*)param;
            FMOD::EventParameter::setSeekSpeed(p, rec[4]);
            FMOD::EventParameter::setVelocity(p, rec[5]);
            FMOD::EventParameter::setValue(p, rec[1]);
            return true;
        }
    }
    return false;
}
