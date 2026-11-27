#include "PlotGroup.h"
#include "Messages/Observer.h" // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"   // verified class header (tools/adopt.py)
#undef GetClassInfo
#undef RegisterClass
#include "SmartData/IAttribute.h"     // verified class header (tools/adopt.py)
#include "Messages/MessageObserver.h" // verified class header (tools/adopt.py)
#include "Messages/MessageReceiver.h" // verified class header (tools/adopt.py)
#include "Messages/Observable.h"      // verified class header (tools/adopt.py)
#include "ECBase/ECHashMap.h"
#include "ECBase/ECHashParams.h"
#include "SmartData/Attribute.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/NamedMemberLookup.h"
#include "SmartData/NoMemberLookup.h"
#include "SmartData/ObserverNotification.h"
#include "SmartData/SmartObject.h"
#include "TlkString.h"

extern unsigned short g_plotGroupLastId;

class PlotMemberName {
  unsigned int storage[sizeof(ECBase::ECString) / sizeof(unsigned int)];
  PlotMemberName(const PlotMemberName &);
  PlotMemberName &operator=(const PlotMemberName &);

public:
  __forceinline ECBase::ECString &get() {
    return *reinterpret_cast<ECBase::ECString *>(storage);
  }
  __forceinline PlotMemberName(const wchar_t *text) {
    get().ECBase::ECString::ECString(text);
  }
  __forceinline ~PlotMemberName() { get().~ECString(); }
};

// From src/Game/0x006EB5C0_PlotGroup_AssignIdIfUnset.cpp
// FUNCTION: 0x006EB5C0
void PlotGroup::AssignIdIfUnset() {
  if (priority.Get() == 0xffff) {
    g_plotGroupLastId = g_plotGroupLastId + 1;
    priority.Set(g_plotGroupLastId);
  }
}

// From src/Game/0x006EC420_PlotGroup_PlotGroup.cpp
// FUNCTION: 0x006EC420
PlotGroup::PlotGroup(void *resRefIn, void *nameIn)
    : resRef(*(const ECBase::ECString *)resRefIn),
      name(*(const TlkString *)nameIn),
      expandedInCurrentQuests((*(bool *)&resRefIn = true, *(bool *)&resRefIn)),
      expandedInCompletedQuests(
          (*(bool *)&resRefIn = true, *(bool *)&resRefIn)),
      priority((resRefIn = (void *)0xffff, *(unsigned short *)&resRefIn)) {
  {
    PlotMemberName temporary(L"ResRef");
    ECBase::ECString &s = temporary.get();
    unsigned int &key = *(unsigned int *)&resRefIn;
    // Crc32Wide has a legacy void* declaration; it only reads the text.
    key = Crc32Wide(const_cast<wchar_t *>(s.c_str()), s.size());
    static_cast<SmartData::Attribute<
        ECBase::ECHashMap<unsigned int, SmartData::IAttribute *,
                          ECBase::ECHashParams<unsigned int> >,
        SmartData::NamedMemberLookup, SmartData::InternalStorage,
        SmartData::ObserverNotification> *>(this)
        ->AddMember(key, &resRef);
    static_cast<SmartData::Attribute<
        ECBase::ECHashMap<unsigned int, SmartData::IAttribute *,
                          ECBase::ECHashParams<unsigned int> >,
        SmartData::NamedMemberLookup, SmartData::InternalStorage,
        SmartData::ObserverNotification> *>(this)
        ->SetMemberName(&s, key);
  }
  {
    PlotMemberName temporary(L"Name");
    ECBase::ECString &s = temporary.get();
    unsigned int key = Crc32Wide(const_cast<wchar_t *>(s.c_str()), s.size());
    static_cast<SmartData::Attribute<
        ECBase::ECHashMap<unsigned int, SmartData::IAttribute *,
                          ECBase::ECHashParams<unsigned int> >,
        SmartData::NamedMemberLookup, SmartData::InternalStorage,
        SmartData::ObserverNotification> *>(this)
        ->AddMember(key, &name);
    static_cast<SmartData::Attribute<
        ECBase::ECHashMap<unsigned int, SmartData::IAttribute *,
                          ECBase::ECHashParams<unsigned int> >,
        SmartData::NamedMemberLookup, SmartData::InternalStorage,
        SmartData::ObserverNotification> *>(this)
        ->SetMemberName(&s, key);
  }
  {
    PlotMemberName temporary(L"ExpandedInCurrentQuests");
    ECBase::ECString &s = temporary.get();
    unsigned int key = Crc32Wide(const_cast<wchar_t *>(s.c_str()), s.size());
    static_cast<SmartData::Attribute<
        ECBase::ECHashMap<unsigned int, SmartData::IAttribute *,
                          ECBase::ECHashParams<unsigned int> >,
        SmartData::NamedMemberLookup, SmartData::InternalStorage,
        SmartData::ObserverNotification> *>(this)
        ->AddMember(key, &expandedInCurrentQuests);
    static_cast<SmartData::Attribute<
        ECBase::ECHashMap<unsigned int, SmartData::IAttribute *,
                          ECBase::ECHashParams<unsigned int> >,
        SmartData::NamedMemberLookup, SmartData::InternalStorage,
        SmartData::ObserverNotification> *>(this)
        ->SetMemberName(&s, key);
  }
  {
    PlotMemberName temporary(L"ExpandedInCompletedQuests");
    ECBase::ECString &s = temporary.get();
    unsigned int key = Crc32Wide(const_cast<wchar_t *>(s.c_str()), s.size());
    static_cast<SmartData::Attribute<
        ECBase::ECHashMap<unsigned int, SmartData::IAttribute *,
                          ECBase::ECHashParams<unsigned int> >,
        SmartData::NamedMemberLookup, SmartData::InternalStorage,
        SmartData::ObserverNotification> *>(this)
        ->AddMember(key, &expandedInCompletedQuests);
    static_cast<SmartData::Attribute<
        ECBase::ECHashMap<unsigned int, SmartData::IAttribute *,
                          ECBase::ECHashParams<unsigned int> >,
        SmartData::NamedMemberLookup, SmartData::InternalStorage,
        SmartData::ObserverNotification> *>(this)
        ->SetMemberName(&s, key);
  }
  {
    PlotMemberName temporary(L"Priority");
    ECBase::ECString &s = temporary.get();
    unsigned int key = Crc32Wide(const_cast<wchar_t *>(s.c_str()), s.size());
    static_cast<SmartData::Attribute<
        ECBase::ECHashMap<unsigned int, SmartData::IAttribute *,
                          ECBase::ECHashParams<unsigned int> >,
        SmartData::NamedMemberLookup, SmartData::InternalStorage,
        SmartData::ObserverNotification> *>(this)
        ->AddMember(key, &priority);
    static_cast<SmartData::Attribute<
        ECBase::ECHashMap<unsigned int, SmartData::IAttribute *,
                          ECBase::ECHashParams<unsigned int> >,
        SmartData::NamedMemberLookup, SmartData::InternalStorage,
        SmartData::ObserverNotification> *>(this)
        ->SetMemberName(&s, key);
  }
}

// From src/Game/0x006EC710_PlotGroup_PlotGroup.cpp
// FUNCTION: 0x006EC710 PlotGroup::~PlotGroup
void EmitPlotGroupDestructor(PlotGroup *object) {
  object->PlotGroup::~PlotGroup();
}
