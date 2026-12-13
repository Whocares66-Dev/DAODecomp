#pragma once
// Drafted by tools/gen_headers.py for Renderer::FBEffectBuilderXML2: verify and
// fix; every line is from what matched files prove. sizeof 0x38 (structs.csv /
// matched files), 1 virtual slots own, 0 overrides.
#include "XMLParser2/ExpatApi.h"
#include "Core/ListQueue.h"
#include <vector>
#include <stddef.h>
namespace XMLParser2
{
class IXMLParser;
}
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
    static void XMLCALL CharacterDataHandler(void *userData, const XML_Char *text,
                                             int length); // 0x00469CA0
    static void XMLCALL EndElementHandler(void *userData,
                                          const XML_Char *name); // 0x0046A1B0
    FBEffectBuilderXML2(XMLParser2::IXMLParser *parser,
                        std::vector<FrameBufferEffect *> *out);               // 0x0046A360
    void OnCharacterData(const wchar_t *text, int length);                    // 0x00469BA0
    void OnEndElement(const wchar_t *element);                                // 0x00469CC0
    void OnStartElement(const wchar_t *element, const wchar_t **attrs);       // 0x0046A1C0
    int PopState();                                                           // 0x004698F0
    void PushState(int state);                                                // 0x00469960
    void ReadElementAttributes(const wchar_t **attrs);                        // 0x00469E60
    void StartResourceElement(const wchar_t *element, const wchar_t **attrs); // 0x00469980
    bool StripHashComment(wchar_t *text);                                     // folded with 0x00472580
    static void XMLCALL StartElementHandler(void *userData, const XML_Char *name,
                                            const XML_Char **attrs); // 0x0046A340

    XML_Parser expat;                         // +0x4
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
