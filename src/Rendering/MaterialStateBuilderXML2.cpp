// The original translation unit of the object 0x0050D8F0..0x0050F070 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include "Graphics/MaterialShader.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
// From src/Rendering/0x004FCCE0_Graphics_MaterialShader_MaterialShader.cpp

#include "Graphics/MaterialStateBuilderXML2.h"
#include "Graphics/MaterialState.h"
#include "String/String.h"
namespace XMLParser2 { class IXMLParser; }

// Called out of line in the exe (dev/compiler_tips.md, "Template members called out of line").
template __declspec(noinline) ECBase::PoolString &ECBase::PoolString::assign(const wchar_t *,
                                                                             ECBase::PoolString::size_type);
template __declspec(noinline) void std::vector<ECBase::PoolString>::pop_back();

// ReadAttributes and EndElement call out-of-line PoolString::basic_string(const
// wchar_t*) (0x004C2630).
template __declspec(noinline) std::basic_string<wchar_t, std::char_traits<wchar_t>,
                                                ECMemory::StringAllocator<wchar_t> >::basic_string(const wchar_t *);

int __cdecl FUN_004E13D0(); // 0x004E13D0, returns -1

namespace Graphics
{
// FUNCTION: 0x0050D8F0
MaterialShader::MaterialShader(const ECBase::ECString *n, int kind) : name(*n)
{
    valid = 1;
    serial = s_nextSerial;
    s_nextSerial = s_nextSerial + 1;
    driver = D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver();
}

} // namespace Graphics

// FUNCTION: 0x00ACF2A0 `dynamic initializer for 'ECBase::ECDynArray<std::basic_string<wchar_t,std::char_traits<wchar_t>,ECMemory::StringAllocator<wchar_t> > >::s_default''
// FUNCTION: 0x00AD5B40 `dynamic atexit destructor for 'ECBase::ECDynArray<std::basic_string<wchar_t,std::char_traits<wchar_t>,ECMemory::StringAllocator<wchar_t> > >::s_default''
// FUNCTION: 0x0050D9B0 ECBase::ECDynArray<std::basic_string<wchar_t,std::char_traits<wchar_t>,ECMemory::StringAllocator<wchar_t> > >::Back
template ECBase::PoolString &ECBase::ECDynArray<ECBase::PoolString>::Back();

static __forceinline bool EqualsPoolStr(const ECBase::PoolString *a, const wchar_t *s)
{
    return String::EqualsNoCase(a, &ECBase::PoolString(s)) == 0;
}

// From
// src/Rendering/0x0050DDE0_Graphics_MaterialStateBuilderXML2_ReadAttributes.cpp
// FUNCTION: 0x0050DDE0
void Graphics::MaterialStateBuilderXML2::ReadAttributes(unsigned short **attrs)
{
    if (synch.target != 0)
    {
        ECBase::PoolString *a = &lists.Back();
        int i = 0;
        if (attrs[0] != 0)
            do
            {
                if (_wcsicmp((const wchar_t *)attrs[i], L"Name") == 0 ||
                    _wcsicmp((const wchar_t *)attrs[i], L"ID") == 0)
                {
                    if (String::EqualsNoCase(a, &ECBase::PoolString(L"MaterialState", 13)) == 0)
                    {
                        synch.Get()->SetName(ECBase::ECString((const wchar_t *)attrs[i + 1]));
                    }
                }
                else if (_wcsicmp((const wchar_t *)attrs[i], L"State") == 0)
                {
                    if (String::EqualsNoCase(a, &ECBase::PoolString(L"DeviceState", 11)) == 0)
                    {
                        s24 = ECBase::ECString((const wchar_t *)attrs[i + 1]);
                    }
                    else if (String::EqualsNoCase(a, &ECBase::PoolString(L"SamplerState", 12)) == 0)
                    {
                        s5c = ECBase::ECString((const wchar_t *)attrs[i + 1]);
                    }
                }
                else if (_wcsicmp((const wchar_t *)attrs[i], L"Value") == 0)
                {
                    if (String::EqualsNoCase(a, &ECBase::PoolString(L"DeviceState", 11)) == 0)
                    {
                        s40 = ECBase::ECString((const wchar_t *)attrs[i + 1]);
                    }
                    else if (EqualsPoolStr(a, L"SamplerState"))
                    {
                        s78 = ECBase::ECString((const wchar_t *)attrs[i + 1]);
                    }
                }
                else if (_wcsicmp((const wchar_t *)attrs[i], L"Stage") == 0)
                {
                    if (EqualsPoolStr(a, L"SamplerState"))
                    {
                        unkB0 = _wtoi((const wchar_t *)attrs[i + 1]);
                    }
                }
                else if (_wcsicmp((const wchar_t *)attrs[i], L"SamplerName") == 0)
                {
                    if (String::EqualsNoCase(a, &ECBase::PoolString(L"SamplerState")) == 0)
                    {
                        s94 = ECBase::ECString((const wchar_t *)attrs[i + 1]);
                    }
                }
                i += 2;
            } while (attrs[i] != 0);
    }
}

// FUNCTION: 0x0050E350 std::vector<std::basic_string<wchar_t,std::char_traits<wchar_t>,ECMemory::StringAllocator<wchar_t> >,std::allocator<std::basic_string<wchar_t,std::char_traits<wchar_t>,ECMemory::StringAllocator<wchar_t> > > >::_Tidy
// FUNCTION: 0x0050E390 std::vector<std::basic_string<wchar_t,std::char_traits<wchar_t>,ECMemory::StringAllocator<wchar_t>>>::pop_back

// From
// src/Rendering/0x0050E440_Graphics_MaterialStateBuilderXML2_MaterialStateBuilderXML2.cpp
// FUNCTION: 0x0050E440
Graphics::MaterialStateBuilderXML2::~MaterialStateBuilderXML2()
{
}

// From
// src/Rendering/0x0050E4F0_Graphics_MaterialStateBuilderXML2_EndElement.cpp
// FUNCTION: 0x0050E4F0
inline void Graphics::MaterialStateBuilderXML2::EndElement(unsigned short *name)
{
    if (_wcsicmp((const wchar_t *)name, L"Meta") == 0)
    {
        unkB8 = 0;
    }
    else if (synch.target == 0)
    {
        lists.pop_back();
    }
    else
    {
        ECBase::PoolString *top = &lists.Back();
        bool bDev = String::EqualsNoCase(top, &ECBase::PoolString(L"DeviceState")) == 0;
        if (bDev)
        {
            synch.Get()->AddDeviceState(s24, s40);
        }
        bool bSam = String::EqualsNoCase(top, &ECBase::PoolString(L"SamplerState")) == 0;
        if (bSam)
        {
            synch.Get()->AddSamplerState(unkB0, s5c, s78, s94);
            unkB0 = FUN_004E13D0();
            s94.Assign(L"");
        }
        lists.pop_back();
        __pragma(inline_depth(0)) bool isEmpty = lists.empty();
        __pragma(inline_depth()) if (isEmpty == 1)
        {
            synch.Get()->Finalize();
            flag1C = 1;
        }
    }
}

// FUNCTION: 0x0050EC00 std::vector<std::basic_string<wchar_t,std::char_traits<wchar_t>,ECMemory::StringAllocator<wchar_t> >,std::allocator<std::basic_string<wchar_t,std::char_traits<wchar_t>,ECMemory::StringAllocator<wchar_t> > > >::push_back

// From
// src/Rendering/0x0050ED30_Graphics_MaterialStateBuilderXML2_MaterialStateBuilderXML2.cpp
// FUNCTION: 0x0050ED30
Graphics::MaterialStateBuilderXML2::MaterialStateBuilderXML2(XMLParser2::IXMLParser *parser, void *device)
    : synch(0), lists(0), deviceHandle(device), s24(), s40(), s5c(), s78(), s94()
{
    unkB0 = -1;
    XMLParser2::IXMLParser *src = parser;
    xmlParser = (void *)src->GetExpatParser();
    unkB8 = 0;
    XML_ParserReset(xmlParser, 0);
    XML_SetUserData(xmlParser, this);
    XML_SetElementHandler(xmlParser, (void *)XMLParser2::XMLBuilderBase::StartElementCallback,
                          (void *)XMLParser2::XMLBuilderBase::EndElementCallback);
    XML_SetCharacterDataHandler(xmlParser, (void *)XMLParser2::XMLBuilderBase::CharacterDataCallback);
}

// From
// src/Rendering/0x0050EE50_Graphics_MaterialStateBuilderXML2_StartElement.cpp
// FUNCTION: 0x0050EE50
void Graphics::MaterialStateBuilderXML2::StartElement(unsigned short *name, unsigned short **attrs)
{
    if (_wcsicmp((const wchar_t *)name, L"Meta") == 0)
    {
        unkB8 = 1;
        return;
    }
    Graphics::MaterialState *object = 0;
    lists.push_back(ECBase::PoolString((const wchar_t *)name, ECBase::PoolString::allocator_type()));
    if (_wcsicmp((const wchar_t *)name, L"MaterialState") == 0)
    {
        if (synch.target != 0)
        {
            return;
        }
        object = new Graphics::MaterialState(deviceHandle);
        synch = Multithreading::SynchSafePointer<MaterialState>(object);
        object->self.MakeWeak();
    }
    ReadAttributes(attrs);
}

// From
// src/Rendering/0x0050EFB0_Graphics_MaterialStateBuilderXML2_TakeResult.cpp
// FUNCTION: 0x0050EFB0
inline Multithreading::SynchSafePointer<Graphics::MaterialState> Graphics::MaterialStateBuilderXML2::TakeResult()
{
    if (flag1C == 0)
        return Multithreading::SynchSafePointer<MaterialState>(0);
    if (synch.target != 0)
    {
        Graphics::MaterialState *s = synch.Get();
        s->IsValid();
    }
    Multithreading::SynchSafePointer<MaterialState> local(synch);
    synch = (MaterialState *)0;
    flag1C = 0;
    return local;
}
