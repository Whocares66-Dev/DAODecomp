#pragma once
#include <windows.h>
#define wstring internal_wstring
#include <vector>
#undef wstring
#include "Gff4/TemplateView.h"

namespace std {
struct wstring {
    wchar_t buf[8]; int size; int res; int extra;
    wstring(); wstring(const wchar_t*); ~wstring();
    wstring& operator=(const wstring&);
};
}
namespace XMLParser3000 {
class XMLNodeBuilder {
public:
    XMLNodeBuilder();
    virtual ~XMLNodeBuilder();
    virtual void ReadAttributes(void*);
    virtual void* StartChildElement(const wchar_t*, void*);
    virtual bool EndChildElement(const wchar_t*, void*, bool*);
    virtual void AppendText(void*, int);
    virtual void EndElement(const wchar_t*);
    int pad[3];
};
}
namespace Gff4 {
class FlatFile;
class FlatRef {
public:
    FlatFile* file;
    volatile unsigned int index;
    FlatRef() {}
    FlatRef(const FlatRef& o) : file(o.file), index(o.index) {}
    void* GetFieldRefById(void*, unsigned int);
    TemplateView* GetTemplateView(void*);
    void SetVector4Field(void*, const float*);
    void SetStringField(unsigned int, void*);
    void SetDwordField(void*, const unsigned int*);
    void SetDwordField(void*, const unsigned int&);
    void SetOffsetField(void*, unsigned int);
    void* Set(unsigned int, unsigned int, unsigned int);
};
}
class ChunkElement { public: virtual ~ChunkElement(); };
struct StreamList {
    unsigned int unk0;
    std::vector<ChunkElement*> ids;
    StreamList() : unk0(1) {}
};
struct S3 { int a,b,c; };
namespace GraphicsStructures {
class XMLBuilder {
public:
    XMLBuilder() : field4(2) {}
    virtual ~XMLBuilder() {}
    virtual void ReadAttributes(const wchar_t**) = 0;
    virtual void Finish() = 0;
    int field4;
};
class StreamDataXMLBuilder {
public:
    int pad0[25];
    StreamDataXMLBuilder(void*);
    ~StreamDataXMLBuilder();
};
enum DeclType { DECLTYPE_FORCE_DWORD=0x7fffffff };
enum DeclUsage { DECLUSAGE_FORCE_DWORD=0x7fffffff };
struct VertexDeclarator {
    unsigned int stream, offset;
    DeclType type; DeclUsage usage;
    unsigned int usageIndex, method;
};
class MeshChunkXMLBuilder : public XMLBuilder, public XMLParser3000::XMLNodeBuilder {
public:
    virtual ~MeshChunkXMLBuilder();
    virtual void ReadAttributes(const wchar_t**);
    virtual void Finish();
    virtual void vf0C(const std::wstring&);
    virtual void* TakeMeshChunk();
    virtual void AddStream(ChunkElement*);
    virtual void ReadAttributes(void*);
    virtual void* StartChildElement(const wchar_t*, void*);
    virtual bool EndChildElement(const wchar_t*, void*, bool*);
    bool LogOptimization();
    void WriteBounds(const float*, const float*, const float*);
    void WriteVertexDeclarators(const VertexDeclarator*, unsigned int);
    MeshChunkXMLBuilder(void*, Gff4::FlatRef, int, int, S3);
    void WriteChunkHeader();
    ChunkElement* meshChunk; // +18
    std::wstring name; // +1C
    StreamList streams; // +38
    unsigned int unk4C, unk50;
    int a5Field;
    char* buf58; char* buf5c;
    unsigned int unk60;
    S3 s3;
    int optimizationMode;
    bool unk74;
    Gff4::FlatRef flatRef;
    int a4Field;
    bool unk84;
};
}
