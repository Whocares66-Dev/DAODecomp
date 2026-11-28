#include "Multithreading/SynchSafePointer.h"
namespace std
{
struct wstring
{
    wchar_t data[8];
    unsigned unk;
    unsigned size, cap;
    wstring();
    wstring(const wchar_t *);
    ~wstring();
    wstring &operator=(const wstring &);
};
template <class T> struct vector
{
    int data[4];
    vector(unsigned);
    ~vector();
};
} // namespace std
struct TintBlock
{
    std::wstring name;
    int data[40];
    TintBlock();
    TintBlock(const TintBlock &);
    void *operator=(const void *);
};
namespace ECBase
{
struct ECString : std::wstring
{
    __forceinline ECString(const wchar_t *s) : std::wstring(s)
    {
    }
};
template <class T> struct ECDynArray
{
    int data[4];
    ECDynArray(unsigned);
    ~ECDynArray();
};
} // namespace ECBase
namespace Multithreading
{
}
class AnimModelLods
{
  public:
    int unk0;
    class AnimModelBase *currentModel;
};

class AnimBase
{
  public:
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void SetHeraldryMap(int, const std::wstring &);
    virtual bool SetTintMask(std::wstring *, std::wstring *);
    virtual void ApplyMaterialOverrides(ECBase::ECDynArray<TintBlock> *);
    virtual bool AddModelByName(std::wstring *, TintBlock *);
    char pad[0x18 - 4];
    struct Lod
    {
        int unk;
        class AnimModelBase *currentModel;
    } *modelLods;
    char pad2[0x150 - 0x1c];
    int ownerLodLevel;
};
class AnimModelBase
{
  public:
    virtual void vf00();
    virtual void vf04();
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
    virtual void vfA0();
    virtual void vfA4();
    virtual void vfA8();
    virtual void vfAC();
    virtual void vfB0();
    virtual void vfB4();
    virtual void vfB8();
    virtual void vfBC();
    virtual void vfC0();
    virtual void SetLodLevel(Multithreading::SynchSafePointer<int> *, unsigned);
};
class CAppearance
{
  public:
    char pad[0x6c];
    TintBlock tintBlock;
    unsigned char field0x128;
    unsigned GetModelKind(unsigned char);
    bool LoadBodyTint(void *);
    bool LoadSkinTint(void *);
    bool LoadEyeTint(void *);
    bool LoadHairTint(void *);
    bool LoadTattooTint(void *);
    std::wstring GetBodyTintMaskFile();
    std::wstring GetTattooMaskFile();
    void *GetHeadMorph(bool);
    std::wstring PartModelName(unsigned char, int, bool);
    bool HeadPartName(std::wstring *, unsigned char);
    bool BodyModels(std::vector<std::wstring> *, ECBase::ECDynArray<TintBlock> *);
    void ApplySkinTintToParts(TintBlock, ECBase::ECDynArray<TintBlock> *);
    static bool __cdecl ApplyModelScale(void *, void *);
    static void __cdecl UpdateHeadPartVisibility(void *, void *);
    static bool __cdecl SetupHeadParts(void *, AnimBase *);
};
class CCCreature
{
  public:
    static void __cdecl ApplyHeadMorph(void *, void *);
};
// FUNCTION: 0x006BFCD0
bool __cdecl CAppearance::SetupHeadParts(void *appearance, AnimBase *sink)
{
    CAppearance *a = (CAppearance *)appearance;
    // Preserve the byte-sized flag inside its stack argument word.
    union {
        unsigned word;
        bool value;
    } high;
    unsigned kind = a->GetModelKind(0);

    TintBlock body;
    a->LoadBodyTint(&body);
    a->LoadSkinTint(&body);
    TintBlock eye;
    TintBlock hair;
    a->LoadEyeTint(&eye);
    a->LoadHairTint(&hair);
    ECBase::ECDynArray<TintBlock> parts(0);
    std::wstring mesh(L"mesh1");

    switch (kind)
    {
    case 1:
    case 2: {
        sink->ApplyMaterialOverrides(&parts);
        sink->SetHeraldryMap(0, ECBase::ECString(L""));
        std::wstring mask = a->GetBodyTintMaskFile();
        if (!sink->SetTintMask(&mesh, &mask) || !sink->AddModelByName(&mesh, &body))
            return false;
        break;
    }
    case 4: {
        sink->ApplyMaterialOverrides(&parts);
        sink->SetHeraldryMap(0, ECBase::ECString(L""));
        std::wstring mask = a->GetBodyTintMaskFile();
        if (mask.size > 0)
        {
            sink->SetTintMask(&mesh, &mask);
            sink->AddModelByName(&mesh, &body);
        }
        Multithreading::SynchSafePointer<int> morph(a->GetHeadMorph(true));
        if (!morph.target)
        {
            std::wstring part = a->PartModelName(255, 0, true);
            a->HeadPartName(&part, 0);
            mask = a->GetTattooMaskFile();
            if (mask.size > 0)
            {
                TintBlock tattoo;
                a->LoadTattooTint(&tattoo);
                sink->SetTintMask(&part, &mask);
                sink->AddModelByName(&part, &tattoo);
            }
            a->HeadPartName(&part, 1);
            sink->AddModelByName(&part, &eye);
            a->tintBlock.operator=(&eye);
            a->field0x128 = 1;
            a->HeadPartName(&part, 2);
            sink->AddModelByName(&part, &hair);
            a->HeadPartName(&part, 3);
            sink->AddModelByName(&part, &hair);
            a->HeadPartName(&part, 5);
            sink->AddModelByName(&part, &hair);
        }
        else
        {
            high.value = sink->ownerLodLevel > 1;
            sink->modelLods->currentModel->SetLodLevel(&morph, high.word);
            CCCreature::ApplyHeadMorph(a, sink);
        }
        break;
    }
    case 8: {
        std::vector<std::wstring> names(0);
        a->BodyModels(&names, &parts);
        a->ApplySkinTintToParts(body, &parts);
        sink->ApplyMaterialOverrides(&parts);
        sink->SetHeraldryMap(0, ECBase::ECString(L""));
        Multithreading::SynchSafePointer<int> morph(a->GetHeadMorph(true));
        if (!morph.target)
        {
            std::wstring part;
            a->HeadPartName(&part, 0);
            sink->AddModelByName(&part, &body);
            a->HeadPartName(&part, 1);
            sink->AddModelByName(&part, &eye);
            a->tintBlock.operator=(&eye);
            a->field0x128 = 1;
            a->HeadPartName(&part, 2);
            sink->AddModelByName(&part, &hair);
            a->HeadPartName(&part, 3);
            sink->AddModelByName(&part, &hair);
            a->HeadPartName(&part, 5);
            sink->AddModelByName(&part, &hair);
        }
        else
        {
            high.value = sink->ownerLodLevel > 1;
            sink->modelLods->currentModel->SetLodLevel(&morph, high.word);
            CCCreature::ApplyHeadMorph(a, sink);
        }
        break;
    }
    default:
        return false;
    }
    ApplyModelScale(a, sink);
    UpdateHeadPartVisibility(a, sink);
    return true;
}
