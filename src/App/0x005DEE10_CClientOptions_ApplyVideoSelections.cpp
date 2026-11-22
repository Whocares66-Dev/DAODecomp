#include "SmartData/IAttribute.h"
namespace SmartData {
struct NoMemberLookup {};
struct ObserverNotification { virtual void NotifyObservers(); int unk4; };
template<class T> struct InternalStorage { T value; };
template<class T, class Lookup=NoMemberLookup, template<class> class Storage=InternalStorage, class Notification=ObserverNotification>
struct Attribute : IAttribute, Notification, Storage<T> {
 virtual void* FindMember(unsigned int token);
 virtual int HasMember(unsigned int id);
 virtual void AddMember(unsigned int key, void* value);
 virtual void RemoveMember(unsigned int key);
 virtual unsigned char SetMemberName(void* name, unsigned int key);
 virtual unsigned int GetMemberId(void* name);
 virtual void* GetMemberName(unsigned int key);
 virtual void vf20();
 virtual void NotifyObservers();
 virtual void SetFromText(void* text);
 virtual void* GetTextInto(void* outText);
 virtual void* GetText(void* out);
 virtual double GetNumber();
 virtual int* GetTypeTag();
 virtual bool SetFromAttribute(void* other);
 virtual void Set(T value);
 int Get();
 bool GetBool();
 T* GetStorage();
 __forceinline Attribute& operator=(const Attribute& source) {
  Storage<T>::operator=(source);
  Notification::operator=(source);
  return *this;
 }
};
}
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace ECBase {
template<class T> struct ECDynArray {
 int unk0; T* begin; T* end; int capacity;
 static T s_default;
 __forceinline unsigned size() const { return begin == 0 ? 0 : (unsigned)(end-begin); }
 __forceinline T& checked(unsigned i) { if (i >= size()) _invalid_parameter_noinfo(); return begin[i]; }
 __forceinline T* at(unsigned i, T* def) { if (begin == 0 || i >= size()) return def; return &checked(i); }
};
}
namespace Renderer { void __cdecl SetMultisampleRequest(int level); }
extern std::pair<int,int> DAT_00C32AB4;

extern bool g_useVSync;

class CClientOptions {
public:
    char pad0[0x420];
    SmartData::Attribute<int> width;
    SmartData::Attribute<int> height;
    SmartData::Attribute<int> refreshRate;
    SmartData::Attribute<bool> useVSync;
    char pad460[0x4d0 - 0x460];
    SmartData::Attribute<int> multisample;
    SmartData::Attribute<int> anisotropicFilteringLevel;
    char pad4F0[0x894 - 0x4f0];
    ECBase::ECDynArray<std::pair<int,int> > resolutions;
    char pad8A4[0x8c0 - 0x8a4];
    SmartData::Attribute<int> a8C0;
    ECBase::ECDynArray<int> refreshRates;
    SmartData::Attribute<int> refreshRateIndex;
    SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<int> > > multisampleLevels;
    SmartData::Attribute<int> a90C;
    ECBase::ECDynArray<int> anisotropicLevels;
    SmartData::Attribute<int> anisotropicIndex;
    void ApplyVideoSelections();
};

// FUNCTION: 0x005DEE10
void CClientOptions::ApplyVideoSelections()
{
    register unsigned i;
    if (a8C0.Get() >= 0) {
        int n = resolutions.begin == 0 ? 0 : (resolutions.end - resolutions.begin);
        if (a8C0.Get() < n) {
            width.Set((&resolutions)->at(a8C0.Get(), &DAT_00C32AB4)->first);
            height.Set((&resolutions)->at(a8C0.Get(), &DAT_00C32AB4)->second);
        }
    }
    if (refreshRateIndex.Get() >= 0) {
        int n = refreshRates.begin == 0 ? 0 : (refreshRates.end - refreshRates.begin);
        if (refreshRateIndex.Get() < n) {
            i = refreshRateIndex.Get();
            int* e;
            e = (&refreshRates)->at(i, &ECBase::ECDynArray<int>::s_default);
            refreshRate.Set(*e);
        }
    }
    if (a90C.Get() >= 0) {
        ECBase::ECDynArray<SmartData::Attribute<int> >* arr = multisampleLevels.GetStorage();
        int n = arr->begin == 0 ? 0 : (arr->end - arr->begin);
        if (a90C.Get() < n) {
            i = a90C.Get();
            SmartData::Attribute<int>* e = arr->at(i, &ECBase::ECDynArray<SmartData::Attribute<int> >::s_default);
            multisample = *e;
            Renderer::SetMultisampleRequest(multisample.Get());
        }
    }
    if (anisotropicIndex.Get() >= 0) {
        int n = anisotropicLevels.begin == 0 ? 0 : (anisotropicLevels.end - anisotropicLevels.begin);
        if (anisotropicIndex.Get() < n) {
            i = anisotropicIndex.Get();
            int* e;
            e = (&anisotropicLevels)->at(i, &ECBase::ECDynArray<int>::s_default);
            anisotropicFilteringLevel.Set(*e);
        }
    }
    g_useVSync = useVSync.GetBool();
}
