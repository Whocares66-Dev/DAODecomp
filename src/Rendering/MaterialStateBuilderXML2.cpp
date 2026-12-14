// The original translation unit of the object 0x0050D8F0..0x0050F070 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include "Graphics/MaterialStateBuilderXML2.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "Graphics/MaterialShader.h"
#include "Graphics/MaterialState.h"
#include "String/String.h"
#include "XMLParser2/ExpatApi.h"
#include "XMLParser2/XMLBuilderBase.h"
#include <limits>
#include <wchar.h>

// ECString.cpp provides the out-of-line PoolString assignment and constructor.
extern template ECBase::PoolString &ECBase::PoolString::assign(const wchar_t *, ECBase::PoolString::size_type);
extern template std::basic_string<wchar_t, std::char_traits<wchar_t>,
                                  ECMemory::StringAllocator<wchar_t> >::basic_string(const wchar_t *);

namespace Graphics
{
// FUNCTION: 0x0050D8F0
MaterialShader::MaterialShader(const ECBase::ECString *n, int kind) : name(*n)
{
    valid = 1;
    serial = s_nextSerial++;
    driver = D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver();
}

} // namespace Graphics

// FUNCTION: 0x00ACF2A0 `dynamic initializer for 'ECBase::ECDynArray<std::basic_string<wchar_t,std::char_traits<wchar_t>,ECMemory::StringAllocator<wchar_t> > >::s_default''
// FUNCTION: 0x00AD5B40 `dynamic atexit destructor for 'ECBase::ECDynArray<std::basic_string<wchar_t,std::char_traits<wchar_t>,ECMemory::StringAllocator<wchar_t> > >::s_default''
// FUNCTION: 0x0050D9B0 ECBase::ECDynArray<std::basic_string<wchar_t,std::char_traits<wchar_t>,ECMemory::StringAllocator<wchar_t> > >::Back

static inline bool EqualsPoolStr(const ECBase::PoolString *element, const ECBase::PoolString &name)
{
    return String::EqualsNoCase(element, &name) == 0;
}

// The two attribute checks below destroy the temporary inline, before applying the value.
static __forceinline bool EqualsPoolStr(const ECBase::PoolString *element, const wchar_t *name)
{
    return EqualsPoolStr(element, ECBase::PoolString(name));
}

// FUNCTION: 0x0050DDE0
void Graphics::MaterialStateBuilderXML2::ReadAttributes(const wchar_t **attrs)
{
    if (!synch.target)
        return;

    const ECBase::PoolString &element = elementStack.Back();
    for (int i = 0; attrs[i]; i += 2)
    {
        if (_wcsicmp(attrs[i], L"Name") == 0 || _wcsicmp(attrs[i], L"ID") == 0)
        {
            if (EqualsPoolStr(&element, ECBase::PoolString(L"MaterialState", 13)))
            {
                synch.Get()->SetName(ECBase::ECString(attrs[i + 1]));
            }
        }
        else if (_wcsicmp(attrs[i], L"State") == 0)
        {
            if (EqualsPoolStr(&element, ECBase::PoolString(L"DeviceState", 11)))
            {
                deviceStateName = ECBase::ECString(attrs[i + 1]);
            }
            else if (EqualsPoolStr(&element, ECBase::PoolString(L"SamplerState", 12)))
            {
                samplerStateName = ECBase::ECString(attrs[i + 1]);
            }
        }
        else if (_wcsicmp(attrs[i], L"Value") == 0)
        {
            if (EqualsPoolStr(&element, ECBase::PoolString(L"DeviceState", 11)))
            {
                deviceStateValue = ECBase::ECString(attrs[i + 1]);
            }
            else if (EqualsPoolStr(&element, L"SamplerState"))
            {
                samplerStateValue = ECBase::ECString(attrs[i + 1]);
            }
        }
        else if (_wcsicmp(attrs[i], L"Stage") == 0)
        {
            if (EqualsPoolStr(&element, L"SamplerState"))
            {
                samplerStage = _wtoi(attrs[i + 1]);
            }
        }
        else if (_wcsicmp(attrs[i], L"SamplerName") == 0)
        {
            if (EqualsPoolStr(&element, ECBase::PoolString(L"SamplerState")))
            {
                samplerName = ECBase::ECString(attrs[i + 1]);
            }
        }
    }
}

// FUNCTION: 0x0050E350 ECBase::ECDynArray<std::basic_string<wchar_t,std::char_traits<wchar_t>,ECMemory::StringAllocator<wchar_t> > >::~ECDynArray
// FUNCTION: 0x0050E390 std::vector<std::basic_string<wchar_t,std::char_traits<wchar_t>,ECMemory::StringAllocator<wchar_t>>>::pop_back

// FUNCTION: 0x0050E440
Graphics::MaterialStateBuilderXML2::~MaterialStateBuilderXML2()
{
}

// FUNCTION: 0x0050E4F0
void Graphics::MaterialStateBuilderXML2::EndElement(const wchar_t *name)
{
    if (_wcsicmp(name, L"Meta") == 0)
    {
        inMeta = false;
    }
    else if (synch.target == 0)
    {
        elementStack.pop_back();
    }
    else
    {
        const ECBase::PoolString &element = elementStack.Back();
        if (EqualsPoolStr(&element, ECBase::PoolString(L"DeviceState")))
        {
            synch.Get()->AddDeviceState(deviceStateName, deviceStateValue);
        }
        if (EqualsPoolStr(&element, ECBase::PoolString(L"SamplerState")))
        {
            synch.Get()->AddSamplerState(samplerStage, samplerStateName, samplerStateValue, samplerName);
            // GOG calls the inferred unsigned max at 0x0050E632 to clear the stage, then empty() at 0x0050E652.
#pragma inline_depth(0)
            samplerStage = (std::numeric_limits<unsigned int>::max)();
            samplerName.Assign(L"");
        }
        elementStack.pop_back();
        if (elementStack.empty() == true)
#pragma inline_depth()
        {
            synch.Get()->Finalize();
            hasResult = true;
        }
    }
}

// FUNCTION: 0x0050EC00 std::vector<std::basic_string<wchar_t,std::char_traits<wchar_t>,ECMemory::StringAllocator<wchar_t> >,std::allocator<std::basic_string<wchar_t,std::char_traits<wchar_t>,ECMemory::StringAllocator<wchar_t> > > >::push_back

// FUNCTION: 0x0050ED30
Graphics::MaterialStateBuilderXML2::MaterialStateBuilderXML2(XMLParser2::IXMLParser *parser, GraphicsDriver *device)
    : deviceHandle(device), samplerStage(-1), xmlParser(parser->GetExpatParser()), inMeta(false)
{
    XML_ParserReset(xmlParser, 0);
    XML_SetUserData(xmlParser, this);
    XML_SetElementHandler(xmlParser, XMLParser2::XMLBuilderBase::StartElementCallback,
                          XMLParser2::XMLBuilderBase::EndElementCallback);
    XML_SetCharacterDataHandler(xmlParser, XMLParser2::XMLBuilderBase::CharacterDataCallback);
}

// FUNCTION: 0x0050EE50
void Graphics::MaterialStateBuilderXML2::StartElement(const wchar_t *name, const wchar_t **attrs)
{
    if (_wcsicmp(name, L"Meta") == 0)
    {
        inMeta = true;
        return;
    }
    elementStack.push_back(ECBase::PoolString(name, ECBase::PoolString::allocator_type()));
    if (_wcsicmp(name, L"MaterialState") == 0)
    {
        if (synch.target != 0)
        {
            return;
        }
        MaterialState *object = new MaterialState(deviceHandle);
        synch = Multithreading::SynchSafePointer<MaterialState>(object);
        object->self.MakeWeak();
    }
    ReadAttributes(attrs);
}

// FUNCTION: 0x0050EFB0
Multithreading::SynchSafePointer<Graphics::MaterialState> Graphics::MaterialStateBuilderXML2::TakeResult()
{
    if (!hasResult)
        return Multithreading::SynchSafePointer<MaterialState>(0);
    if (synch.target != 0)
    {
        synch.Get()->IsValid();
    }
    Multithreading::SynchSafePointer<MaterialState> result(synch);
    synch = 0;
    hasResult = false;
    return result;
}
