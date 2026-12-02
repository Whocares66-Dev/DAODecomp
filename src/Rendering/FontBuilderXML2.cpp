// The original translation unit of the object 0x0055D280..0x0055D770 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).
#define NOMINMAX

#include "GraphicsStructures/FontBuilderXML2.h"
#include "GraphicsStructures/Font.h"
#include "WideStringStream.h"

namespace std
{
template <> wistream &wistream::operator>>(float &);

template <> wistream &wistream::get(wchar_t &);

} // namespace std

int __fastcall FUN_004D29C0(std::wistream *);

namespace ECMemory
{
void operator_delete(void *p) throw();

}

namespace XMLParser2
{
namespace XMLBuilderBase
{
void StartElementCallback();

void EndElementCallback();

void CharacterDataCallback();

} // namespace XMLBuilderBase

} // namespace XMLParser2

extern "C" void __cdecl XML_SetUserData(void *parser, void *userData);

extern "C" void __cdecl XML_SetElementHandler(void *parser, void *start, void *end);

extern "C" void __cdecl XML_SetCharacterDataHandler(void *parser, void *handler);

extern "C" bool __cdecl XML_ParserReset(void *parser, void *encodingName);

struct ParserFactory
{
    virtual void *Slot0();
    virtual void *Slot1();
    virtual void *Create();
};

#include "IRoomLayout.h"
#include "Graphics/GraphicsDriver.h"
#include "Math/VectorUA4f.h"
#include <vector>
#include <string>
#include "GraphicsStructures/ObjectNode.h"
#include "Physics/PhysicsObject.h"
#include "Quaternion.h"
#include "GraphicsStructures/ObjectNodeEmitter.h"
#include "GraphicsStructures/ObjectNodeEmitterBlueprint.h"
#include "GraphicsStructures/Morph.h"

inline Graphics::IAnimatableNode::~IAnimatableNode()
{
}

inline Physics::ISimulatableNode::~ISimulatableNode()
{
}

template <> std::wstring &std::wstring::operator=(const std::wstring &);

template <> std::vector<GraphicsStructures::ObjectNode *>::vector(size_type);

template <> __declspec(nothrow) void std::vector<GraphicsStructures::ObjectNode *>::_Tidy();

template <>
__declspec(noinline) void std::vector<GraphicsStructures::ObjectNode *>::push_back(
    GraphicsStructures::ObjectNode *const &);

template <> std::vector<Math::Float4>::vector(size_type);

template <> __declspec(nothrow) void std::vector<Math::Float4>::_Tidy();

template <> void std::vector<Math::Float4>::push_back(const Math::Float4 &);

class OwnerSub
{
  public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0A();
    virtual void vf0B();
    virtual void vf0C();
    virtual void vf0D();
    virtual void vf0E();
    virtual void vf0F();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf1A();
    virtual void vf1B();
    virtual void vf1C();
    virtual void vf1D();
    virtual void vf1E();
    virtual void vf1F();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual unsigned char GetFlags();
};

class PhysicsActor
{
  public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf4C(void *other);
};

namespace GraphicsStructures
{
class VSlots
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C(void *visitor);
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
    virtual void vf38(void *visitor);
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70(void *visitor);
};

class Visitor
{
  public:
    int pad0[9];
    unsigned flags; // +0x24
};

} // namespace GraphicsStructures

extern ECBase::ECString g_emptyString;

struct MorphTmp
{
    float x, y, z, w;
};

__forceinline void CopyMatrix(Math::Matrix4x4f *d, const Math::Matrix4x4f *s)
{
    _mm_store_ps(&d->m00, _mm_load_ps(&s->m00));
    _mm_store_ps(&d->m10, _mm_load_ps(&s->m10));
    _mm_store_ps(&d->m20, _mm_load_ps(&s->m20));
    _mm_store_ps(&d->m30, _mm_load_ps(&s->m30));
}

// From
// src/Rendering/0x0055D280_GraphicsStructures_FontBuilderXML2_ReadAttributes.cpp
// FUNCTION: 0x0055D280
void GraphicsStructures::FontBuilderXML2::ReadAttributes(const wchar_t **attrs)
{
    int i = 0;
    const wchar_t *p = attrs[0];
    while (p != 0)
    {
        if (_wcsicmp(attrs[i], L"Spacing") == 0)
        {
            int v = _wtoi(attrs[i + 1]);
            font->SetLeftOffset(v);
        }
        i += 2;
        p = attrs[i];
    }
}

// From
// src/Rendering/0x0055D2D0_GraphicsStructures_FontBuilderXML2_CharacterData.cpp
// FUNCTION: 0x0055D2D0
void GraphicsStructures::FontBuilderXML2::CharacterData(const wchar_t *text, int count)
{
    if (insideMeta == 1)
        return;
    int n = characterCount + count;
    if ((unsigned)characterCapacity <= (unsigned)(n + 1))
    {
        unsigned int sz = (unsigned)(n * 2 + 2);
        if (sz < 0x1000)
            sz = 0x1000;
        wchar_t *dst = new wchar_t[sz];
        wchar_t *src = characterBuffer;
        characterCapacity = sz;
        if (src != 0)
        {
            memcpy(dst, src, characterCount * 2);
            ECMemory::operator_delete(characterBuffer);
        }
        characterBuffer = dst;
    }
    memcpy(characterBuffer + characterCount, text, count * 2);
    characterCount += count;
    characterBuffer[characterCount] = 0;
}

// From
// src/Rendering/0x0055D3A0_GraphicsStructures_FontBuilderXML2_TakeResult.cpp
// FUNCTION: 0x0055D3A0
void *GraphicsStructures::FontBuilderXML2::TakeResult()
{
    if (!resultReady)
        return 0;
    void *r = font;
    resultReady = false;
    font = 0;
    return r;
}

// From
// src/Rendering/0x0055D3C0_GraphicsStructures_FontBuilderXML2_FontBuilderXML2.cpp
// FUNCTION: 0x0055D3C0
GraphicsStructures::FontBuilderXML2::~FontBuilderXML2()
{
    ECMemory::operator_delete(characterBuffer);
}

// From
// src/Rendering/0x0055D450_GraphicsStructures_FontBuilderXML2_FontBuilderXML2.cpp
// FUNCTION: 0x0055D450
GraphicsStructures::FontBuilderXML2::FontBuilderXML2(void *parserFactory, void *sink)
    : font(static_cast<Font *>(sink)), items(0)
{
    resultReady = false;
    characterBuffer = 0;
    characterCount = 0;
    characterCapacity = 0;
    insideMeta = false;
    parser = ((ParserFactory *)parserFactory)->Create();
    XML_ParserReset(parser, 0);
    XML_SetUserData(parser, this);
    XML_SetElementHandler(parser, XMLParser2::XMLBuilderBase::StartElementCallback,
                          XMLParser2::XMLBuilderBase::EndElementCallback);
    XML_SetCharacterDataHandler(parser, XMLParser2::XMLBuilderBase::CharacterDataCallback);
}

// From
// src/Rendering/0x0055D520_GraphicsStructures_FontBuilderXML2_StartElement.cpp
// FUNCTION: 0x0055D520
void GraphicsStructures::FontBuilderXML2::StartElement(const wchar_t *name, const wchar_t **attrs)
{
    if (_wcsicmp(name, L"Meta") == 0)
    {
        insideMeta = true;
    }
    else
    {
        ECBase::ECString tmp(name);
        items.push_back(tmp);
        _wcsicmp(name, L"Font");
        ReadAttributes(attrs);
    }
}

// From
// src/Rendering/0x0055D5E0_GraphicsStructures_FontBuilderXML2_EndElement.cpp
// FUNCTION: 0x0055D5E0
void GraphicsStructures::FontBuilderXML2::EndElement(const wchar_t *name)
{
    if (_wcsicmp(name, L"Meta") == 0)
    {
        insideMeta = false;
        return;
    }
    ECBase::ECString *top = &items.Back();
    if (top->EqualsNoCase(L"Font") == 1)
    {
        wchar_t ch;
        WideStringStream input;
        std::wstringstream &ss = input.stream;
        wchar_t *text = characterBuffer;
        ss.clear();
        ss << text;
        float *start = (float *)(pad19 + 3);
        float *value = start;
        for (;;)
        {
            while (!input.AtEnd())
            {
                if (isdigit(FUN_004D29C0(&ss)) != 0 || (short)FUN_004D29C0(&ss) == 0x2e)
                    break;
                ss.get(ch);
            }
            if (input.AtEnd() == 1)
                break;
            ss >> *value;
            value = value + 1;
        }
        font->SetGlyphRects(start);
    }
    items.pop_back();
    resultReady = true;
}

// FUNCTION: 0x0055D760
void *GraphicsStructures::ObjectNode::GetName()
{
    return blueprint->GetAddress_0xC0();
}

template <>
__declspec(noinline) void std::vector<GraphicsStructures::ObjectNode *>::push_back(
    GraphicsStructures::ObjectNode *const &v)
{
    if (_Mylast != _Myend)
        *_Mylast++ = v;
    else
    {
        GraphicsStructures::ObjectNode *copy = v;
        _Insert_n(end(), 1, copy);
    }
}
