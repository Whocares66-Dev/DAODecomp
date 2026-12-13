#pragma once
#include <windows.h>
#include <vector>
#include "ECBase/ECString.h"
#include "Gff4/TemplateView.h"
#include "GraphicsStructures/XMLBuilder.h"

#include "XMLParser3000/XMLNodeBuilder.h"
#include "Gff4/FlatRef.h"

#include "Online/NameValueMap.h"
namespace GraphicsStructures
{
class MeshChunk;
class StreamDataXMLBuilder;
class VertexElement;
class MeshChunkXMLBuilder : public XMLBuilder, public XMLParser3000::XMLNodeBuilder
{
  public:
    virtual ~MeshChunkXMLBuilder();
    virtual void ReadAttributes(const wchar_t **);
    virtual void Finish();
    virtual void SetName(const ECBase::ECString &name);   // 0x0057F630
    virtual MeshChunk *TakeMeshChunk();                   // 0x0057F640
    virtual void AddStream(StreamDataXMLBuilder *stream); // 0x00580250
    virtual void ReadAttributes(Online::NameValueMap *);
    virtual XMLParser3000::XMLNodeBuilder *StartChildElement(const wchar_t *, Online::NameValueMap *);
    virtual bool EndChildElement(const wchar_t *, XMLParser3000::XMLNodeBuilder *, bool *);
    bool LogOptimization();
    void WriteBounds(const Math::Vector4f &boxMin, const Math::Vector4f &boxMax, const Math::Vector4f &sphere);
    void WriteVertexDeclarators(const VertexElement *, unsigned int);
    MeshChunkXMLBuilder(MeshChunk *meshChunk, Gff4::FlatRef flatRef, int chunkIndex, int indexBytes,
                        int vertexByteOffset, int startIndex); // 0x005800F0
    void WriteChunkHeader();
    MeshChunk *meshChunk;                        // +18
    ECBase::ECString name;                       // +1C
    unsigned int indexFormat;                    // +0x38
    std::vector<StreamDataXMLBuilder *> streams; // +0x3C
    unsigned int indexCount, vertexCount;
    int chunkIndex;   // +0x54
    char *vertexData; // +0x58
    char *indexData;  // +0x5C
    unsigned int primitiveType;
    int indexBytes;       // +0x64
    int vertexByteOffset; // +0x68
    int startIndex;       // +0x6C
    int optimizationMode;
    bool buildFailed;
    Gff4::FlatRef flatRef; // +78, includes the offset at +80
    bool allVertexStreamsInstanced;
};
} // namespace GraphicsStructures
