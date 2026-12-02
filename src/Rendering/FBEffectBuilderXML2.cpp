#include "ECMemory/StringAllocator.h"
#include <string>

// Keep the pool string copy out of line when constructing the filter material.
typedef std::basic_string<wchar_t, std::char_traits<wchar_t>, ECMemory::StringAllocator<wchar_t> > EffectString;
template <>
std::basic_string<wchar_t, std::char_traits<wchar_t>, ECMemory::StringAllocator<wchar_t> >::basic_string(
    const EffectString &);

#include "Renderer/FBEffectBuilderXML2.h"
#include "ECStack.h"
#include "Renderer/FrameBufferEffect.h"
#include "Renderer/FrameBufferStage.h"
#include "Renderer/FrameBufferFilter.h"
#include "XMLParser2/IXMLParser.h"
#include "XMLParser2/ExpatApi.h"
#include "dao_vc8_intrin.h"
#include "Renderer/FrameBufferResource.h"
#include "ECBase/ECString.h"
#include <wchar.h>

template <> void std::list<int>::push_back(const int &);
template <> std::pair<std::list<int>::iterator, bool>::pair();
template <> void std::vector<Renderer::FrameBufferEffect *>::push_back(Renderer::FrameBufferEffect *const &);

extern ECBase::ECString g_emptyString;

namespace Renderer
{
FrameBufferResource *__cdecl CreateFrameBufferResource(const wchar_t *name, int kind);
bool __stdcall StripHashComment(wchar_t *text);
bool __cdecl FBParseFilterLine(void *effect, void *filter, wchar_t *line);
unsigned char g_readCinematicsElements;
int __cdecl ParseFBEffectEvent(const wchar_t *eventName);
void __cdecl QueueFBEffectRequest(FrameBufferEffect *owner, const ECBase::ECString &file,
                                  const ECBase::ECString &effect);
} // namespace Renderer

template <class T> T *ECStack<T>::Top(Cursor *cursor)
{
    if (this->empty())
    {
        cursor->second = false;
        return &this->unkC;
    }
    cursor->first = this->end();
    --cursor->first;
    cursor->second = true;
    return &*cursor->first;
}

// FUNCTION: 0x00469870 ECStack<int>::Top
template int *ECStack<int>::Top(Cursor *cursor);

// FUNCTION: 0x004698E0
Renderer::FBEffectBuilderXML2::~FBEffectBuilderXML2()
{
}

// FUNCTION: 0x004698F0
int Renderer::FBEffectBuilderXML2::PopState()
{
    --counter;
    if (!items.empty())
    {
        int previous = items.PopBack();
        ECStack<int>::Cursor cursor;
        // The exe passes the same list storage to the stack cursor accessor.
        stateValue = *reinterpret_cast<ECStack<int> &>(items).Top(&cursor);
        return previous;
    }
    return 10;
}

// FUNCTION: 0x00469960
void Renderer::FBEffectBuilderXML2::PushState(int state)
{
    stateValue = state;
    items.push_back(state);
    counter = counter + 1;
}

// From
// src/Rendering/0x00469980_Renderer_FBEffectBuilderXML2_StartResourceElement.cpp
// FUNCTION: 0x00469980
void Renderer::FBEffectBuilderXML2::StartResourceElement(wchar_t *element, wchar_t **attrs)
{
    if (!element || !attrs)
        return;
    int st = stateValue;
    if (st != 4)
        return;
    if (_wcsicmp(attrs[0], L"id") != 0)
    {
        int s = 10;
        stateValue = s;
        items.push_back(s);
        ++counter;
        field8 = 3;
        return;
    }
    int kind;
    if (_wcsicmp(element, L"target") == 0)
    {
        kind = 0;
        goto create;
    }
    while (element != 0)
    {
        if (_wcsicmp(element, L"float") == 0)
        {
            kind = 3;
            break;
        }
        if (_wcsicmp(element, L"vector4f") == 0)
        {
            kind = 4;
            break;
        }
        if (_wcsicmp(element, L"runtime") == 0)
        {
            kind = 5;
            break;
        }
        if (_wcsicmp(element, L"requires") == 0)
        {
            if (_wcsicmp(attrs[2], L"effectid") == 0 && attrs[3])
            {
                QueueFBEffectRequest(effect, attrs[1], attrs[3]);
            }
            else
            {
                PushState(10);
                field8 = 3;
            }
            return;
        }
        if (_wcsicmp(element, L"backbuffer") == 0)
        {
            kind = 1;
            break;
        }
        PushState(10);
        field8 = 2;
        return;
    }
create:
    resource = CreateFrameBufferResource(attrs[1], kind);
    if (!resource)
    {
        PushState(10);
        field8 = 2;
        return;
    }
    for (int i = 2; attrs[i]; i += 2)
    {
        resource->SetAttribute(attrs[i], attrs[i + 1]);
    }
}

// FUNCTION: 0x00469BA0
void Renderer::FBEffectBuilderXML2::OnCharacterData(wchar_t *text, int length)
{
    static wchar_t s_text[512];
    if (stateValue != 10 && stateValue != 11 && stateValue == 7)
    {
        int i = 0;
        if (effect == 0 || filter == 0)
        {
            length = 10;
            stateValue = 10;
            items.push_back(length);
            counter = counter + 1;
            field8 = 1;
            return;
        }
        i = 0;
        do
        {
            wchar_t c = text[i];
            if (c != 9 && c != 10 && c != 0x20)
            {
                int count = (length - i) * 2;
                if (count >= 0x200)
                    count = 0x1fe;
                memcpy(s_text, text + i, count);
                s_text[count / 2] = 0;
                // This caller passes the builder in ECX as well as the text on the
                // stack.
                typedef bool(__thiscall * StripComment)(FBEffectBuilderXML2 *, wchar_t *);
                if (reinterpret_cast<StripComment>(&StripHashComment)(this, s_text) != true)
                    return;
                if (FBParseFilterLine(effect, filter, s_text))
                    return;
                PushState(10);
                field8 = 5;
                return;
            }
            i = i + 1;
        } while (i < length);
    }
}

// From
// src/Rendering/0x00469CA0_Renderer_FBEffectBuilderXML2_CharacterDataHandler.cpp
// FUNCTION: 0x00469CA0
void __cdecl Renderer::FBEffectBuilderXML2::CharacterDataHandler(void *userData, wchar_t *text, int length)
{
    ((FBEffectBuilderXML2 *)userData)->OnCharacterData(text, length);
}

namespace Renderer
{
static __forceinline bool EndChild(FBEffectBuilderXML2 &builder, wchar_t *element)
{
    if (_wcsicmp(element, L"Resources") == 0 || _wcsicmp(element, L"implementation") == 0)
    {
        builder.PopState();
        _ReadBarrier();
        return true;
    }

    if (_wcsicmp(element, L"stage") == 0)
    {
        if (builder.stage && builder.effect && builder.stage->filtersDirty)
        {
            builder.effect->AddStage(builder.stage);
            builder.stage = 0;
            builder.PopState();
            _ReadWriteBarrier();
            return true;
        }
    }
    else if (_wcsicmp(element, L"filter") == 0)
    {
        if (builder.filter && builder.effect && builder.filter->enabled)
        {
            builder.stage->AddFilter(builder.filter);
            builder.filter = 0;
            builder.PopState();
            _ReadBarrier();
            return true;
        }
    }
    else
    {
        return false;
    }

    builder.PushState(10);
    builder.field8 = 6;
    return true;
}
} // namespace Renderer

// FUNCTION: 0x00469CC0
void Renderer::FBEffectBuilderXML2::OnEndElement(wchar_t *element)
{
    int state = stateValue;
    if (state == 10)
        return;

    if (_wcsicmp(element, L"Effect") == 0)
    {
        if (!effect)
        {
            int errorState = 10;
            stateValue = errorState;
            items.push_back(errorState);
            ++counter;
            field8 = 6;
            return;
        }
        effect->SetEnabled(false);
        outVec->push_back(effect);
        effect = 0;
        PopState();
        _ReadWriteBarrier();
        return;
    }

    if (state != 11)
    {
        if (EndChild(*this, element))
            return;
        if (stateValue == 4)
        {
            PopState();
            if (resource)
            {
                resource->Create();
                if (!resource->dirty)
                {
                    PushState(10);
                    field8 = 6;
                    return;
                }
                effect->AddResource(resource);
                resource = 0;
                _WriteBarrier();
            }
        }
    }
    _WriteBarrier();
}

// FUNCTION: 0x00469E60
void Renderer::FBEffectBuilderXML2::ReadElementAttributes(wchar_t **attrs)
{
    if (stateValue == 10)
    {
        return;
    }
    switch (stateValue)
    {
    case 1:
        if (_wcsicmp(attrs[0], L"id") == 0)
        {
            effect = FrameBufferEffect::Create(attrs[1]);
        }
        else
        {
            int errorState = 10;
            stateValue = 10;
            items.push_back(errorState);
            ++counter;
            field8 = 4;
        }
        if (effect != 0 && attrs[2] != 0)
        {
            int i = 2;
            do
            {
                if (_wcsicmp(attrs[i], L"layer") == 0)
                {
                    effect->layer = _wtoi(attrs[i + 1]);
                }
                if (_wcsicmp(attrs[i], L"domain") == 0 && _wcsicmp(attrs[i + 1], L"cinematics") == 0 &&
                    g_readCinematicsElements == 0)
                {
                    PushState(0xb);
                }
                if (_wcsicmp(attrs[i], L"minlod") == 0)
                {
                    effect->minLod = _wtoi(attrs[i + 1]);
                }
                if (_wcsicmp(attrs[i], L"availability") == 0)
                {
                    int availability = _wtoi(attrs[i + 1]);
                    bool available = availability > 0;
                    effect->availability88 = available;
                }
                i = i + 2;
            } while (attrs[i] != 0);
        }
        return;
    case 6:
        if (_wcsicmp(attrs[0], L"id") == 0 && attrs[2] != 0 && _wcsicmp(attrs[2], L"event") == 0)
        {
            goto buildStage;
        }
        {
            int errorState = 10;
            stateValue = 10;
            items.push_back(errorState);
            ++counter;
            field8 = 4;
        }
        return;
    case 7:
        if (attrs[0] != 0 && _wcsicmp(attrs[0], L"id") == 0)
        {
            goto buildFilter;
        }
        {
            int errorState = 10;
            stateValue = 10;
            items.push_back(errorState);
            ++counter;
            field8 = 4;
        }
        return;
    default:
        return;
    }
buildStage: {
    ECBase::ECString stageName(attrs[1]);
    stage = new FrameBufferStage(stageName, ParseFBEffectEvent(attrs[3]));
    return;
}

buildFilter:
    ECBase::ECString name(attrs[1]);
    ECBase::ECString material(static_cast<const ECBase::PoolString &>(g_emptyString));
    if (attrs[2] != 0)
    {
        for (int i = 2; i < 5; i += 2)
        {
            if (_wcsicmp(attrs[i], L"material") == 0)
            {
                material.Assign(attrs[i + 1]);
                break;
            }
        }
    }
    filter = new FrameBufferFilter(&name, &material);
}

// From
// src/Rendering/0x0046A1B0_Renderer_FBEffectBuilderXML2_EndElementHandler.cpp
// FUNCTION: 0x0046A1B0
void __cdecl Renderer::FBEffectBuilderXML2::EndElementHandler(void *userData, wchar_t *name)
{
    ((Renderer::FBEffectBuilderXML2 *)userData)->OnEndElement(name);
}

// FUNCTION: 0x0046A1C0
void Renderer::FBEffectBuilderXML2::OnStartElement(wchar_t *element, wchar_t **attrs)
{
    if (stateValue == 10 || stateValue == 11)
        return;
    if (_wcsicmp(element, L"Effect") == 0)
    {
        if (stateValue == 0 && !effect)
        {
            PushState(1);
            ReadElementAttributes(attrs);
        }
        else
        {
            int errorState = 10;
            stateValue = errorState;
            items.push_back(errorState);
            ++counter;
            field8 = 2;
        }
    }
    else if (_wcsicmp(element, L"Resources") == 0)
    {
        if (stateValue == 1 && effect)
        {
            PushState(3);
        }
        else
        {
            PushState(10);
            field8 = 2;
        }
    }
    else if (_wcsicmp(element, L"implementation") == 0)
    {
        if (stateValue == 1)
        {
            PushState(5);
        }
        else
        {
            PushState(10);
            field8 = 2;
        }
    }
    else if (_wcsicmp(element, L"stage") == 0)
    {
        if (stateValue == 5 && !stage)
        {
            PushState(6);
            ReadElementAttributes(attrs);
        }
        else
        {
            PushState(10);
            field8 = 2;
        }
    }
    else if (_wcsicmp(element, L"filter") == 0)
    {
        if (stateValue == 6 && !filter)
        {
            PushState(7);
            ReadElementAttributes(attrs);
        }
        else
        {
            PushState(10);
            field8 = 2;
        }
    }
    else if (stateValue == 3)
    {
        if (!resource && effect)
        {
            PushState(4);
            StartResourceElement(element, attrs);
        }
        else
        {
            PushState(10);
            field8 = 2;
        }
    }
}

// From
// src/Rendering/0x0046A340_Renderer_FBEffectBuilderXML2_StartElementHandler.cpp
// FUNCTION: 0x0046A340
void __cdecl Renderer::FBEffectBuilderXML2::StartElementHandler(void *userData, wchar_t *name, wchar_t **attrs)
{
    ((FBEffectBuilderXML2 *)userData)->OnStartElement(name, attrs);
}

// FUNCTION: 0x0046A360
Renderer::FBEffectBuilderXML2::FBEffectBuilderXML2(void *parser, std::vector<FrameBufferEffect *> *out) : items(0)
{
    counter = 0;
    expat = reinterpret_cast<void *>(static_cast<XMLParser2::IXMLParser *>(parser)->GetExpatParser());
    outVec = out;
    field8 = 0;
    effect = 0;
    resource = 0;
    stage = 0;
    filter = 0;
    // The initial state occupies the parser argument slot after the handle is
    // saved.
    parser = 0;
    stateValue = 0;
    items.push_back(reinterpret_cast<const int &>(parser));
    ++counter;
    XML_ParserReset(expat, 0);
    XML_SetUserData(expat, this);
    XML_SetElementHandler(expat, StartElementHandler, EndElementHandler);
    XML_SetCharacterDataHandler(expat, CharacterDataHandler);
}
