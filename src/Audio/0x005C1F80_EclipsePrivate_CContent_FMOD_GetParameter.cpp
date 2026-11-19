#include <windows.h>
#include <new>

namespace std {
struct string {
    string() {}
    ~string() throw() {
        if (res >= 16) {
            ::operator delete(*(void**)buf);
        }
    }
    char buf[16];
    unsigned int size;
    unsigned int res;
};
}

namespace FMOD {
class EventParameter;
class Event {
public:
    int __stdcall getParameter(const char* name, EventParameter** parameter);
};
}

namespace EclipsePrivate {

class ParamSource {
public:
    void FUN_004C3AE0(void** out);
};

class CContent_FMOD {
public:
    int pad0[0x2A];
    FMOD::Event* unkA8;
    void* GetParameter(void* param);
};
}

// FUNCTION: 0x005C1F80
void* EclipsePrivate::CContent_FMOD::GetParameter(void* param)
{
    if (unkA8 != 0) {
        void* out = 0;
        void* tmp;
        ((ParamSource*)param)->FUN_004C3AE0(&tmp);
        std::string name;
        if (unkA8->getParameter(name.res >= 16 ? *(char**)name.buf : name.buf, (FMOD::EventParameter**)&out) == 0) {
            return out;
        }
    }
    return 0;
}
