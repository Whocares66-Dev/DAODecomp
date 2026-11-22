#include <windows.h>
#include "ResourceHandle.h"  // verified class header (tools/adopt.py)
#define wstring PhysicsWString
#include "GraphicsStructures/PHYToBlueprintBuilder.h"  // verified class header (tools/adopt.py)
#undef wstring
// These headers carry different partial declarations of the same engine types.
#define wstring ResourceWString
#define ECString ResourceECString
#include "Resources.h"
#undef ECString
#undef wstring
#define ResourceHandle MeshResourceHandle
#define SynchSafePointer MeshSynchSafePointer
#include "GraphicsStructures/MeshBuilderGFF.h"
#undef SynchSafePointer
#undef ResourceHandle
#define _Iterator_base StreamIteratorBase
#include "GraphicsStructures/StreamDataXMLBuilder.h"
#undef _Iterator_base

inline Resources::~Resources() { Release(); }

extern wchar_t g_emptyString[];
extern wchar_t g_xmlExtension[];
extern int DAT_00AF046C;

class String {
public:
    std::wstring ToLowerAscii();
};

class XMLParserBase {
public:
    virtual void vf00();
    virtual bool IsValid();
};

namespace GraphicsStructures {
class MeshBuilderXML2 {
public:
    char pad[0xfc];
    virtual ~MeshBuilderXML2();
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual Multithreading::SynchSafePointer GetBlueprint();
    MeshBuilderXML2(void* parser, void* device);
};

class GraphicsStructuresManager {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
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
    virtual void vf38();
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
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void AddMesh(void* handle);
    Multithreading::SynchSafePointer LoadMesh(void* name);
};
}

namespace D3DDriver {
class D3DGraphicsDriverManager {
public:
    static D3DGraphicsDriverManager* Get();
    virtual void* vf00();
    virtual void* vf04();
    virtual void* vf08();
    virtual void* vf0C();
    virtual void* vf10();
    virtual void* vf14();
    virtual void* vf18();
    virtual void* vf1C();
};
}

namespace XMLParser2 { XMLParserBase* CreateXMLParser(void* buffer, unsigned int length); void DestroyXMLParser(XMLParserBase* parser); }
void* operator_new(unsigned int size);

// FUNCTION: 0x00579A70
Multithreading::SynchSafePointer GraphicsStructures::GraphicsStructuresManager::LoadMesh(void* name)
{
    static const wchar_t s_mshExtension[] = L".msh";
    GraphicsStructures::StreamDataXMLBuilder::SetFullPrecisionFromMeshName(name);
    std::wstring lower = ((String*)name)->ToLowerAscii();
    const wchar_t* right = lower.find(s_mshExtension, 0) != -1 ? g_emptyString : s_mshExtension;
    std::ResourceWString t1 = reinterpret_cast<const std::ResourceWString&>(lower) + right;
    Multithreading::SynchSafePointer result(0);
    Resources res = Resources::Find(&(t1 + g_xmlExtension), DAT_00AF046C);
    if (res.resource != 0) {
        XMLParserBase* parser = XMLParser2::CreateXMLParser(res.Data(), res.Size());
        GraphicsStructures::MeshBuilderXML2* piVar7 = new GraphicsStructures::MeshBuilderXML2(parser, D3DDriver::D3DGraphicsDriverManager::Get()->vf1C());
        if (parser->IsValid()) {
            reinterpret_cast<ResourceHandle&>(result) = *(const ResourceHandle*)&(piVar7->GetBlueprint());
        }
        if (piVar7 != 0) {
            delete piVar7;
        }
        XMLParser2::DestroyXMLParser(parser);
    }
    GraphicsStructures::StreamDataXMLBuilder::ClearFullPrecisionPositions();
    if (result.ptr == 0) {
        GraphicsStructures::MeshBuilderGFF gff(D3DDriver::D3DGraphicsDriverManager::Get()->vf1C());
        if (gff.Load(name)) {
            reinterpret_cast<ResourceHandle&>(result) = *(const ResourceHandle*)&(reinterpret_cast<PHYToBlueprintBuilder&>(gff).PHYToBlueprintBuilder::GetBlueprint());
        }
    }
    if (result.ptr != 0) {
        this->AddMesh(&result);
    }
    return result;
}
