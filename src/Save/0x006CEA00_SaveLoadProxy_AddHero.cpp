// The verified StructReader header omits wstring(const char*) and operator=.
// Keep its declarations here with those required string operations added.
// Verified StructReader header, with the missing std::wstring constructor and
// assignment declarations added.
#include <intrin.h>
#include <stddef.h>
#include <xmmintrin.h>
#include "Gff4/ImageView.h"    // verified class header (tools/adopt.py)
#include "Gff4/Field.h"        // verified class header (tools/adopt.py)
#include "Gff4/TemplateView.h" // verified class header (tools/adopt.py)

namespace std
{
struct wstring
{
    int pad[7];
    wstring(const wstring &other) throw();
    wstring(const char *text);
    wstring &operator=(const wstring &other);
    ~wstring();
};
} // namespace std
namespace LocalisedString
{
void *__cdecl ReadGFF4(void *out, const void *base, int offset);
}
double __cdecl GetDoubleAtOffset(char *base, int offset);

namespace Gff4
{

struct ListReader
{
    void *data;
    unsigned int offset;
};

__declspec(noinline) void *ReadStringPtrAt(void *base, int offset);
unsigned int ReadDwordAt(void *base, unsigned int offset);
void *__cdecl ReadWString(void *out, void *base, int fieldOffset);
__declspec(noinline) float ReadFloat(void *base, int fieldOffset);
unsigned char ReadByte(void *base, int fieldOffset);
void *__cdecl CopyFloatVector4At(void *out, void *data, int offset);
void CopyFloatVector3(float *dst, const void *base, int offset);
void *__cdecl ReadFloatVector4At(void *out, void *data, int offset);
void *__cdecl ReadMatrix4At(void *out, unsigned char *base, int offset);
void *__cdecl ReadVector4At(void *out, unsigned char *base, int offset);

class StructReader
{
  public:
    ImageView *image;
    unsigned int imageSize;
    unsigned int typeIndex;
    char *dataPtr;
    unsigned int *GetQword_0x0(unsigned int *out);
    TemplateView *GetTemplateView(void *out);
    unsigned int *GetFieldTypeWord(unsigned int *out, Field *field);
    unsigned int GetFieldRawDword(Field *field);
    StructReader GetStructField(Field *field);
    void *GetValueRefById(void *out, unsigned int fieldId);
    void *ReadStringPtr(void *field, void *defaultValue);
    void *ReadStringById(unsigned int id, void *defaultString);
    void *ReadList(void *field, void *valueRef);
    void *ReadListById(void *out, unsigned int fieldId);
    bool HasField(unsigned int fieldId);
    unsigned int ReadDword(unsigned int *field, unsigned int *value);
    void ReadDwordById(unsigned int fieldId, unsigned int *value);
    void *ReadWString(void *out, void *field, void *defaultText);
    float ReadFloat(void *field, float *defaultValue);
    unsigned char ReadByte(void *field, unsigned char *defaultValue);
    void *ReadWStringById(void *out, unsigned int fieldId, void *defaultText);
    float ReadFloatById(unsigned int fieldId, float *defaultValue);
    unsigned char ReadByteById(unsigned int fieldId, unsigned char *defaultValue);
    StructReader ReadStructById(unsigned int id);
    void *ReadFloatVector4(void *out, void *field, float *defaultValue);
    void *ReadFloatVector4(void *out, void *field, void *defaultValue);
    void *MakeListReader(void *out, void *valueRef);
    void *GetListReaderById(void *out, unsigned int id);
    void *ReadFloatVector4ById(void *out, unsigned int id, float *defaultValue);
    void *ReadFloatVector4ById(void *out, unsigned int id, void *defaultValue);
    void *ReadFloatVector3(void *out, const void *field, const float *defaultValue);
    void *ReadFloatVector3ById(void *out, int fieldId, const float *defaultValue);
    void *GetListPtrById(void *__restrict out, unsigned int id);
    void *ReadMatrix4(void *out, void *field, void *defaultValue);
    void *ReadVector4(void *out, void *field, void *defaultValue);
    void *ReadVector4ById(void *out, unsigned int id, void *defaultValue);
    void *ReadLocalisedString(void *out, const void *field, const void *defaultValue);
    void *GetLocalisedString(void *out, unsigned int id, const void *defaultValue);
    double ReadDouble(void *field, double *defaultValue);
    int HasGff4Header();
};
} // namespace Gff4

#include <new>
namespace ECBase
{
class ECString : public std::wstring
{
  public:
    ECString(const char *);
    ~ECString()
    {
    }
    ECString &operator=(const ECString &);
    ECString *Assign(const wchar_t *);
};
} // namespace ECBase
namespace DateTimeLocalization
{
void __cdecl FormatDateAndTime(unsigned __int64, void *);
}
class Stub
{
  public:
    int pad;
    void *GetAddress_0xC();
};
class LocString
{
  public:
    char a;
    int b;
    std::wstring text;
    char c, d, e;
    LocString();
    ~LocString()
    {
    }
};
template <class T> __forceinline T *Init(Stub &attr, const T &value)
{
    T *d = (T *)attr.GetAddress_0xC();
    *d = value;
    return d;
}
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std
{
template <class T> class vector
{
  public:
    int pad;
    T *first;
    T *last;
    T *end;
    struct iterator
    {
        vector *container;
        T *ptr;
        iterator(vector *c, T *p) : container(c), ptr(p)
        {
        }
    };
    iterator insert(iterator, const T &);
    __forceinline unsigned size() const
    {
        return first == 0 ? 0 : last - first;
    }
    __forceinline unsigned capacity() const
    {
        return first == 0 ? 0 : end - first;
    }
    __forceinline T &operator[](unsigned i)
    {
        if (!(i < size()))
            _invalid_parameter_noinfo();
        return first[i];
    }
};
} // namespace std
class HeroInfo;
namespace ECBase
{
template <class T> class ECDynArray : public std::vector<T>
{
  public:
    static T s_default;
    void InsertAt(void *, unsigned);
    __forceinline T &operator[](unsigned i)
    {
        if (i < this->size())
            return std::vector<T>::operator[](i);
        return s_default;
    }
};
} // namespace ECBase
namespace SmartData
{
template <class T> class NoMemberLookup;
template <class T> class IndexedPointerMemberLookup;
class InternalStorage;
class ObserverNotification;
template <class T, template <class> class Lookup = NoMemberLookup, class Storage = InternalStorage,
          class Notification = ObserverNotification>
class Attribute
{
  public:
    virtual void *FindMember(unsigned int token);
    virtual ~Attribute();
    virtual int HasMember(unsigned int id);
    virtual void AddMember(unsigned int key, void *value);
    virtual void RemoveMember(unsigned int key);
    virtual unsigned char SetMemberName(void *name, unsigned int key);
    virtual unsigned int GetMemberId(void *name);
    virtual void *GetMemberName(unsigned int key);
    virtual void vf20();
    virtual void NotifyObservers();
    virtual void SetFromText(void *text);
    virtual void *GetTextInto(void *outText);
    virtual void *GetText(void *out);
    virtual double GetNumber();
    virtual int *GetTypeTag();
    virtual bool SetFromAttribute(void *other);
    virtual int GetMemberCount();
    virtual void *CreateMemberIterator();
    virtual void vf48();
    virtual void *GetOwner();
    virtual void RefreshData();
    virtual void Set(const T &source);
};
} // namespace SmartData

class HeroInfo
{
  public:
    char p0[0x58];
    __int64 time;
    Stub unk60;
    char p64[0xc];
    Stub unk70;
    char p74[0x40];
    Stub unkB4;
    char pB8[0x30];
    Stub unkE8;
    char pEC[0xc];
    Stub unkF8;
    char pFC[0x30];
    Stub unk12C;
    char p130[0x30];
    Stub unk160;
    char p164[0x30];
    Stub unk194;
    char p198[0x24];
    Stub unk1BC;
    char p1C0[0x24];
    SmartData::Attribute<std::wstring> unk1E4;
    char p1E8[0x24];
    Stub unk20C;
    char p210[0x28];
    HeroInfo(std::wstring, unsigned __int64);
    void ReadMetaName(Gff4::StructReader, std::wstring *);
    void ReadMetaGender(Gff4::StructReader, LocString *);
    void ReadMetaRace(Gff4::StructReader, LocString *);
    void ReadMetaBackground(Gff4::StructReader, LocString *);
};
class SaveLoadProxy
{
  public:
    char pad[0x150];
    Stub list150;
    std::wstring ScreenshotPath(const std::wstring &, void *, int, bool);
    void ReadMetaTimePlayed(Gff4::StructReader, void *);
    void ReadMetaClass(Gff4::StructReader, void *, unsigned *);
    void ReadMetaAreaName(Gff4::StructReader, void *);
    void AddHero(const std::wstring &, __int64, Gff4::StructReader, void *, int);
};
extern "C" void __cdecl _invalid_parameter_noinfo();
__forceinline unsigned ReadDefault(Gff4::StructReader &reader, unsigned *field, unsigned value)
{
    return reader.ReadDword(field, &value);
}
// FUNCTION: 0x006CEA00
void SaveLoadProxy::AddHero(const std::wstring &name, __int64 time, Gff4::StructReader reader, void *__restrict path,
                            int arg)
{
    HeroInfo *newHero = new HeroInfo(name, time);
    HeroInfo *hero = newHero;
    DateTimeLocalization::FormatDateAndTime(time, newHero->unk194.GetAddress_0xC());
    newHero->unk1E4.Set(ScreenshotPath(name, path, arg, true));
    std::wstring *__restrict played;
    {
        std::wstring empty("");
        played = (std::wstring *)newHero->unk1BC.GetAddress_0xC();
        *played = empty;
    }
    std::wstring *__restrict heroName;
    {
        std::wstring empty("");
        heroName = (std::wstring *)newHero->unk70.GetAddress_0xC();
        *heroName = empty;
    }
    LocString *__restrict cls = Init(newHero->unkB4, LocString());
    unsigned *classId = (unsigned *)newHero->unkE8.GetAddress_0xC();
    *classId = -1;
    LocString *__restrict gender = Init(newHero->unk12C, LocString());
    LocString *__restrict race = Init(newHero->unkF8, LocString());
    path = Init(newHero->unk160, LocString());
    ECBase::ECString *__restrict area = (ECBase::ECString *)newHero->unk20C.GetAddress_0xC();
    area->Assign(L"");
    unsigned *level = (unsigned *)newHero->unk60.GetAddress_0xC();
    *level = -1;
    if (reader.dataPtr)
    {
        ReadMetaTimePlayed(reader, played);
        ((HeroInfo *)this)->ReadMetaName(reader, heroName);
        ReadMetaClass(reader, cls, classId);
        ((HeroInfo *)this)->ReadMetaGender(reader, gender);
        ((HeroInfo *)this)->ReadMetaRace(reader, race);
        ((HeroInfo *)this)->ReadMetaBackground(reader, (LocString *)path);
        ReadMetaAreaName(reader, area);
        int view[4];
        *level = ReadDefault(reader, (unsigned *)reader.GetTemplateView(view)->FindFieldById(0x41a2), 0);
    }
    if (((int *)newHero->unk70.GetAddress_0xC())[5] == 0)
        *heroName = name;
    ECBase::ECDynArray<HeroInfo *> *list = (ECBase::ECDynArray<HeroInfo *> *)list150.GetAddress_0xC();
    unsigned n = list->size();
    for (unsigned i = 0; i < n; ++i)
    {
        HeroInfo *&other = (*list)[i];
        if (time > other->time)
        {
            list->InsertAt(&hero, i);
            return;
        }
    }
    if (list->size() < list->capacity())
    {
        HeroInfo **end = list->last;
        *end = newHero;
        list->last = end + 1;
    }
    else
    {
        HeroInfo **last = list->last;
        if (list->first > last)
            _invalid_parameter_noinfo();
        list->insert(std::vector<HeroInfo *>::iterator(list, last), hero);
    }
}
