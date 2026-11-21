void operator delete(void*) throw();

namespace std {
class string {
public:
    int pad0;
    union {
        char buf[16];
        char* ptr;
    } data;
    unsigned size;
    unsigned capacity;

    ~string()
    {
        if (capacity >= 16) {
            operator delete(data.ptr);
        }
        capacity = 15;
        size = 0;
        data.buf[0] = 0;
    }

    __forceinline const char* _Myptr() const
    {
        return 16 <= capacity ? data.ptr : data.buf;
    }

    __forceinline const char* c_str() const { return _Myptr(); }
};

class wstring {
public:
    int pad0;
    union {
        wchar_t buf[8];
        wchar_t* ptr;
    } data;
    unsigned size;
    unsigned capacity;

    string FUN_004C3AE0();
};
}

namespace FMOD {
struct EventGroup;
struct EventGroupVtbl {
    void* slots[11];
    int (__stdcall *getProperty)(EventGroup*, const char* name, void* value);
};
struct EventGroup {
    EventGroupVtbl* vtbl;
};

struct EventProject;
struct EventProjectVtbl {
    void* slots[2];
    int (__stdcall *getGroup)(EventProject*, const char* name, bool cacheEvents, EventGroup** group);
};
struct EventProject {
    EventProjectVtbl* vtbl;
};
}

namespace EclipsePrivate {
class CContentBank {
public:
    virtual ~CContentBank();
    virtual bool Load();
    virtual bool PrecacheGroup(void*, bool);
    virtual bool Precache(bool);
    virtual unsigned GetMemoryUsedKB();
    virtual bool GetGroupProperty(std::wstring*, std::wstring*, int*);
};

class CContentBank_FMOD : public CContentBank {
public:
    virtual bool GetGroupProperty(std::wstring* groupName, std::wstring* propertyName, int* outValue);

    int pad04;
    int nameData[4];
    int nameSize;
    unsigned nameRes;
    char pad20[0x4c - 0x20];
    FMOD::EventProject* handle;
};
}

// FUNCTION: 0x005C2290
bool EclipsePrivate::CContentBank_FMOD::GetGroupProperty(std::wstring* groupName, std::wstring* propertyName, int* outValue)
{
    if (handle) {
        std::string narrowGroup = groupName->FUN_004C3AE0();
        FMOD::EventGroup* group;
        int result = handle->vtbl->getGroup(handle, narrowGroup.c_str(), false, &group);
        if (result == 0) {
            std::string narrowProperty = propertyName->FUN_004C3AE0();
            int value;
            result = group->vtbl->getProperty(group, narrowProperty.c_str(), &value);
            if (result == 0) {
                *outValue = value;
                return true;
            }
        }
    }
    return false;
}
