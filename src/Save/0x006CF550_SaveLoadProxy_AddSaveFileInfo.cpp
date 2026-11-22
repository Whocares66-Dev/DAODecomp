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

namespace ECBase {
class ECString : public std::wstring {
public:
    __forceinline const wchar_t* data() const {
        return cap >= 8 ? *reinterpret_cast<const wchar_t* const*>(buf) : buf;
    }
    bool operator!=(ECString*);
    ECString* Assign(const wchar_t*);
    static void __cdecl Format(void*, const wchar_t*, ...);
};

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

namespace Gff4 {
class StructReader {
public:
    unsigned int image, imageSize, typeIndex, data;
};
}

typedef ECBase::ECDynArray<SaveFileInfo*> SaveList;

class SaveLoadProxy {
public:
    char pad0[0xac];
    IntAttribute mode;
    char padBC[0x134 - 0xbc];
    SmartData::Attribute<SaveList, SmartData::IndexedPointerMemberLookup> list134;

    void AddSaveFileInfo(int number, int kind, const ECBase::ECString& fileName,
                         SaveTime time, Gff4::StructReader meta, const ECBase::ECString& screenshotPath);
    void ReadMetaAreaName(Gff4::StructReader, ECBase::ECString&);
    void ReadMetaSaveName(Gff4::StructReader, ECBase::ECString&);
    void ReadMetaTimePlayed(Gff4::StructReader, ECBase::ECString&);
    void ReadMetaStoryText(Gff4::StructReader, ECBase::ECString&);
    void ReadMetaClass(Gff4::StructReader, LocString&, int&);
};

// FUNCTION: 0x006CF550
void SaveLoadProxy::AddSaveFileInfo(int number, int kind, const ECBase::ECString& fileName,
                                    SaveTime time, Gff4::StructReader meta,
                                    const ECBase::ECString& screenshotPath)
{
    IntAttribute& saveMode = mode;
    SaveFileInfo* info = new SaveFileInfo(number, kind, time.low, time.high, screenshotPath);
    SaveFileInfo* selected = info;

    ECBase::ECString prefix, separator;
    switch (kind) {
    case 0:
        prefix.Assign(L"");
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

    ECBase::ECString::Format(&separator, L" (%d) - ", number);
    if (meta.data) {
        ECBase::ECString area(g_emptyString);
        ReadMetaAreaName(meta, area);
        ECBase::ECString name(g_emptyString);
        ReadMetaSaveName(meta, name);

        if (area.size)
            static_cast<std::wstring&>(selected->area.GetRef()) = area;

        const wchar_t* title = name != &g_emptyString ? name.data() :
                               area != &g_emptyString ? area.data() : fileName.data();
        ECBase::ECString::Format(&selected->name.GetRef(), L"%ls%ls%ls", prefix.data(),
                                 prefix != &g_emptyString ? separator.data() : L"", title);
        ReadMetaTimePlayed(meta, selected->timePlayed.GetRef());
        if (saveMode.Get() == 2)
            ReadMetaStoryText(meta, selected->story.GetRef());

        LocString className;
        ReadMetaClass(meta, className, selected->classID.GetRef());
    } else {
        ECBase::ECString::Format(&selected->name.GetRef(), L"%ls%ls%ls", prefix.data(),
                                 prefix != &g_emptyString ? separator.data() : L"", fileName.data());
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
