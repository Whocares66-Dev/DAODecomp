namespace std {
class wstring {
public:
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace ECBase {
class ECString {
public:
    char pad0[0x14];
    int length14;
    char pad1[4];
};
template<class T> class ECDynArray {
public:
    static T s_default;
    T* first;
    T* last;
    inline unsigned Size() const {
        return first == 0 ? 0 : (unsigned)(((int)last - (int)first) / 0x1c);
    }
};
template<class T> T ECDynArray<T>::s_default;
}

class CScriptEvent {
public:
    virtual void Fire(int flag);
    char pad4[0x20 - 4];
    int id20;
};

class CCModule {
public:
    char pad0[0x1F8];
    std::wstring eventScriptName;
    char pad1[0x26C - 0x1F8 - 0x1C];
    ECBase::ECDynArray<ECBase::ECString> extraEventScriptNames;
    void RunEventScript(CScriptEvent* ev, void* script, bool fire);
    void RunEventScripts(void* event);
};

// FUNCTION: 0x005FEB00
void CCModule::RunEventScripts(void* event)
{
    RunEventScript((CScriptEvent*)event, &eventScriptName, false);
    unsigned i = 0;
    int off = 0;
    while (i < extraEventScriptNames.Size()) {
        ECBase::ECString* p;
        if (i < extraEventScriptNames.Size())
            p = (ECBase::ECString*)((char*)extraEventScriptNames.first + off);
        else
            p = &ECBase::ECDynArray<ECBase::ECString>::s_default;
        if (p->length14 != 0) {
            ECBase::ECString* q;
            if (i < extraEventScriptNames.Size())
                q = (ECBase::ECString*)((char*)extraEventScriptNames.first + off);
            else
                q = &ECBase::ECDynArray<ECBase::ECString>::s_default;
            RunEventScript((CScriptEvent*)event, q, false);
        }
        i++;
        off += 0x1c;
    }
    if (event != 0) {
        ((CScriptEvent*)event)->Fire(1);
    }
}
