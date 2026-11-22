// Localised values occupy 0x28 bytes; TemplateView occupies 0x10 bytes.
// Isolate the legacy dependency declarations in the verified headers.
#define wstring ECStringWString
#include "ECBase/ECString.h"
#undef wstring
#define _interlockedbittestandset reader_interlockedbittestandset
#define _interlockedbittestandreset reader_interlockedbittestandreset
#include <intrin.h>
#undef _interlockedbittestandreset
#undef _interlockedbittestandset
#define wstring ReaderWString
#define TemplateView ReaderTemplateView
#include "Gff4/StructReader.h"
#undef TemplateView
#undef wstring
#include "Gff4/TemplateView.h"
#include "StdWString.h"

struct TlkString {
    int pad[2]; std::wstring text; int tail;
};
class LocString {
public:
    int pad[2]; std::wstring text; int tail;
    LocString();
};
struct StringResult {
    int data[7];
    __forceinline StringResult(Gff4::StructReader* reader, unsigned id, const std::wstring& def, void*& out) {
        out = reader->ReadWStringById(this, id, (void*)&def);
    }
    ~StringResult() { ((std::wstring*)this)->~wstring(); }
};
struct LocalisedResult {
    int data[10];
    __forceinline LocalisedResult(Gff4::StructReader* reader, unsigned id, const LocString& def, void*& out) {
        out = reader->GetLocalisedString(this, id, &def);
    }
    ~LocalisedResult() { ((LocString*)this)->~LocString(); }
};
struct ViewStorage { int data[4]; ViewStorage() {} };
namespace SmartData {
template<class T> class Attribute {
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
    virtual void vf54(T v);
    T Get();
    void* observableVftable;
    void* observers;
    T value;
};
template<> class Attribute<TlkString> {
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
    virtual void vf54(void* v);
    void* observableVftable;
    void* observers;
    TlkString value;
};

template<> class Attribute<ECBase::ECString> {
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
    virtual void vf54(void* v);
    void* observableVftable;
    void* observers;
    ECBase::ECString value;
};
}

class MapLocation {
public:
    char pad0[0x70];
    SmartData::Attribute<int> type;
    int terrain;
    SmartData::Attribute<int> state;
    SmartData::Attribute<int> lastState;
    SmartData::Attribute<float> x;
    SmartData::Attribute<float> y;
    SmartData::Attribute<TlkString> name;
    SmartData::Attribute<TlkString> tooltip;
    SmartData::Attribute<ECBase::ECString> tag;
    SmartData::Attribute<ECBase::ECString> areaTag;
    SmartData::Attribute<ECBase::ECString> waypointOverride;
    virtual ~MapLocation();
    void LoadFromResource(void* resourceStruct);
};

// FUNCTION: 0x007F6CE0
void MapLocation::LoadFromResource(void* resourceStruct)
{
    Gff4::StructReader* reader = (Gff4::StructReader*)resourceStruct;

    unsigned char b = 0;
    void* field = ((Gff4::TemplateView*)reader->GetTemplateView(&ViewStorage()))->FindFieldById(0x5dc3);
    unsigned char first = reader->ReadByte(field, &b);
    state.vf54(first);

    SmartData::Attribute<int>* a = &state;
    int* pv = a ? &a->value : 0;
    lastState.value = *pv;
    void** po = a ? &a->observableVftable : 0;
    lastState.observers = po[1];

    unsigned int dw;
    dw = 0;
    field = ((Gff4::TemplateView*)reader->GetTemplateView(&ViewStorage()))->FindFieldById(0x5dc4);
    dw = reader->ReadDword((unsigned int*)field, &dw);
    x.vf54((float)(int)dw);
    dw = 0;
    field = ((Gff4::TemplateView*)reader->GetTemplateView(&ViewStorage()))->FindFieldById(0x5dc5);
    dw = reader->ReadDword((unsigned int*)field, &dw);
    y.vf54((float)(int)dw);

    {

        void* value;
        name.vf54((LocalisedResult(reader, 0x5dc6, LocString(), value), value));
    }
    {

        void* value;
        tooltip.vf54((LocalisedResult(reader, 0x5dd4, LocString(), value), value));
    }
    {

        void* value;
        tag.vf54((StringResult(reader, 0x5dc7, std::wstring(), value), value));
    }
    {

        void* value;
        areaTag.vf54((StringResult(reader, 0x5dc8, std::wstring(), value), value));
    }
    {

        void* value;
        waypointOverride.vf54((StringResult(reader, 0x5dcd, std::wstring(), value), value));
    }

    *(unsigned char*)&dw = 0;
    field = ((Gff4::TemplateView*)reader->GetTemplateView(&ViewStorage()))->FindFieldById(0x5dc9);
    terrain = reader->ReadByte(field, (unsigned char*)&dw);
    *(unsigned char*)&dw = 0;
    field = ((Gff4::TemplateView*)reader->GetTemplateView(&ViewStorage()))->FindFieldById(0x5dca);
    unsigned char last = reader->ReadByte(field, (unsigned char*)&dw);
    type.vf54(last);
}



