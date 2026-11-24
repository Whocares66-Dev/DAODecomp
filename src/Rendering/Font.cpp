#include "../../include/GraphicsStructures/Font.h"
#define wstring MaterialManagerWString
#include "Graphics/MaterialObjectManager.h"
#undef wstring
#define wstring FontBuilderWString
#include "GraphicsStructures/FontBuilderXML2.h"
#undef wstring
#undef DrawText


namespace Graphics {
void* GetSubmitDriver();
}

class XMLParserBase {
public:
    virtual ~XMLParserBase();
    virtual void Parse();
};

extern int DAT_00af046c;

namespace XMLParser2 {
void __cdecl DestroyXMLParser(XMLParserBase* parser);
}

namespace XMLParser2 {
void* __cdecl CreateXMLParser(void* buffer, unsigned int length);
}



extern wchar_t* DAT_00C3190C;

extern unsigned DAT_00C31920;

// From src/Rendering/0x0053C380_GraphicsStructures_Font_CreateMaterialInstance.cpp
// FUNCTION: 0x0053C380
void GraphicsStructures::Font::CreateMaterialInstance(void* materialName)
{
    if (material != 0) {
        reinterpret_cast<Graphics::MaterialObjectRef*>(material)->Slot0(1);
    }
    Graphics::MaterialObjectManager* mgr = Graphics::MaterialObjectManager::Get();
    Graphics::MaterialObjectRef* inst = (Graphics::MaterialObjectRef*)mgr->CreateInstance(materialName);
    material = inst;
    if (inst != 0) {
        inst->SelectSemantic(&s_defaultSemanticName);
    }
}

// From src/Rendering/0x0053C3D0_GraphicsStructures_Font_LockVertexBuffer.cpp
// FUNCTION: 0x0053C3D0
void GraphicsStructures::Font::LockVertexBuffer() {
    glyphBatch->LockVertexBuffer();
}

// From src/Rendering/0x0053C3E0_GraphicsStructures_Font_SetSizeA.cpp
// FUNCTION: 0x0053C3E0
bool GraphicsStructures::Font::SetSizeA(int value)
{
    if (0 < value) {
        sizeA = value;
        return true;
    }
    return false;
}

// From src/Rendering/0x0053C400_GraphicsStructures_Font_SetGlyphRects.cpp
// FUNCTION: 0x0053C400
void GraphicsStructures::Font::SetGlyphRects(float *rects)
{
    glyphBatch->SetGlyphRects(rects);
}

// From src/Rendering/0x0053C410_GraphicsStructures_Font_SetLeftOffset.cpp
// FUNCTION: 0x0053C410
void GraphicsStructures::Font::SetLeftOffset(int offset)
{
    glyphBatch->SetLeftOffset(offset);
}

// From src/Rendering/0x0053C450_GraphicsStructures_Font_Font.cpp
// FUNCTION: 0x0053C450
GraphicsStructures::Font::~Font()
{
    int zero = 0;
    void* drv = Graphics::GetSubmitDriver();
    ((void (__thiscall*)(void*, void*))(*(int**)drv)[0xe8 / 4])(drv, glyphBatch);
    void* mat = material;
    glyphBatch = (FontGlyphBatch*)zero;
    if (mat != (void*)zero) {
        reinterpret_cast<Graphics::MaterialObjectRef*>(mat)->Slot0(1);
    }
    material = (Graphics::MaterialObjectRef*)zero;
}

// From src/Rendering/0x0053C4D0_GraphicsStructures_Font_Flush.cpp
// FUNCTION: 0x0053C4D0
void GraphicsStructures::Font::Flush(void* context)
{
    glyphBatch->UnlockVertexBuffer();
    if (glyphBatch->G2DA::GetColumnCount() != 0) {
        static ECBase::ECString s_defaultSemantic(L"Default");
        material->SelectSemantic(&s_defaultSemantic);
        glyphBatch->GetDword_0x28()->Slot2(glyphBatch->G2DA::GetColumnCount());
        material->Slot2(glyphBatch->GetDword_0x28(), context, 1);
    }
}

// The batch name has no protected buffer: integer storage.
struct BatchNameStorage {
    int storage[sizeof(ECBase::ECString) / sizeof(int)];
    __forceinline BatchNameStorage(const wchar_t* text) { ((ECBase::ECString*)storage)->ECBase::ECString::ECString(text); }
    __forceinline ~BatchNameStorage() { ((ECBase::ECString*)storage)->ECBase::ECString::~ECString(); }
    __forceinline ECBase::ECString* operator&() { return (ECBase::ECString*)storage; }
};

// Keeps the definition-name buffer in VC8's protected stack area.
struct DefinitionNameStorage {
    wchar_t storage[14];
    __forceinline DefinitionNameStorage(const std::wstring& value) {
        ((ECBase::ECString*)storage)->ECBase::ECString::ECString(reinterpret_cast<const ECBase::ECString&>(value));
    }
    __forceinline ~DefinitionNameStorage() {
        ((ECBase::ECString*)storage)->ECBase::ECString::~ECString();
    }
    __forceinline void append(const wchar_t* text) {
        ((ECBase::ECString*)storage)->append(text);
    }
    __forceinline ECBase::ECString* operator&() {
        return (ECBase::ECString*)storage;
    }
};
// Retain the original protected stack buffer while using the verified builder.
struct FontBuilderStorage {
    int storage[sizeof(GraphicsStructures::FontBuilderXML2) / sizeof(int)];
    __forceinline FontBuilderStorage(void* parser, void* sink) {
        ((GraphicsStructures::FontBuilderXML2*)storage)->GraphicsStructures::FontBuilderXML2::FontBuilderXML2(parser, sink);
    }
    __forceinline ~FontBuilderStorage() {
        ((GraphicsStructures::FontBuilderXML2*)storage)->GraphicsStructures::FontBuilderXML2::~FontBuilderXML2();
    }
};
// From src/Rendering/0x0053C5B0_GraphicsStructures_Font_LoadDefinition.cpp
// FUNCTION: 0x0053C5B0
void GraphicsStructures::Font::LoadDefinition()
{
    DefinitionNameStorage name(s_defaultDefinitionName);
    name.append(L".xml");
    Resources res = Resources::Find(&name, DAT_00af046c);
    if (res.resource != 0) {
        XMLParserBase* parser = (XMLParserBase*)XMLParser2::CreateXMLParser(res.Data(), res.Size());
        FontBuilderStorage builder(parser, this);
        parser->Parse();
        XMLParser2::DestroyXMLParser(parser);
    }
}


// From src/Rendering/0x0053C710_GraphicsStructures_Font_DrawText.cpp
// FUNCTION: 0x0053C710
void GraphicsStructures::Font::DrawText(void* text, int x, int y, unsigned int colour)
{
    static int s_drawEnabled;
    if (material != 0) {
        if (!material->IsValid()) {
            CreateMaterialInstance(s_defaultMaterialName);
        }
        if (*(int*)((char*)text + 0x14) != 0 && s_drawEnabled != 0) {
            glyphBatch->AddText(text, x, y, colour);
        }
    }
}

// From src/Rendering/0x0053C770_GraphicsStructures_Font_Font.cpp
// FUNCTION: 0x0053C770
GraphicsStructures::Font::Font(void* device, int sizeA_, int sizeB_)
{
    owner = device;
    sizeA = sizeA_;
    sizeB = sizeB_;
    material = 0;
    wchar_t* s = DAT_00C3190C;
    if (DAT_00C31920 < 8) {
        s = (wchar_t*)&DAT_00C3190C;
    }
    {
        BatchNameStorage name(s);
        typedef void* (__thiscall *CreateBatchFn)(void* self, void* name, int a, int b, int flags);
        CreateBatchFn fn = (CreateBatchFn)((*(void***)owner)[0xe4 / 4]);
        glyphBatch = (FontGlyphBatch*)fn(owner, &name, sizeA, sizeB, 0);
    }
    CreateMaterialInstance(s_defaultMaterialName);
    LoadDefinition();
}







