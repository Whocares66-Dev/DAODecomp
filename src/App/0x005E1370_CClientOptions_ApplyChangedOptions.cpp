// Applies changed client settings to live game objects, rendering, audio and
// online services. The function continues past the 877-byte Ghidra extent: its
// complete body is 8547 bytes.
#include "ECBase/ECString.h"
#include <vector>
#define _HASH_MAP_
#include "SmartData/IAttribute.h"
namespace ECBase {
template <class T> class vector {
public:
  int unk0;
  T *first;
  T *last;
  T *end;
  explicit vector(unsigned);
  void _Tidy() throw();
  ~vector() { ((vector<void *> *)this)->_Tidy(); }
  static T s_default;
  __forceinline unsigned size() const { return unsigned(last - first); }
  __forceinline T &checked(unsigned i) {
    if (!(i < size()))
      _invalid_parameter_noinfo();
    return first[i];
  }
  __forceinline T &operator[](unsigned i) {
    return i < size() ? checked(i) : s_default;
  }
};
template <class T> class ECHashParams;
template <class K, class V, class H> class ECHashMap;
template <class T> class ECDynArray : public std::vector<T> {
public:
  T *At(unsigned);
};
} // namespace ECBase
namespace Core {
template <class T> class Vector : public ECBase::vector<T> {
public:
  __forceinline Vector(unsigned n) : ECBase::vector<T>(n) {}
  __forceinline unsigned size() const {
    return first == 0 ? 0 : ECBase::vector<T>::size();
  }
  __forceinline T *At(unsigned i) {
    if (i < size())
      return &checked(i);
    return &ECBase::vector<T>::s_default;
  }
};
} // namespace Core
// Raw output storage avoids constructing a string before GetText constructs it.
class OptionText {
  int data[7];
  void __thiscall FUN_004C4140(const char *);

public:
  __forceinline OptionText(const char *s) { FUN_004C4140(s); }
  __forceinline OptionText(SmartData::IAttribute *a,
                           ECBase::ECString *&result) {
    result = (ECBase::ECString *)a->GetText(this);
  }
  __forceinline ~OptionText() { ((ECBase::ECString *)this)->~ECString(); }
  __forceinline operator const ECBase::ECString &() const {
    return *(const ECBase::ECString *)this;
  }
  __forceinline bool CompareText(const OptionText &,
                                 ECBase::ECString *const &self,
                                 ECBase::ECString *const &other) {
    return *self != other;
  }
};
namespace SmartData {
class NamedMemberLookup;
class InternalStorage;
class ObserverNotification;
template <class T, class Lookup, class Storage, class Notify>
class Attribute : public IAttribute {
public:
  IAttribute *GetMember(unsigned);
};
template <>
class Attribute<int, NamedMemberLookup, InternalStorage, ObserverNotification> {
public:
  int data[4];
  int Get();
};
template <>
class Attribute<bool, NamedMemberLookup, InternalStorage,
                ObserverNotification> {
public:
  int data[4];
  bool Get();
};
typedef Attribute<int, NamedMemberLookup, InternalStorage, ObserverNotification>
    IntAttribute;
typedef Attribute<bool, NamedMemberLookup, InternalStorage,
                  ObserverNotification>
    BoolAttribute;
typedef Attribute<
    ECBase::ECHashMap<unsigned, IAttribute *, ECBase::ECHashParams<unsigned> >,
    NamedMemberLookup, InternalStorage, ObserverNotification>
    ObjectAttribute;
class SmartObject {
public:
  int pad0[7];
};
} // namespace SmartData
class CClientOptions;
class WorldDatabase {
public:
  static WorldDatabase *Get();
  bool GetObjectIds(std::vector<unsigned> *);
};
class ScriptBackend;
class CCCreature {
public:
  char pad0[0x7b0];
  ScriptBackend *appearance;
  bool ApplyGoreLevel(ScriptBackend *);
};
class CCObject {
public:
  virtual void vf0();
  virtual void vf4();
  virtual void vf8();
  virtual void vfC();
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
  virtual void vfC4();
  virtual void vfC8();
  virtual void vfCC();
  virtual void vfD0();
  virtual void vfD4();
  virtual void vfD8();
  virtual void vfDC();
  virtual void vfE0();
  virtual void vfE4();
  virtual void vfE8();
  virtual void vfEC();
  virtual void vfF0();
  virtual void vfF4();
  virtual void vfF8();
  virtual void vfFC();
  virtual void vf100();
  virtual void vf104();
  virtual void vf108();
  virtual void vf10C();
  virtual void vf110();
  virtual void vf114();
  virtual void vf118();
  virtual void vf11C();
  virtual void vf120();
  virtual void vf124();
  virtual void vf128();
  virtual void vf12C();
  virtual void vf130();
  virtual void vf134();
  virtual void vf138();
  virtual void vf13C();
  virtual void vf140();
  virtual void vf144();
  virtual void vf148();
  virtual void vf14C();
  virtual void vf150();
  virtual void vf154();
  virtual void vf158();
  virtual void vf15C();
  virtual void vf160();
  virtual void vf164();
  virtual void vf168();
  virtual void vf16C();
  virtual void vf170();
  virtual void vf174();
  virtual void vf178();
  virtual void vf17C();
  virtual void vf180();
  virtual void vf184();
  virtual void vf188();
  virtual void UpdatePlotMarker();
};
class Journal {
public:
  void RebuildPlotGivers();
  void RebuildPlotDestinations();
};
class CClientExoApp {
public:
  CCCreature *GetCreatureById(unsigned);
  CCObject *GetObjectById(unsigned);
  Journal *GetJournal();
};
extern CClientExoApp *g_clientExoApp;
class CClientOptions {
public:
  char pad0[0x250];
  SmartData::BoolAttribute enableOnline;
  char pad260[0x410 - 0x260];
  SmartData::BoolAttribute windowed;
  SmartData::IntAttribute width, height;
  char pad440[0x4a0 - 0x440];
  SmartData::IntAttribute textureQuality;
  SmartData::BoolAttribute shadows, frameEffects;
  char pad4D0[0x4f0 - 0x4d0];
  SmartData::IntAttribute graphicsDetail;
  char pad500[0x56c - 0x500];
  Core::Vector<SmartData::SmartObject *> tabs;
  void ApplyChangedOptions();
  void ApplyAudioOptions();
};
extern CClientOptions *g_ClientOptionsSaved;
namespace Renderer {
namespace ShadowMaps {
void __cdecl SetEnabled(unsigned char);
}
} // namespace Renderer
void __cdecl SetGraphicsDetailLevel(int);
void __cdecl SetTextureQuality(int);
extern unsigned char g_frameEffectsEnabled;
class OnlineFeatures {
public:
  void ApplyOnlineOptions();
};
class EclipseGame {
public:
  static EclipseGame *Get();
  OnlineFeatures *GetOnlineFeatures();
  void SetDisplayMode(int, int, bool);
};
namespace Eclipse {
class IGraphicsInternal {
public:
  virtual void vf0();
  virtual void vf4();
  virtual void vf8();
  virtual void vfC();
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
  virtual void vfC4();
  virtual void vfC8();
  virtual void vfCC();
  virtual void vfD0();
  virtual void vfD4();
  virtual void vfD8();
  virtual void vfDC();
  virtual void ResetDevice();
};
} // namespace Eclipse
extern Eclipse::IGraphicsInternal *g_graphics;
class ECLog;
namespace EngineServices {
int Get();
ECLog *GetLog();
} // namespace EngineServices
class ECLog {
public:
  static void __cdecl Log(ECLog *, const wchar_t *, int, unsigned short,
                          const wchar_t *, ...);
};
bool __cdecl ReturnFalse();

__forceinline SmartData::IAttribute *
FindOption(Core::Vector<SmartData::SmartObject *> *groups, unsigned tab,
           const ECBase::ECString &name) {
  SmartData::ObjectAttribute *a =
      (SmartData::ObjectAttribute *)((char *)*groups->At(tab) + 0x1c);
  return a->GetMember(a->GetMemberId((void *)&name));
}
__forceinline void FindOptions(Core::Vector<SmartData::SmartObject *> *groups,
                               unsigned tab, const ECBase::ECString &name,
                               const ECBase::ECString &savedName,
                               SmartData::IAttribute *&oldAttr,
                               SmartData::IAttribute *&attr) {
  oldAttr = FindOption(&g_ClientOptionsSaved->tabs, tab, savedName);
  attr = FindOption(groups, tab, name);
}
// Keep all four string temporaries alive until the surrounding full expression
// ends.
#define CHANGED(tab, key)                                                      \
  (FindOptions(groups, tab, OptionText(key), OptionText(key), oldAttr, attr),  \
   OptionText(attr, newText)                                                   \
       .CompareText(OptionText(oldAttr, oldText), newText, oldText))
__forceinline SmartData::IAttribute *
FindOptionThis(CClientOptions *o, unsigned tab, const ECBase::ECString &name) {
  SmartData::ObjectAttribute *a =
      (SmartData::ObjectAttribute *)((char *)*o->tabs.At(tab) + 0x1c);
  return a->GetMember(a->GetMemberId((void *)&name));
}
__forceinline void FindOptionsThis(CClientOptions *o, unsigned tab,
                                   const ECBase::ECString &name,
                                   const ECBase::ECString &savedName,
                                   SmartData::IAttribute *&oldAttr,
                                   SmartData::IAttribute *&attr) {
  oldAttr = FindOptionThis(g_ClientOptionsSaved, tab, savedName);
  attr = FindOptionThis(o, tab, name);
}
#define CHANGED_THIS(tab, key)                                                 \
  (FindOptionsThis(this, tab, OptionText(key), OptionText(key), oldAttr,       \
                   attr),                                                      \
   OptionText(attr, newText)                                                   \
       .CompareText(OptionText(oldAttr, oldText), newText, oldText))
__forceinline void
InitOptions(CClientOptions *o, unsigned tab, const ECBase::ECString &name,
            const ECBase::ECString &savedName, SmartData::IAttribute *&oldAttr,
            SmartData::IAttribute *&attr,
            Core::Vector<SmartData::SmartObject *> *&groups) {
  oldAttr = FindOption(&g_ClientOptionsSaved->tabs, tab, savedName);
  groups = &o->tabs;
  attr = FindOption(groups, tab, name);
}
#define CHANGED_INIT(tab, key)                                                 \
  (InitOptions(this, tab, OptionText(key), OptionText(key), oldAttr, attr,     \
               groups),                                                        \
   OptionText(attr, newText)                                                   \
       .CompareText(OptionText(oldAttr, oldText), newText, oldText))
__forceinline SmartData::IAttribute *
FindOptionExternal(Core::Vector<SmartData::SmartObject *> *groups, unsigned tab,
                   const ECBase::ECString &name) {
  SmartData::ObjectAttribute *a =
      (SmartData::ObjectAttribute
           *)((char *)*((ECBase::ECDynArray<SmartData::SmartObject *> *)groups)
                  ->At(tab) +
              0x1c);
  return a->GetMember(a->GetMemberId((void *)&name));
}
__forceinline SmartData::IAttribute *
FindSavedOptionExternal(CClientOptions *o, unsigned tab,
                        const ECBase::ECString &name) {
  SmartData::ObjectAttribute *a =
      (SmartData::ObjectAttribute
           *)((char *)*(
                  (ECBase::ECDynArray<SmartData::SmartObject *> *)&o->tabs)
                  ->At(tab) +
              0x1c);
  return a->GetMember(a->GetMemberId((void *)&name));
}
__forceinline void FindOptionsExternal(
    Core::Vector<SmartData::SmartObject *> *groups, unsigned tab,
    const ECBase::ECString &name, const ECBase::ECString &savedName,
    SmartData::IAttribute *&oldAttr, SmartData::IAttribute *&attr) {
  oldAttr = FindSavedOptionExternal(g_ClientOptionsSaved, tab, savedName);
  attr = FindOptionExternal(groups, tab, name);
}
#define CHANGED_EXT(tab, key)                                                  \
  (FindOptionsExternal(groups, tab, OptionText(key), OptionText(key), oldAttr, \
                       attr),                                                  \
   OptionText(attr, newText)                                                   \
       .CompareText(OptionText(oldAttr, oldText), newText, oldText))
// FUNCTION: 0x005E1370
void CClientOptions::ApplyChangedOptions() {
  SmartData::IAttribute *oldAttr;
  SmartData::IAttribute *attr;
  ECBase::ECString *oldText;
  ECBase::ECString *newText;

  if (WorldDatabase::Get()) {
    Core::Vector<unsigned> ids(0);
    WorldDatabase::Get()->GetObjectIds((std::vector<unsigned> *)&ids);
    if (CHANGED_THIS(0, "ShowGore")) {
      for (unsigned i = 0; i < ids.size(); ++i) {
        CCCreature *c = g_clientExoApp->GetCreatureById(ids[i]);
        if (c)
          c->ApplyGoreLevel(c->appearance);
      }
    }
    if (CHANGED_THIS(0, "PlotAssist")) {
      for (unsigned i = 0; i < ids.size(); ++i) {
        CCObject *o = g_clientExoApp->GetObjectById(ids[i]);
        if (o)
          o->UpdatePlotMarker();
      }
      if (g_clientExoApp->GetJournal()) {
        g_clientExoApp->GetJournal()->RebuildPlotGivers();
        g_clientExoApp->GetJournal()->RebuildPlotDestinations();
      }
    }
  }
  Core::Vector<SmartData::SmartObject *> *groups;
  if (CHANGED_INIT(4, "EnableShadows"))
    Renderer::ShadowMaps::SetEnabled(shadows.Get());
  if (CHANGED(4, "EnableFrameBufferEffects"))
    g_frameEffectsEnabled = frameEffects.Get();
  if (CHANGED(4, "GraphicsDetailLevel"))
    SetGraphicsDetailLevel(graphicsDetail.Get());
  if (CHANGED(4, "TexturePack"))
    SetTextureQuality(textureQuality.Get());
  ApplyAudioOptions();
  if (CHANGED(4, "ResolutionWidth") || CHANGED(4, "ResolutionHeight") ||
      CHANGED(4, "FullScreen")) {
    EclipseGame::Get()->SetDisplayMode(width.Get(), height.Get(),
                                       !windowed.Get());
  } else if (CHANGED(4, "AntialiasingLevel") || CHANGED(4, "UseVSync")) {
    g_graphics->ResetDevice();
  }
  if (CHANGED(1, "EnableOnlineFeatures") ||
      CHANGED(1, "EnableOnlineAutoLogin") ||
      CHANGED(1, "EnableOnlineTelemetry") || CHANGED(1, "EnableOnlineStats") ||
      CHANGED(1, "AutoDownloadOffers") || CHANGED(1, "InstallPromptInGame") ||
      CHANGED_EXT(1, "AutoDownloadOldEntitlements")) {
    EclipseGame::Get()->GetOnlineFeatures()->ApplyOnlineOptions();
  }
  if (CHANGED(1, "EnableOnlineFeatures")) {
    if (enableOnline.Get()) {
      if (!ReturnFalse() && EngineServices::Get())
        ECLog::Log(EngineServices::GetLog(), L".\\coptions.cpp", 0x470, 0x2e,
                   L"EnableOnlineFeatures enabled.");
    } else {
      if (!ReturnFalse() && EngineServices::Get())
        ECLog::Log(EngineServices::GetLog(), L".\\coptions.cpp", 0x474, 0x2e,
                   L"EnableOnlineFeatures disabled.");
    }
  }
}
