namespace std {
struct wstring {
    int pad[7];
};
}

namespace FMOD {
class EventParameter {
public:
    static int __stdcall getSeekSpeed(EventParameter* self, float* out);
    static int __stdcall setSeekSpeed(EventParameter* self, float speed);
    static int __stdcall setValue(EventParameter* self, float value);
};
}

namespace EclipsePrivate {
class CContent_FMOD {
public:
    char pad0[0xa8];
    int unkA8;
    void* GetParameter(void* name);
    bool SetParameter(void* name, float value, bool seek);
};
}

// FUNCTION: 0x005C3530
bool EclipsePrivate::CContent_FMOD::SetParameter(void* name, float value, bool seek)
{
    if (unkA8 != 0) {
        FMOD::EventParameter* p = (FMOD::EventParameter*)GetParameter(name);
        if (p != 0) {
            if (seek) {
                float* sp = (float*)&seek;
                if (FMOD::EventParameter::getSeekSpeed(p, sp) == 0) {
                    FMOD::EventParameter::setSeekSpeed(p, 0.0f);
                    FMOD::EventParameter::setValue(p, value);
                    FMOD::EventParameter::setSeekSpeed(p, *sp);
                }
                return true;
            }
            return FMOD::EventParameter::setValue(p, value) == 0;
        }
    }
    return false;
}
