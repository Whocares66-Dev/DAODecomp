// Localised values occupy 0x28 bytes; TemplateView occupies 0x10 bytes.
namespace std {
class wstring {
public:
    int pad[7];
    wstring();
    ~wstring();
};
}

namespace ECBase {
class ECString {
public:
    int pad[7];
};
}

struct TlkString {
    int pad[2]; std::wstring text; int tail;
};

class LocString {
public:
    int pad[2]; std::wstring text; int tail;
    LocString();
};

#include "Gff4/TemplateView.h"

namespace Gff4 {
class StructReader {
public:
    TemplateView GetTemplateView();
    unsigned char ReadByte(void* field, unsigned char* def);
    int ReadDword(void* field, unsigned int* def);
    std::wstring ReadWStringById(unsigned int fieldId, const std::wstring& def);
    LocString GetLocalisedString(unsigned int fieldId, const LocString& def);
};
}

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
    void* field = reader->GetTemplateView().FindFieldById(0x5dc3);
    unsigned char first = reader->ReadByte(field, &b);
    state.vf54(first);

    SmartData::Attribute<int>* a = &state;
    int* pv = a ? &a->value : 0;
    lastState.value = *pv;
    void** po = a ? &a->observableVftable : 0;
    lastState.observers = po[1];

    unsigned int dw;
    dw = 0;
    field = reader->GetTemplateView().FindFieldById(0x5dc4);
    dw = reader->ReadDword(field, &dw);
    x.vf54((float)(int)dw);
    dw = 0;
    field = reader->GetTemplateView().FindFieldById(0x5dc5);
    dw = reader->ReadDword(field, &dw);
    y.vf54((float)(int)dw);

    {

        name.vf54(&reader->GetLocalisedString(0x5dc6, LocString()));
    }
    {

        tooltip.vf54(&reader->GetLocalisedString(0x5dd4, LocString()));
    }
    {

        tag.vf54(&reader->ReadWStringById(0x5dc7, std::wstring()));
    }
    {

        areaTag.vf54(&reader->ReadWStringById(0x5dc8, std::wstring()));
    }
    {

        waypointOverride.vf54(&reader->ReadWStringById(0x5dcd, std::wstring()));
    }

    *(unsigned char*)&dw = 0;
    field = reader->GetTemplateView().FindFieldById(0x5dc9);
    terrain = reader->ReadByte(field, (unsigned char*)&dw);
    *(unsigned char*)&dw = 0;
    field = reader->GetTemplateView().FindFieldById(0x5dca);
    unsigned char last = reader->ReadByte(field, (unsigned char*)&dw);
    type.vf54(last);
}



