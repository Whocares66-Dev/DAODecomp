#pragma once
// Drafted by tools/gen_headers.py for Renderer::FBEffectBuilderXML2: verify and
// fix; every line is from what matched files prove. sizeof 0x38 (structs.csv /
// matched files), 1 virtual slots own, 0 overrides.
#include "Core/ListQueue.h"
#include <vector>
#include <stddef.h>
namespace XMLParser2 { class IXMLParser; }
namespace Renderer
{
class FrameBufferEffect;
class FrameBufferFilter;
class FrameBufferResource;
class FrameBufferStage;
} // namespace Renderer

namespace Renderer
{
class FBEffectBuilderXML2
{
  public:
    virtual ~FBEffectBuilderXML2(); // new slot 0, 0x00469940
    static void __cdecl CharacterDataHandler(void *userData, wchar_t *text,
                                             int length); // 0x00469CA0
    static void __cdecl EndElementHandler(Renderer::FBEffectBuilderXML2 *userData,
                                          wchar_t *name); // 0x0046A1B0
    FBEffectBuilderXML2(XMLParser2::IXMLParser *parser,
                        std::vector<FrameBufferEffect *> *out);   // 0x0046A360
    void OnCharacterData(wchar_t *text, int length);              // 0x00469BA0
    void OnEndElement(wchar_t *element);                          // 0x00469CC0
    void OnStartElement(wchar_t *element, wchar_t **attrs);       // 0x0046A1C0
    int PopState();                                               // 0x004698F0
    void PushState(int state);                                    // 0x00469960
    void ReadElementAttributes(wchar_t **attrs);                  // 0x00469E60
    void StartResourceElement(wchar_t *element, wchar_t **attrs); // 0x00469980
    bool StripHashComment(wchar_t *text);                         // folded with 0x00472580
    static void __cdecl StartElementHandler(void *userData, wchar_t *name,
                                            wchar_t **attrs); // 0x0046A340

    void *expat;                              // +0x4
    int parseState;                           // +0x8
    int stateValue;                           // +0xC
    Core::ListQueue<int> items;               // +0x10
    std::vector<FrameBufferEffect *> *outVec; // +0x20
    int counter;                              // +0x24
    FrameBufferEffect *effect;                // +0x28
    FrameBufferResource *resource;            // +0x2C
    FrameBufferStage *stage;                  // +0x30
    FrameBufferFilter *filter;                // +0x34
};
} // namespace Renderer
typedef char Renderer__FBEffectBuilderXML2_off_expat[offsetof(Renderer::FBEffectBuilderXML2, expat) == 0x4 ? 1 : -1];
typedef char
    Renderer__FBEffectBuilderXML2_off_parseState[offsetof(Renderer::FBEffectBuilderXML2, parseState) == 0x8 ? 1 : -1];
typedef char
    Renderer__FBEffectBuilderXML2_off_stateValue[offsetof(Renderer::FBEffectBuilderXML2, stateValue) == 0xC ? 1 : -1];
typedef char Renderer__FBEffectBuilderXML2_off_items[offsetof(Renderer::FBEffectBuilderXML2, items) == 0x10 ? 1 : -1];
typedef char Renderer__FBEffectBuilderXML2_off_outVec[offsetof(Renderer::FBEffectBuilderXML2, outVec) == 0x20 ? 1 : -1];
typedef char
    Renderer__FBEffectBuilderXML2_off_counter[offsetof(Renderer::FBEffectBuilderXML2, counter) == 0x24 ? 1 : -1];
typedef char Renderer__FBEffectBuilderXML2_off_effect[offsetof(Renderer::FBEffectBuilderXML2, effect) == 0x28 ? 1 : -1];
typedef char
    Renderer__FBEffectBuilderXML2_off_resource[offsetof(Renderer::FBEffectBuilderXML2, resource) == 0x2C ? 1 : -1];
typedef char Renderer__FBEffectBuilderXML2_off_stage[offsetof(Renderer::FBEffectBuilderXML2, stage) == 0x30 ? 1 : -1];
typedef char Renderer__FBEffectBuilderXML2_off_filter[offsetof(Renderer::FBEffectBuilderXML2, filter) == 0x34 ? 1 : -1];
typedef char Renderer__FBEffectBuilderXML2_size[sizeof(Renderer::FBEffectBuilderXML2) == 0x38 ? 1 : -1];
