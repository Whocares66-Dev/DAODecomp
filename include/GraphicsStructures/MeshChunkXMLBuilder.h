#pragma once
#include <windows.h>
#include <vector>
#include "ECBase/ECString.h"
#include "Gff4/TemplateView.h"
#include "GraphicsStructures/XMLBuilder.h"

#include "XMLParser3000/XMLNodeBuilder.h"
#include "Gff4/FlatRef.h"

namespace Online
{
class NameValueMap;
}
namespace GraphicsStructures
{
class MeshChunk;
class StreamDataXMLBuilder;
} // namespace GraphicsStructures
struct StreamList
{
    unsigned int indexFormat;
    std::vector<GraphicsStructures::StreamDataXMLBuilder *> ids;
    StreamList() : indexFormat(1)
    {
    }
};
struct S3
{
    int a, b, c;
};
namespace GraphicsStructures
{
class StreamDataXMLBuilder;
enum DeclType
{
    DECLTYPE_FORCE_DWORD = 0x7fffffff
};
enum DeclUsage
{
    DECLUSAGE_FORCE_DWORD = 0x7fffffff
};
struct VertexDeclarator
{
    unsigned int stream, offset;
    DeclType type;
    DeclUsage usage;
    unsigned int usageIndex, method;
};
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
    virtual void *StartChildElement(const wchar_t *, Online::NameValueMap *);
    virtual bool EndChildElement(const wchar_t *, XMLParser3000::XMLNodeBuilder *, bool *);
    bool LogOptimization();
    void WriteBounds(const Math::Vector4f &boxMin, const Math::Vector4f &boxMax, const Math::Vector4f &sphere);
    void WriteVertexDeclarators(const VertexDeclarator *, unsigned int);
    MeshChunkXMLBuilder(MeshChunk *meshChunk, Gff4::FlatRef flatRef, int index, int a, int b, int c); // 0x005800F0
    void WriteChunkHeader();
    MeshChunk *meshChunk;  // +18
    ECBase::ECString name; // +1C
    StreamList streams;    // +38
    unsigned int indexCount, vertexCount;
    int a5Field;
    char *buf58;
    char *buf5c;
    unsigned int primitiveType;
    S3 s3;
    int optimizationMode;
    bool buildFailed;
    Gff4::FlatRef flatRef; // +78, includes the offset at +80
    bool allVertexStreamsInstanced;
};
} // namespace GraphicsStructures
