// The original translation unit of the object 0x0053C380..0x0053C850 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include "ECBase/ECString.h"
#include "GraphicsStructures/Font.h"
#include "Graphics/GraphicsDriver.h"
#include "Graphics/Batch.h"
#include "Graphics/MaterialObjectManager.h"
#include "Graphics/MaterialObjectInstance.h"
#include "GraphicsStructures/FontBuilderXML2.h"
#include <new>
#include "VC8StringOperations.h"
#include "XMLParser2/IXMLParser.h"
#include "MaterialObjectRef.h"
#undef DrawText

extern const unsigned int DAT_00AF046C;

namespace XMLParser2
{
void __cdecl DestroyXMLParser(XMLParser2::IXMLParser *parser);

IXMLParser *__cdecl CreateXMLParser(void *buffer, unsigned int length);

} // namespace XMLParser2
ECBase::ECString s_defaultFontFace(L"Arial");

#include "Graphics/IFont.h"

// From
// src/Rendering/0x0053C380_GraphicsStructures_Font_CreateMaterialInstance.cpp
// FUNCTION: 0x0053C380
void GraphicsStructures::Font::CreateMaterialInstance(void *materialName)
{
    if (material != 0)
    {
        delete material;
    }
    Graphics::MaterialObjectManager *mgr = Graphics::MaterialObjectManager::Get();
    Graphics::MaterialObjectInstance *inst = (Graphics::MaterialObjectInstance *)mgr->CreateInstance(materialName);
    material = inst;
    if (inst != 0)
    {
        reinterpret_cast<MaterialObjectRef *>(inst)->SelectSemantic(&s_defaultSemanticName);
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

#pragma inline_depth(0)
// FUNCTION: 0x0053C420 Graphics::IFont::~IFont
void dao_emit_IFont_dtor(Graphics::IFont *p)
{
    p->Graphics::IFont::~IFont();
}

#pragma inline_depth()
// From src/Rendering/0x0053C450_GraphicsStructures_Font_Font.cpp
// FUNCTION: 0x0053C450
GraphicsStructures::Font::~Font()
{
    int zero = 0;
    Graphics::GraphicsDriver *drv = Graphics::GetSubmitDriver();
    drv->DestroyFontGlyphBatch(glyphBatch);
    Graphics::MaterialObjectInstance *mat = material;
    glyphBatch = (FontGlyphBatch *)zero;
    if (mat != (Graphics::MaterialObjectInstance *)zero)
    {
        delete mat;
    }
    material = (Graphics::MaterialObjectInstance *)zero;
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

// From src/Rendering/0x0053C4D0_GraphicsStructures_Font_Flush.cpp
// FUNCTION: 0x0053C4D0
void GraphicsStructures::Font::Flush(void *context)
{
    glyphBatch->UnlockVertexBuffer();
    if (glyphBatch->GetVertexCount() != 0)
    {
        static ECBase::ECString s_defaultSemantic(L"Default");
        reinterpret_cast<MaterialObjectRef *>(material)->SelectSemantic(&s_defaultSemantic);
        glyphBatch->GetBatch()->SetElementCount(glyphBatch->GetVertexCount());
        material->Render(glyphBatch->GetBatch(), context, 1);
    }
}

// From src/Rendering/0x0053C5B0_GraphicsStructures_Font_LoadDefinition.cpp
// FUNCTION: 0x0053C5B0
void GraphicsStructures::Font::LoadDefinition()
{
    ECBase::ECString name(s_defaultDefinitionName);
    name.append(L".xml");
    Resources res = Resources::Find(name, DAT_00AF046C);
    if (res.resource != 0)
    {
        XMLParser2::IXMLParser *parser = XMLParser2::CreateXMLParser(res.Data(), res.Size());
        FontBuilderStorage builder(parser, this);
        parser->Parse();
        XMLParser2::DestroyXMLParser(parser);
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

// From src/Rendering/0x0053C710_GraphicsStructures_Font_DrawText.cpp
// FUNCTION: 0x0053C710
void GraphicsStructures::Font::DrawText(void *text, int x, int y, unsigned int colour)
{
    static int s_drawEnabled = 1;
    if (material != 0)
    {
        if (!reinterpret_cast<MaterialObjectRef *>(material)->IsValid())
        {
            CreateMaterialInstance(&s_defaultMaterialName);
        }
        if (!static_cast<const ECBase::ECString *>(text)->empty() && s_drawEnabled != 0)
        {
            glyphBatch->AddText(*static_cast<const ECBase::ECString *>(text), x, y,
                                reinterpret_cast<const float *>(colour));
        }
    }
}

ECBase::ECString GraphicsStructures::Font::s_defaultMaterialName(L"Arial12.mao");

ECBase::ECString GraphicsStructures::Font::s_defaultDefinitionName(L"Arial12.fnt");

ECBase::ECString GraphicsStructures::Font::s_defaultSemanticName(L"Default");

// From src/Rendering/0x0053C770_GraphicsStructures_Font_Font.cpp
// FUNCTION: 0x0053C770
GraphicsStructures::Font::Font(void *device, int sizeA_, int sizeB_)
{
    owner = device;
    sizeA = sizeA_;
    sizeB = sizeB_;
    material = 0;
    glyphBatch = CreateGlyphBatch(owner, s_defaultFontFace.c_str(), sizeA, sizeB);
    CreateMaterialInstance(&s_defaultMaterialName);
    LoadDefinition();
}
