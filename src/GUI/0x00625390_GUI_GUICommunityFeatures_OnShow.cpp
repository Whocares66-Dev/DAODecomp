void* operator_new(unsigned int size);

namespace std {
class wstring {
public:
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
    const wchar_t* c_str() const { return (unsigned)pad[6] >= 8u ? (const wchar_t*)pad[1] : (const wchar_t*)&pad[1]; }
};
template<class T> class vector {
public:
    void push_back(void* v);
};
}
class LocString {
public:
    int h0, h1;
    std::wstring s;
    int tail;
    LocString(unsigned int id);
    std::wstring* GetText();
};
class Core {
public:
    template<class T> int VectorIndexOf(T* v);
};
class Stub {
public:
    int unk0;
    Core* GetAddress_0xC();
    static bool __cdecl ReturnTrue(void*);
};
namespace GUI {
class GUIScreenshotSource {
public:
    virtual void vf0(); virtual void vf1(); virtual void vf2(); virtual void vf3(); virtual void vf4();
    virtual void vf5(); virtual void vf6(); virtual void vf7(); virtual void vf8(); virtual void vf9();
    virtual void vf10(); virtual void vf11(); virtual void vf12(); virtual void vf13(); virtual void vf14();
    virtual void vf15(); virtual void vf16(); virtual void vf17(); virtual void vf18(); virtual void vf19();
    virtual void RetrieveScreenshotList();
};
class GUIScene {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GUIScene();
    virtual void OnShow();
    virtual void Close();
    virtual void Hide();
    char pad0[0x1c - 4];
    GUIScreenshotSource source1c;
};
class GUICommunityFeatures : public GUIScene {
public:
    struct tagFilterData {
        char pad[0x84];
        tagFilterData(std::wstring name, bool (__cdecl* f)(void*));
        static void* operator new(unsigned int n) { return ::operator_new(n); }
    };
    char pad1[0x154 - 0x20];
    Stub attr154;
    virtual void RefreshData();
    void UpdateAchievementText();
    static bool __cdecl IsAchievementShot(void* info);
    static bool __cdecl IsPlayerShot(void* info);
    static bool __cdecl IsStoryShot(void* info);
    void OnShow();
};
}
__declspec(noinline) Core* Stub::GetAddress_0xC() { return (Core*)((char*)this + 12); }

__forceinline void AddIfMissing(Core* c, GUI::GUICommunityFeatures::tagFilterData* q)
{
    if (c->VectorIndexOf((unsigned int*)&q) == -1) {
        ((std::vector<void*>*)c)->push_back(&q);
    }
}

// FUNCTION: 0x00625390
void GUI::GUICommunityFeatures::OnShow()
{
    AddIfMissing(attr154.GetAddress_0xC(), new tagFilterData(LocString(0x61399).GetText()->c_str(), Stub::ReturnTrue));
    AddIfMissing(attr154.GetAddress_0xC(), new tagFilterData(LocString(0x6139a).GetText()->c_str(), IsAchievementShot));
    AddIfMissing(attr154.GetAddress_0xC(), new tagFilterData(LocString(0x6139b).GetText()->c_str(), IsPlayerShot));
    AddIfMissing(attr154.GetAddress_0xC(), new tagFilterData(LocString(0x6139c).GetText()->c_str(), IsStoryShot));
    source1c.RetrieveScreenshotList();
    UpdateAchievementText();
    GUIScene::OnShow();
}
