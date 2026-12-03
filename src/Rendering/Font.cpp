#include "ECBase/ECString.h"
#include "GraphicsStructures/Font.h"
#include "Graphics/GraphicsDriver.h"
#include "Graphics/Batch.h"
#include "Graphics/MaterialObjectManager.h"
#include "GraphicsStructures/FontBuilderXML2.h"
#include <new>
#include "VC8StringOperations.h"
#include "XMLParser2/IXMLParser.h"
#undef DrawText

extern const unsigned int DAT_00AF046C;

namespace XMLParser2
{
void __cdecl DestroyXMLParser(XMLParser2::IXMLParser *parser);
}

namespace XMLParser2
{
IXMLParser *__cdecl CreateXMLParser(void *buffer, unsigned int length);
}

wchar_t *DAT_00C3190C;

unsigned DAT_00C31920;

// From
// src/Rendering/0x0053C380_GraphicsStructures_Font_CreateMaterialInstance.cpp
// FUNCTION: 0x0053C380
void GraphicsStructures::Font::CreateMaterialInstance(void *materialName)
{
    if (material != 0)
    {
        reinterpret_cast<Graphics::MaterialObjectRef *>(material)->Slot0(1);
    }
    Graphics::MaterialObjectManager *mgr = Graphics::MaterialObjectManager::Get();
    Graphics::MaterialObjectRef *inst = (Graphics::MaterialObjectRef *)mgr->CreateInstance(materialName);
    material = inst;
    if (inst != 0)
    {
        inst->SelectSemantic(&s_defaultSemanticName);
    }
}

// From src/Rendering/0x0053C3D0_GraphicsStructures_Font_LockVertexBuffer.cpp
// FUNCTION: 0x0053C3D0
void GraphicsStructures::Font::LockVertexBuffer()
{
    glyphBatch->LockVertexBuffer();
}

// From src/Rendering/0x0053C3E0_GraphicsStructures_Font_SetSizeA.cpp
// FUNCTION: 0x0053C3E0
bool GraphicsStructures::Font::SetSizeA(int value)
{
    if (0 < value)
    {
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
    void *drv = Graphics::GetSubmitDriver();
    ((void(__thiscall *)(void *, void *))(*(int **)drv)[0xe8 / 4])(drv, glyphBatch);
    void *mat = material;
    glyphBatch = (FontGlyphBatch *)zero;
    if (mat != (void *)zero)
    {
        reinterpret_cast<Graphics::MaterialObjectRef *>(mat)->Slot0(1);
    }
    material = (Graphics::MaterialObjectRef *)zero;
}

// From src/Rendering/0x0053C4D0_GraphicsStructures_Font_Flush.cpp
// FUNCTION: 0x0053C4D0
void GraphicsStructures::Font::Flush(void *context)
{
    glyphBatch->UnlockVertexBuffer();
    if (glyphBatch->GetVertexCount() != 0)
    {
        static ECBase::ECString s_defaultSemantic(L"Default");
        material->SelectSemantic(&s_defaultSemantic);
        glyphBatch->GetBatch()->SetElementCount(glyphBatch->GetVertexCount());
        material->Slot2(glyphBatch->GetBatch(), context, 1);
    }
}

// Retain the original protected stack buffer while using the verified builder.
struct FontBuilderStorage
{
    int storage[sizeof(GraphicsStructures::FontBuilderXML2) / sizeof(int)];
    __forceinline FontBuilderStorage(void *parser, void *sink)
    {
        ((GraphicsStructures::FontBuilderXML2 *)storage)
            ->GraphicsStructures::FontBuilderXML2::FontBuilderXML2(parser, sink);
    }
    __forceinline ~FontBuilderStorage()
    {
        ((GraphicsStructures::FontBuilderXML2 *)storage)->GraphicsStructures::FontBuilderXML2::~FontBuilderXML2();
    }
};
// From src/Rendering/0x0053C5B0_GraphicsStructures_Font_LoadDefinition.cpp
// FUNCTION: 0x0053C5B0
void GraphicsStructures::Font::LoadDefinition()
{
    ECBase::ECString name(s_defaultDefinitionName);
    name.append(L".xml");
    Resources res = Resources::Find(&name, DAT_00AF046C);
    if (res.resource != 0)
    {
        XMLParser2::IXMLParser *parser = XMLParser2::CreateXMLParser(res.Data(), res.Size());
        FontBuilderStorage builder(parser, this);
        parser->Parse();
        XMLParser2::DestroyXMLParser(parser);
    }
}

// From src/Rendering/0x0053C710_GraphicsStructures_Font_DrawText.cpp
// FUNCTION: 0x0053C710
void GraphicsStructures::Font::DrawText(void *text, int x, int y, unsigned int colour)
{
    static int s_drawEnabled = 1;
    if (material != 0)
    {
        if (!material->IsValid())
        {
            CreateMaterialInstance(s_defaultMaterialName);
        }
        if (!static_cast<const ECBase::ECString *>(text)->empty() && s_drawEnabled != 0)
        {
            glyphBatch->AddText(*static_cast<const ECBase::ECString *>(text), x, y,
                                reinterpret_cast<const float *>(colour));
        }
    }
}

// the device's slot 0xE4 takes the batch's name by pointer; the original passes
// the temporary built from the text
static __forceinline GraphicsStructures::FontGlyphBatch *CreateGlyphBatch(void *owner, const ECBase::ECString &name,
                                                                          const int &a, const int &b)
{
    typedef void *(__thiscall * CreateBatchFn)(void *self, const void *name, int a, int b, int flags);
    return (GraphicsStructures::FontGlyphBatch *)((CreateBatchFn)((*(void ***)owner)[0xe4 / 4]))(owner, &name, a, b, 0);
}

// From src/Rendering/0x0053C770_GraphicsStructures_Font_Font.cpp
// FUNCTION: 0x0053C770
GraphicsStructures::Font::Font(void *device, int sizeA_, int sizeB_)
{
    owner = device;
    sizeA = sizeA_;
    sizeB = sizeB_;
    material = 0;
    wchar_t *s = DAT_00C3190C;
    if (DAT_00C31920 < 8)
    {
        s = (wchar_t *)&DAT_00C3190C;
    }
    glyphBatch = CreateGlyphBatch(owner, s, sizeA, sizeB);
    CreateMaterialInstance(s_defaultMaterialName);
    LoadDefinition();
}

int GraphicsStructures::Font::s_defaultMaterialName[7];
int GraphicsStructures::Font::s_defaultSemanticName[7];

ECBase::ECString GraphicsStructures::Font::s_defaultDefinitionName(L"Arial12.fnt");

// Globals the exe builds at start-up, named by address; no code of ours reads them yet.
// A line marked "unit not proven" is placed only by its tu_map object range.
ECBase::ECString DAT_00c31908(L"Arial");
