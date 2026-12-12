#pragma once
#include "GraphicsStructures/DeclUsage.h"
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
    virtual void SetUsage(DeclUsage value)
    {
        usage = value;
    } // slot 5, folded at 0x0081CDD0
    virtual bool HasSemantic();          // new slot 6, matched, 0x00587350
    virtual void SetDataType(int value); // slot 7, folded at 0x00747B70
    virtual int GetDataType();           // slot 8, folded at 0x009601A0
    virtual bool IsIndexData();          // slot 9, folded at 0x00507270
    virtual void SetVertexData(char *p)
    {
        vertexData = p;
    } // slot 10, folded at 0x005552B0
    virtual void SetElementCount(int value);          // slot 11, folded at 0x0057F620
    virtual int GetElementCount();                    // new slot 12, matched, 0x004F6A80
    virtual void SetStride(int value);                // slot 13, folded at 0x0054F750
    virtual int GetStride();                          // slot 14, folded at 0x0055CBD0
    virtual int GetIndexCount();                      // slot 15, folded at 0x004431A0
    virtual void SetIndexCount(int value);            // slot 16, folded at 0x00747B90
    virtual void SetIndexType(int indexType);         // new slot 17, matched, 0x00587250
    virtual int GetIndexType();                       // slot 18, folded at 0x00A53690
    virtual void SetPrimitiveType(int primitiveType); // new slot 19, matched, 0x00587260
    virtual int GetPrimitiveType();                   // slot 20, folded at 0x00870300
    virtual char *TakeVertexData();                   // new slot 21, matched, 0x00587360
    virtual char *GetVertexData();       // new slot 22, matched, 0x004ECF70 (folded with G2DA::GetColumnCount)
    virtual int GetDataSize();           // slot 23, folded at 0x004F6A90
    virtual void AddDataSize(int bytes); // new slot 24, matched, 0x00587370
    virtual DeclUsage GetUsage();        // slot 25, folded at 0x0086A210
    virtual void SetLooping();           // new slot 26, matched, 0x00587270
    virtual bool IsLooping();            // new slot 27, matched, 0x00587380
    virtual void SetFrequency(int value)
    {
        frequency = value;
    } // slot 28, folded at 0x00424090
    virtual int GetFrequency();                   // new slot 29, matched, 0x00587390
    virtual void SetInstanced();                  // new slot 30, matched, 0x00587280
    virtual bool IsInstanced();                   // new slot 31, matched, 0x005873A0
    virtual void SetVertexCount(int value);       // new slot 32, matched, 0x005873B0
    virtual int GetVertexCount();                 // slot 33, folded getter at 0x00874E40
    virtual void EndElement(const wchar_t *name); // override slot 5 of the table
                                                  // at +8, matched, 0x00586B20
    int ParseDataType(const wchar_t *name);
    DeclUsage ParseUsage(const wchar_t *name);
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
    DeclUsage usage;                          // +0x1C ParseUsage(Semantic); SetUsage/GetUsage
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
