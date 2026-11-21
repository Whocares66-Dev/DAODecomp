extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
class wstring {
public:
    wchar_t buf[8];
    int pad[3];
    wstring();
    ~wstring();
};
template<class T> class vector {
public:
    static T s_default;
    int unk0;
    T* first;
    T* last;
    T* end;
    __forceinline unsigned size() const { return first == 0 ? 0 : unsigned(last-first); }
    __forceinline T& ElementAt(unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); return first[i]; }
    __forceinline T& operator[](unsigned i) { if (first != 0) { if (i < size()) return ElementAt(i); } return s_default; }
};
}

namespace ECBase {
class ECString {
public:
    std::wstring text;
    int Find(const wchar_t* text, unsigned pos);
    bool operator==(const wchar_t* text);
    bool operator==(const ECString& other);
};
}

class SoundEventInstance {
public:
    bool Pause();
    bool Resume();
    bool GetCategoryName(void* outWstring);
};

namespace EclipsePrivate {
class CContentRenderer {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual bool SetCategoryPaused(ECBase::ECString* categoryName, bool paused);
};
}

class SoundManager {
public:
    char pad0[0x90];
    EclipsePrivate::CContentRenderer* renderer;
    char pad1[0xA8 - 0x94];
    std::vector<SoundEventInstance*> liveInstances;

    bool SetCategoryPaused(ECBase::ECString* categoryName, bool paused);
};

// FUNCTION: 0x005B7540
bool SoundManager::SetCategoryPaused(ECBase::ECString* categoryName, bool paused)
{
    bool bVar1;
    
    if (renderer) {
        ECBase::ECString* cat = (ECBase::ECString*)categoryName;
        int iVar2 = cat->Find(L"VO", 0);
        bVar1 = cat->operator==(L"ambient");
        if (!bVar1) {
            bVar1 = cat->operator==(L"vfxamb_combat");
        }
        if (bVar1 || !iVar2) {
            SoundEventInstance** ppSVar3 = liveInstances.first;
            unsigned uVar4;
            if (!ppSVar3) {
                uVar4 = 0;
            } else {
                uVar4 = ((int)liveInstances.last - (int)ppSVar3) >> 2;
            }
            unsigned uVar5 = 0;
            if (uVar4 > 0) {
                do {
                    SoundEventInstance* this_00 = liveInstances[uVar5];
                    if (this_00 != 0) {
                        ECBase::ECString local_2c;
                        ECBase::ECString* lc = (ECBase::ECString*)&local_2c;
                        this_00->GetCategoryName(&local_2c);
                        if (lc->operator==(**(ECBase::ECString* volatile*)&categoryName)) {
                            if (paused) {
                                this_00->Pause();
                            } else {
                                this_00->Resume();
                            }
                        }
                    }
                    ++uVar5;
                } while (uVar5 < uVar4);
            }
        }
        bVar1 = renderer->SetCategoryPaused(categoryName, paused);
    } else {
        bVar1 = false;
    }
    return bVar1;
}




