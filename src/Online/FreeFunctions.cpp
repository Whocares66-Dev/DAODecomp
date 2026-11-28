namespace Online
{

// FUNCTION: 0x00474710
unsigned int __stdcall MapTelemetryCategory(unsigned int code)
{
    switch (code)
    {
    case 0x47414d45:
        return 0x474d4f52;
    case 0x43484152:
        return 0x434d4f52;
    case 0x45555453:
        return 0x454d4f52;
    case 0x48445752:
        return 0x484d4f52;
    case 0x4f4e474d:
        return 0x4f4d4f52;
    default:
        return 0x554d4f52;
    }
}

} // namespace Online

// From src/Online/0x00474560_ATL_AtlThrowImpl.cpp
// best attempt, score 4 (0 = match), Claude Haiku: Score 4: 0 of the first 23
// bytes differ; the only difference is an extra int3 at +0x17 (our function is
// 24 bytes, original 23). Body is 'throw hr;' with int param (int gives _TI1H,
// long gives _TI1J, so int is right). Tried: explicit
// _CxxThrowException(&hr,&DAT_00B96CD4) (register eax/ecx differs),
// __declspec(noreturn) on the function and on the callee, long param, inline
// __stdcall (dropped: no call site), a following dummy function (int3 stays).
// Suspect the int3 is MSVC's unreachable filler after the throw that the
// original build omitted; the source shape that avoids it is unknown. Candidate
// for 0x00474560 ATL::AtlThrowImpl. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the
// function.

void __stdcall _CxxThrowException(void *pExceptionObject, void *pThrowInfo);
extern char DAT_00B96CD4;

namespace ATL
{

// FUNCTION: 0x00474560
void __cdecl AtlThrowImpl(int hr)
{
    throw hr;
}

} // namespace ATL

// From src/Online/0x004AC0A0_PRCInstalledContent_PRCInstalledContent.cpp
// best attempt, score 4 (0 = match), matched before an upstream rename: only
// names need updating Standalone headers publish alternate base declarations;
// keep them separate from the complete hierarchy supplied by MessageObserver.h.
#include "Messages/Observer.h"        // verified class header (tools/adopt.py)
#include "Messages/MessageReceiver.h" // verified class header (tools/adopt.py)
#include "Messages/MessageObserver.h" // verified class header (tools/adopt.py)
namespace ECBase
{
class ECString;
template <class T> class ECDynArray;
template <class T> class ECHashParams;
template <class K, class V, class P> class ECHashMap;
} // namespace ECBase

namespace SmartData
{
class NoMemberLookup;
class InternalStorage;
class ObserverNotification;
class NamedMemberLookup;
class IAttribute;

template <class T, class A, class B, class C> class Attribute
{
  public:
    ~Attribute();
    int pad[4];
};
} // namespace SmartData

namespace SmartData
{
template <>
class Attribute<ECBase::ECHashMap<unsigned int, IAttribute *, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup,
                InternalStorage, ObserverNotification>
{
  public:
    virtual void *FindMember();
    virtual ~Attribute();
};

class AttrBase2
{
  public:
    virtual ~AttrBase2();
};

class SmartObject : public Messages::MessageObserver,
                    public Attribute<ECBase::ECHashMap<unsigned int, IAttribute *, ECBase::ECHashParams<unsigned int> >,
                                     NamedMemberLookup, InternalStorage, ObserverNotification>,
                    public AttrBase2
{
  public:
    virtual Messages::ClassInfo *GetClassInfo();
    virtual Messages::MessageObserver *Clone();
    virtual int RegisterClass();
    virtual ~SmartObject();
    virtual void *GetOwner();
};
} // namespace SmartData

class PRCContent : public SmartData::SmartObject
{
  public:
    virtual ~PRCContent();
    char pad0[0x58 - 0x24];
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>
        a58;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>
        a68;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>
        a78;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>
        a88;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>
        a98;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        aA8;
};

class PRCInstalledContent : public PRCContent
{
  public:
    virtual ~PRCInstalledContent();
    char pad1[0xD0 - 0xB8];
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        aD0;
    char pad2[0xF8 - 0xE0];
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        aF8;
    char pad3[0x120 - 0x108];
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>
        a120;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>
        a130;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>
        a140;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>
        a150;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        a160;
    char pad4[0x188 - 0x170];
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        a188;
    char pad5[0x1B0 - 0x198];
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        a1B0;
    char pad6[0x1D8 - 0x1C0];
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        a1D8;
    char pad7[0x200 - 0x1E8];
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        a200;
    char pad8[0x228 - 0x210];
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        a228;
    char pad9[0x250 - 0x238];
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        a250;
    char padA[0x278 - 0x260];
    SmartData::Attribute<ECBase::ECDynArray<int>, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        a278;
    char padB[0x294 - 0x288];
    SmartData::Attribute<ECBase::ECDynArray<ECBase::ECString>, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        a294;
    char padC[0x2B0 - 0x2A4];
    SmartData::Attribute<ECBase::ECDynArray<ECBase::ECString>, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        a2B0;
    char padD[0x2CC - 0x2C0];
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>
        a2CC;
};

// FUNCTION: 0x004AC0A0
PRCInstalledContent::~PRCInstalledContent()
{
}

// From src/Online/0x0047A700_OnlineFeatures_GetAchievement.cpp
// Candidate for 0x0047A700 OnlineFeatures::GetAchievement.

namespace ECBase
{
template <class T> class ECDynArray
{
  public:
    void *At(unsigned int index);
    unsigned int Size() const
    {
        return first == 0 ? 0 : (unsigned int)(last - first);
    }
    int unk0;
    T *first;
    T *last;
};
} // namespace ECBase

class OnlineFeatures
{
  public:
    class Achievement
    {
      public:
        Achievement();
        Achievement(const Achievement &src);
        ~Achievement();
        char pad[0x124];
    };
    void *GetAchievement(void *out, int index);

  private:
    char pad0[0x6ef0];
    ECBase::ECDynArray<Achievement> achievements;
};

// FUNCTION: 0x0047A700
void *OnlineFeatures::GetAchievement(void *out, int index)
{
    volatile int dead = 0;
    if (index >= 0)
    {
        if (index < (int)achievements.Size())
        {
            void *src = achievements.At(index);
            ((Achievement *)out)->Achievement::Achievement(*(Achievement *)src);
            return out;
        }
    }
    Achievement tmp;
    ((Achievement *)out)->Achievement::Achievement(*(Achievement *)&tmp);
    return out;
}
