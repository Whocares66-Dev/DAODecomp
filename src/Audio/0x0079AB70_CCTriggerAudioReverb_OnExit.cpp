namespace std {
template<class T> struct _Tree_iterator { int* container; int* node; };
template<class T, class B> struct pair {
    T first;
    B second;
    pair();
};
struct wstring {
    wchar_t buf[8];
    int pad[3];
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
    wstring& operator=(const wstring& other);
};
}

class CCArea;
class CCTrigger;
class CGameObject {
public:
    virtual ~CGameObject();
    virtual void SetId(unsigned int id);
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
};

class CCObject : public CGameObject {
public:
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual CCArea* GetArea();
};

namespace SmartData {
class Attribute {
public:
    unsigned int Get();
};
}

class Core {
public:
    int pad0[2];
    int unk8;
    template<class T> void ListRemoveValue(T* value);
    template<class T> unsigned int* DerefValidListIterator(void* optionalIterator);
};

template<class T> class ECStack : public Core {
public:
    void Top(std::pair<std::_Tree_iterator<int>, bool>* out);
};

class CCArea {
public:
    int pad0[0x12c / 4];
    ECStack<int> reverbStack;
    void ApplyReverbPreset(float fadeTime);
};

class SoundManager {
public:
    static SoundManager* Get();
    bool SetReverbPreset(const std::wstring& nameWString, float unused, float time);
};

class CClientExoApp {
public:
    CCTrigger* GetTriggerById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class CCTrigger : public CCObject {};

class CCTriggerAudioReverb : public CCTrigger {
public:
    SmartData::Attribute unk4;
    int pad0[(0x510 - 8) / 4];
    std::wstring reverbString;
    void OnExit(bool controlled);
};

__forceinline void ReverbFromTrigger(CCTriggerAudioReverb* t)
{
    std::wstring s;
    s = t->reverbString;
    SoundManager::Get()->SetReverbPreset(s, 0.0f, -1.0f);
}

// FUNCTION: 0x0079AB70
void CCTriggerAudioReverb::OnExit(bool controlled)
{
    if (controlled) {
        CCArea* area = GetArea();
        if (area != 0) {
            unsigned int v = unk4.Get();
            area->reverbStack.ListRemoveValue(&v);
            std::pair<std::_Tree_iterator<int>, bool> it;
            area->reverbStack.Top(&it);
            if (it.second) {
                unsigned int* p = area->reverbStack.DerefValidListIterator<int>(&it);
                unsigned int id = *p;
                CCTriggerAudioReverb* t = (CCTriggerAudioReverb*)g_clientExoApp->GetTriggerById(id);
                if (t != 0) {
                    ReverbFromTrigger(t);
                }
            } else {
                area->ApplyReverbPreset(-1.0f);
            }
        } else {
            SoundManager::Get()->SetReverbPreset(L"", 0.0f, -1.0f);
        }
    }
}
