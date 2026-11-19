namespace FMOD {
class EventParameter {
public:
    static int __stdcall getInfo(EventParameter* p, int* index, char** name);
    static int __stdcall getRange(EventParameter* p, float* min, float* max);
    static int __stdcall getSeekSpeed(EventParameter* p, float* speed);
    static int __stdcall getValue(EventParameter* p, float* value);
    static int __stdcall getVelocity(EventParameter* p, float* velocity);
};
class Event {
public:
    static int __stdcall getParameterByIndex(Event* e, int index, EventParameter** out);
};
}

namespace EclipsePrivate {
struct ParamInfo {
    char** name;
    float value;
    float rangeMin;
    float rangeMax;
    float seekSpeed;
    float velocity;
};

class CContent_FMOD {
public:
    char pad0[0xa8];
    FMOD::Event* unkA8;
    bool GetParameterInfoByIndex(int index, ParamInfo* out);
};
}

// FUNCTION: 0x005BF7A0
bool EclipsePrivate::CContent_FMOD::GetParameterInfoByIndex(int index, ParamInfo* out)
{
    if (unkA8 != 0) {
        FMOD::EventParameter* param = 0;
        int r = FMOD::Event::getParameterByIndex(unkA8, index, &param);
        if (r == 0) {
            FMOD::EventParameter::getInfo(param, 0, (char**)out);
            FMOD::EventParameter::getRange(param, &out->rangeMin, &out->rangeMax);
            FMOD::EventParameter::getSeekSpeed(param, &out->seekSpeed);
            FMOD::EventParameter::getValue(param, &out->value);
            FMOD::EventParameter::getVelocity(param, &out->velocity);
            return true;
        }
    }
    return false;
}
