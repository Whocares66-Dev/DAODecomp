// Isolate the header string model from LocString's shared string layout.
#define _interlockedbittestandset sdk_interlockedbittestandset
#define _interlockedbittestandreset sdk_interlockedbittestandreset
#define std ECStringStd
#include "ECBase/ECString.h"
#undef std
#undef _interlockedbittestandreset
#undef _interlockedbittestandset
#define wstring ReaderWString
#include "Gff4/StructReader.h"
#undef wstring
#define STDWSTRING_GS_BUFFER
#include <LocString.h>
#include <new>

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace std {
template<class T>
class vector {
public:
    __declspec(noalias) void push_back(const T& value);

    __forceinline unsigned int size() const {
        return first == 0 ? 0 : last - first;
    }
    __forceinline T& operator[](unsigned int i) {
        if (i >= size())
            _invalid_parameter_noinfo();
        return first[i];
    }

protected:
    int unk0;
    T* first;
    T* last;
    T* end;
};
}

__forceinline const wchar_t* StringData(const std::wstring& text) {
    return text.cap >= 8 ? *reinterpret_cast<const wchar_t* const*>(text.buf) : text.buf;
}
namespace ECBase {
template<class T>
class ECDynArray : public std::vector<T> {
public:
    static T s_default;
    __declspec(noalias) void InsertAt(const T& value, unsigned int index);
    __forceinline T& operator[](unsigned int i) {
        if (!first || i >= size())
            return s_default;
        return std::vector<T>::operator[](i);
    }
};
}
extern ECBase::ECString g_emptyString;

namespace SmartData {
template<class T> class NoMemberLookup;
template<class T> class IndexedPointerMemberLookup;

template<class T, template<class> class Lookup = NoMemberLookup>
class Attribute {
public:
    T Get();
    T& GetRef();

    int unk0[3];
    T value;
};
}

union SaveTime {
    unsigned __int64 value;
    __int64 signedValue;
    struct {
        unsigned int low;
        int high;
    };
};

typedef SmartData::Attribute<ECBase::ECString> StringAttribute;
typedef SmartData::Attribute<int> IntAttribute;

class SaveFileInfo {
public:
    SaveFileInfo(int slot, int saveType, unsigned int keyLow, unsigned int keyHigh,
                 const ECBase::ECString& screenshotPath);

    char pad0[0x58];
    SaveTime time;
    char pad60[0x20];
    StringAttribute name;
    IntAttribute classID;
    StringAttribute area, story, screenshot, timePlayed, lastPlayed;
};

namespace DateTimeLocalization {
void __cdecl FormatDateAndTime(unsigned __int64 time, ECBase::ECString* out);
}

typedef ECBase::ECDynArray<SaveFileInfo*> SaveList;

// Keep the incoming value in opaque ABI storage; interpret it through the verified reader.
struct SaveMetaValue {
    unsigned __int64 storage[2];
    __forceinline const Gff4::StructReader& reader() const {
        return reinterpret_cast<const Gff4::StructReader&>(*this);
    }
};

class SaveLoadProxy {
public:
    char pad0[0xac];
    IntAttribute mode;
    char padBC[0x134 - 0xbc];
    SmartData::Attribute<SaveList, SmartData::IndexedPointerMemberLookup> list134;

    void AddSaveFileInfo(int number, int kind, const ECBase::ECString& fileName,
                         SaveTime time, SaveMetaValue meta, const ECBase::ECString& screenshotPath);
    void ReadMetaAreaName(Gff4::StructReader, ECBase::ECString&);
    void ReadMetaSaveName(Gff4::StructReader, ECBase::ECString&);
    void ReadMetaTimePlayed(Gff4::StructReader, ECBase::ECString&);
    void ReadMetaStoryText(Gff4::StructReader, ECBase::ECString&);
    void ReadMetaClass(Gff4::StructReader, LocString&, int&);
};

// FUNCTION: 0x006CF550
void SaveLoadProxy::AddSaveFileInfo(int number, int kind, const ECBase::ECString& fileName,
                                    SaveTime time, SaveMetaValue meta,
                                    const ECBase::ECString& screenshotPath)
{
    IntAttribute& saveMode = mode;
    SaveFileInfo* info = new SaveFileInfo(number, kind, time.low, time.high, screenshotPath);
    SaveFileInfo* selected = info;

    std::wstring prefix, separator;
    switch (kind) {
    case 0:
        reinterpret_cast<ECBase::ECString&>(prefix).Assign(L"");
        break;
    case 1:
        static_cast<std::wstring&>(prefix) = *LocString(0x618db).GetText();
        break;
    case 2:
        static_cast<std::wstring&>(prefix) = *LocString(0x52173).GetText();
        break;
    case 3:
        static_cast<std::wstring&>(prefix) = *LocString(0x6074a).GetText();
        break;
    default:
        return;
    }

    ECBase::ECString::Format(&separator, (unsigned short*)L" (%d) - ", number);
    if (meta.reader().dataPtr) {
        std::wstring area(reinterpret_cast<const std::wstring&>(g_emptyString));
        ReadMetaAreaName(meta.reader(), reinterpret_cast<ECBase::ECString&>(area));
        std::wstring name(reinterpret_cast<const std::wstring&>(g_emptyString));
        ReadMetaSaveName(meta.reader(), reinterpret_cast<ECBase::ECString&>(name));

        if (area.size)
            reinterpret_cast<std::wstring&>(selected->area.GetRef()) = area;

        const wchar_t* title = reinterpret_cast<ECBase::ECString&>(name) != &g_emptyString ? StringData(name) :
                               reinterpret_cast<ECBase::ECString&>(area) != &g_emptyString ? StringData(area) : StringData(reinterpret_cast<const std::wstring&>(fileName));
        ECBase::ECString::Format(&selected->name.GetRef(), (unsigned short*)L"%ls%ls%ls", StringData(prefix),
                                 reinterpret_cast<ECBase::ECString&>(prefix) != &g_emptyString ? StringData(separator) : L"", title);
        ReadMetaTimePlayed(meta.reader(), selected->timePlayed.GetRef());
        if (saveMode.Get() == 2)
            ReadMetaStoryText(meta.reader(), selected->story.GetRef());

        LocString className;
        ReadMetaClass(meta.reader(), className, selected->classID.GetRef());
    } else {
        ECBase::ECString::Format(&selected->name.GetRef(), (unsigned short*)L"%ls%ls%ls", StringData(prefix),
                                 reinterpret_cast<ECBase::ECString&>(prefix) != &g_emptyString ? StringData(separator) : L"", StringData(reinterpret_cast<const std::wstring&>(fileName)));
    }

    DateTimeLocalization::FormatDateAndTime(time.value, &selected->lastPlayed.GetRef());
    SaveList& saves = list134.GetRef();
    unsigned int count = saves.size();
    for (unsigned int i = 0; i < count; ++i) {
        SaveFileInfo* existing = saves[i];
        if (time.signedValue > existing->time.signedValue) {
            saves.InsertAt(info, i);
            return;
        }
    }
    saves.push_back(info);
}
