#pragma once
#include <stdlib.h>
#include <wchar.h>
#include <xutility>
#include "XMLParser3000/XMLNodeBuilder.h"
#include "GraphicsStructures/XMLBuilder.h"

#include "Online/NameValueMap.h"
namespace Graphics
{
class GraphicsDriver;
}
namespace ECBase
{
class ECString;
}

namespace GraphicsStructures
{
int __cdecl ParseVertexElement(const wchar_t *text, int declType, void *out);
int __cdecl ParseIndexList(const wchar_t *text, int indexType, void *out);

class StreamDataXMLBuilder : public GraphicsStructures::XMLBuilder, public XMLParser3000::XMLNodeBuilder
{
  public:
    virtual ~StreamDataXMLBuilder();                         // slot 0, 0x00587610
    virtual void ReadAttributes(const wchar_t **attributes); // override slot 1, matched, 0x00587440
    virtual void Finish();                                   // override slot 2, matched, 0x00586F20
    virtual void SetIsIndexData();                           // new slot 3, matched, 0x00587230
    virtual void SetHasSemantic();                           // new slot 4, matched, 0x00587240
    virtual void SetUsage(int value)
    {
        usage = value;
    } /* new slot 5, not yet matched */
    virtual bool HasSemantic();          // new slot 6, matched, 0x00587350
    virtual void SetDataType(int value); /* new slot 7, not yet matched */
    virtual int GetDataType();           /* new slot 8, not yet matched */
    virtual bool IsIndexData();          // new slot 9
    virtual void SetVertexData(char *p)
    {
        vertexData = p;
    } /* new slot 10, not yet matched */
    virtual void SetElementCount(int value);          /* new slot 11, not yet matched */
    virtual int GetElementCount();                    // new slot 12, matched, 0x004F6A80
    virtual void SetStride(int value);                /* new slot 13, not yet matched */
    virtual int GetStride();                          /* new slot 14, not yet matched */
    virtual int GetIndexCount();                      /* new slot 15, not yet matched */
    virtual void SetIndexCount(int value);            /* new slot 16, not yet matched */
    virtual void SetIndexType(int indexType);         // new slot 17, matched, 0x00587250
    virtual int GetIndexType();                       /* new slot 18, not yet matched */
    virtual void SetPrimitiveType(int primitiveType); // new slot 19, matched, 0x00587260
    virtual int GetPrimitiveType();                   /* new slot 20, not yet matched */
    virtual char *TakeVertexData();                   // new slot 21, matched, 0x00587360
    virtual char *GetVertexData();       // new slot 22, matched, 0x004ECF70 (folded with G2DA::GetColumnCount)
    virtual int GetDataSize();           /* new slot 23, not yet matched */
    virtual void AddDataSize(int bytes); // new slot 24, matched, 0x00587370
    virtual int GetUsage();              /* new slot 25, not yet matched */
    virtual void SetLooping();           // new slot 26, matched, 0x00587270
    virtual bool IsLooping();            // new slot 27, matched, 0x00587380
    virtual void SetFrequency(int value)
    {
        frequency = value;
    } /* new slot 28, not yet matched */
    virtual int GetFrequency();                   // new slot 29, matched, 0x00587390
    virtual void SetInstanced();                  // new slot 30, matched, 0x00587280
    virtual bool IsInstanced();                   // new slot 31, matched, 0x005873A0
    virtual void SetVertexCount(int value);       // new slot 32, matched, 0x005873B0
    virtual int GetVertexCount();                 // slot 33, folded getter at 0x00874E40
    virtual void EndElement(const wchar_t *name); // override slot 5 of the table
                                                  // at +8, matched, 0x00586B20
    int ParseDataType(const wchar_t *name);
    int ParseUsage(const wchar_t *name);
    void ChooseCompactFormat();
    int ParsePrimitiveType(const wchar_t *name);
    int ParseIndexFormat(const wchar_t *name);
    static void SetFullPrecisionFromMeshName(ECBase::ECString *resourceName);
    static bool s_fullPrecisionPositions;
    static void SetFullPrecisionPositions(bool enabled);
    static void ClearFullPrecisionPositions();
    StreamDataXMLBuilder(Online::NameValueMap *);
    StreamDataXMLBuilder();
    bool isIndexData; // +0x18 Semantic="Indices" (SetIsIndexData)
    bool hasSemantic; // +0x19 any other Semantic (SetHasSemantic)
    char unk1A, unk1B;
    int usage;                                // +0x1C ParseUsage(Semantic); SetUsage/GetUsage
    int dataType;                             // +0x20 ParseDataType(Type); SetDataType/GetDataType
    int elementCount;                         // +0x24 ElementCount; SetElementCount/GetElementCount
    int stride;                               // +0x28 vertex element size (Finish); SetStride/GetStride
    char *vertexData;                         // +0x2C the parsed buffer; TakeVertexData
    int indexCount;                           // +0x30 IndexCount; SetIndexCount/GetIndexCount
    int indexType;                            // +0x34 ParseIndexFormat(IndexType); SetIndexType/GetIndexType
    int primitiveType;                        // +0x38 ParsePrimitiveType(PrimitiveType)
    int dataSize;                             // +0x3C bytes parsed so far (AddDataSize)
    wchar_t *text;                            // +0x40 the element's character data (MeshBuilderXML2 appends)
    int textLength;                           // +0x44 characters in text
    int textCapacity;                         // +0x48 characters allocated for text
    Graphics::GraphicsDriver *graphicsDevice; // +0x4C
    bool isLooping;                           // +0x50 Looping
    char unk51;                               // +0x51
    char unk52;                               // +0x52
    char unk53;                               // +0x53
    int frequency;                            // +0x54 Frequency
    bool isInstanced;                         // +0x58 Instance
    char isEmpty;                             // +0x59 Finish: no elements and no indices
    char unk5A;                               // +0x5A
    char unk5B;                               // +0x5B
    int vertexCount; // +0x5C the chunk's largest vertex element count; an index stream below 0x10000 goes 16-bit
    char keepFormat; // +0x60 nonzero: ChooseCompactFormat keeps the format
};
} // namespace GraphicsStructures
