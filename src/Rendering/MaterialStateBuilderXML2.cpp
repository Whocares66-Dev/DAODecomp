#include "../../include/Graphics/MaterialStateBuilderXML2.h"

// Bridge the recovered 28-byte string storage to the executable's VC8 string signature.
template<class T> __forceinline const ECBase::ECString& MaterialBuilderName(const T& value)
{ return reinterpret_cast<const ECBase::ECString&>(value); }

inline XMLParser2::IBuilder::~IBuilder() {}

// From src/Rendering/0x0050DDE0_Graphics_MaterialStateBuilderXML2_ReadAttributes.cpp
// FUNCTION: 0x0050DDE0
void Graphics::MaterialStateBuilderXML2::ReadAttributes(unsigned short** attrs)
{
    if (synch.ptr != 0) {
        MaterialStateStorage::wstring* a = &lists.back();
        int i = 0;
        if (attrs[0] != 0)
        do {
            if (_wcsicmp((const wchar_t*)attrs[i], L"Name") == 0 || _wcsicmp((const wchar_t*)attrs[i], L"ID") == 0) {
                if (String::EqualsNoCase(a, MaterialStateStorage::basic_string<wchar_t>(L"MaterialState", 13)) == 0) {
                    synch->SetName(MaterialBuilderName(MaterialStateStorage::wstring((wchar_t*)attrs[i + 1])));
                }
            } else if (_wcsicmp((const wchar_t*)attrs[i], L"State") == 0) {
                if (String::EqualsNoCase(a, MaterialStateStorage::basic_string<wchar_t>(L"DeviceState", 11)) == 0) {
                    s24 = MaterialStateStorage::wstring((wchar_t*)attrs[i + 1]);
                } else if (String::EqualsNoCase(a, MaterialStateStorage::basic_string<wchar_t>(L"SamplerState", 12)) == 0) {
                    s5c = MaterialStateStorage::wstring((wchar_t*)attrs[i + 1]);
                }
            } else if (_wcsicmp((const wchar_t*)attrs[i], L"Value") == 0) {
                if (String::EqualsNoCase(a, MaterialStateStorage::basic_string<wchar_t>(L"DeviceState", 11)) == 0) {
                    s40 = MaterialStateStorage::wstring((wchar_t*)attrs[i + 1]);
                } else if (String::EqualsNoCase(a, MaterialStateStorage::basic_string<wchar_t>(L"SamplerState")) == 0) {
                    s78 = MaterialStateStorage::wstring((wchar_t*)attrs[i + 1]);
                }
            } else if (_wcsicmp((const wchar_t*)attrs[i], L"Stage") == 0) {
                if (String::EqualsNoCase(a, MaterialStateStorage::basic_string<wchar_t>(L"SamplerState")) == 0) {
                    unkB0 = _wtoi((const wchar_t*)attrs[i + 1]);
                }
            } else if (_wcsicmp((const wchar_t*)attrs[i], L"SamplerName") == 0) {
                if (String::EqualsNoCase(a, MaterialStateStorage::wstring(L"SamplerState")) == 0) {
                    s94 = MaterialStateStorage::wstring((wchar_t*)attrs[i + 1]);
                }
            }
            i += 2;
        } while (attrs[i] != 0);
    }
}

// From src/Rendering/0x0050E440_Graphics_MaterialStateBuilderXML2_MaterialStateBuilderXML2.cpp
// FUNCTION: 0x0050E440
Graphics::MaterialStateBuilderXML2::~MaterialStateBuilderXML2()
{
}

// From src/Rendering/0x0050E4F0_Graphics_MaterialStateBuilderXML2_EndElement.cpp
// FUNCTION: 0x0050E4F0
void Graphics::MaterialStateBuilderXML2::EndElement(unsigned short* name)
{
    if (_wcsicmp((const wchar_t*)name, L"Meta") == 0) {
        unkB8 = 0;
    }
    else if (synch.pad[0] == 0) {
        lists.pop_back();
    }
    else {
        MaterialStateStorage::wstring* top = &lists.back();
        bool bDev = String::EqualsNoCase(top, &MaterialStateStorage::basic_string<wchar_t>(L"DeviceState")) == 0;
        if (bDev) {
            ((MaterialState*)((Stub*)&synch)->GetDword_0x0())->AddDeviceState(&s24, &s40);
        }
        bool bSam = String::EqualsNoCase(top, &MaterialStateStorage::basic_string<wchar_t>(L"SamplerState")) == 0;
        if (bSam) {
            ((MaterialState*)((Stub*)&synch)->GetDword_0x0())->AddSamplerState(unkB0, &s5c, &s78, &s94);
            unkB0 = Stub::ReturnMinusOne();
            ((ECBase::ECString*)&s94)->Assign(L"");
        }
        lists.pop_back();
        if (lists.empty() == 1) {
            ((Stub*)((Stub*)&synch)->GetDword_0x0())->NoOp();
            flag1C = 1;
        }
    }
}

// From src/Rendering/0x0050ED30_Graphics_MaterialStateBuilderXML2_MaterialStateBuilderXML2.cpp
// FUNCTION: 0x0050ED30
Graphics::MaterialStateBuilderXML2::MaterialStateBuilderXML2(void* parser, void* device)
    : synch(0), lists(0), deviceHandle(device), s24(), s40(), s5c(), s78(), s94()
{
    unkB0 = -1;
    XMLParser2::IParserSource* src = (XMLParser2::IParserSource*)parser;
    xmlParser = src->CreateParser();
    unkB8 = 0;
    XML_ParserReset(xmlParser, 0);
    XML_SetUserData(xmlParser, this);
    XML_SetElementHandler(xmlParser, XMLParser2::XMLBuilderBase::StartElementCallback,
                          XMLParser2::XMLBuilderBase::EndElementCallback);
    XML_SetCharacterDataHandler(xmlParser, XMLParser2::XMLBuilderBase::CharacterDataCallback);
}

// From src/Rendering/0x0050EE50_Graphics_MaterialStateBuilderXML2_StartElement.cpp
// FUNCTION: 0x0050EE50
void Graphics::MaterialStateBuilderXML2::StartElement(unsigned short* name, unsigned short** attrs)
{
    if (_wcsicmp((const wchar_t*)name, L"Meta") == 0) {
        unkB8 = 1;
        return;
    }
    Graphics::MaterialState* object = 0;
    lists.push_back(MaterialStateStorage::basic_string<wchar_t>((wchar_t*)name));
    if (_wcsicmp((const wchar_t*)name, L"MaterialState") == 0) {
        if (synch.ptr != 0) {
            return;
        }
        object = new Graphics::MaterialState(deviceHandle, 1);
        synch = Multithreading::SynchSafePointer<int>(object);
        object->weak.MakeWeak();
    }
    ReadAttributes(attrs);
}

// From src/Rendering/0x0050EFB0_Graphics_MaterialStateBuilderXML2_TakeResult.cpp
// FUNCTION: 0x0050EFB0
Multithreading::SynchSafePointer<int> Graphics::MaterialStateBuilderXML2::TakeResult()
{
    if (flag1C == 0)
        return Multithreading::SynchSafePointer<int>(0);  // int ctor
    if (synch.pad[0] != 0) {
        Graphics::MaterialState* s = (Graphics::MaterialState*)synch.GetDword_0x0();
        s->IsValid();
    }
    Multithreading::SynchSafePointer<int> local(&synch);
    synch.Assign(0);
    flag1C = 0;
    return Multithreading::SynchSafePointer<int>(&local);
}

