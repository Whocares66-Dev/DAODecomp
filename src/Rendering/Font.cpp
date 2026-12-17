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
#include "Resources.h"
#include "XMLParser2/IXMLParser.h"
#include "Gff4/FlatFile.h"

extern const unsigned int kReadPriorityHigh;

// FUNCTION: 0x00ACF690 `dynamic initializer for 's_defaultFontFace''
// FUNCTION: 0x00AD5D80 `dynamic atexit destructor for 's_defaultFontFace''
ECBase::ECString s_defaultFontFace(L"Arial");

// From
// src/Rendering/0x0053C380_GraphicsStructures_Font_CreateMaterialInstance.cpp
// FUNCTION: 0x0053C380
void GraphicsStructures::Font::CreateMaterialInstance(const ECBase::ECString &materialName)
{
    if (material != 0)
    {
        delete material;
    }
    Graphics::MaterialObjectManager *mgr = Graphics::MaterialObjectManager::Get();
    Graphics::MaterialObjectInstance *inst = mgr->CreateInstance(materialName);
    material = inst;
    if (inst != 0)
    {
        inst->SelectSemantic(&s_defaultSemanticName);
    }
}

// FUNCTION: 0x0053C3D0
void GraphicsStructures::Font::LockVertexBuffer()
{
    glyphBatch->LockVertexBuffer();
}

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

// FUNCTION: 0x0053C400
void GraphicsStructures::Font::SetGlyphRects(float *rects)
{
    glyphBatch->SetGlyphRects(rects);
}

// FUNCTION: 0x0053C410
void GraphicsStructures::Font::SetLeftOffset(int offset)
{
    glyphBatch->SetLeftOffset(offset);
}

// FUNCTION: 0x0053C420 Graphics::IFont::~IFont

// FUNCTION: 0x0053C450
GraphicsStructures::Font::~Font()
{
    Graphics::GraphicsDriver *drv = Graphics::GetSubmitDriver();
    drv->DestroyFontGlyphBatch(glyphBatch);
    Graphics::MaterialObjectInstance *mat = material;
    glyphBatch = 0;
    if (mat != 0)
    {
        delete mat;
    }
    material = 0;
}

// FUNCTION: 0x00AD5DC0 `GraphicsStructures::Font::Flush'::`5'::`dynamic atexit destructor for 's_defaultSemantic''

// FUNCTION: 0x0053C4D0
void GraphicsStructures::Font::Flush(Renderer::RenderContext *context)
{
    glyphBatch->UnlockVertexBuffer();
    if (glyphBatch->GetVertexCount() != 0)
    {
        static ECBase::ECString s_defaultSemantic(L"Default");
        material->SelectSemantic(&s_defaultSemantic);
        glyphBatch->GetBatch()->SetElementCount(glyphBatch->GetVertexCount());
        material->Render(glyphBatch->GetBatch(), context, 1);
    }
}

// FUNCTION: 0x0053C5B0
void GraphicsStructures::Font::LoadDefinition()
{
    ECBase::ECString name(s_defaultDefinitionName);
    name.append(L".xml");
    Resources res = Resources::Find(name, kReadPriorityHigh);
    if (res.resource != 0)
    {
        XMLParser2::IXMLParser *parser = XMLParser2::CreateXMLParser(res.Data(), res.Size());
        FontBuilderXML2 builder(parser, this);
        parser->Parse();
        XMLParser2::DestroyXMLParser(parser);
    }
}

// the device's slot 0xE4 takes the batch's name by pointer; the original passes
// the temporary built from the text
static inline GraphicsStructures::FontGlyphBatch *CreateGlyphBatch(Graphics::GraphicsDriver *owner,
                                                                   const ECBase::ECString &name, const int &a,
                                                                   const int &b)
{
    return owner->CreateFontGlyphBatch(&name, a, b, 0);
}

// FUNCTION: 0x0053C710
void GraphicsStructures::Font::DrawText(const ECBase::ECString *text, int x, int y, const float *colour)
{
    static int s_drawEnabled = 1;
    if (material != 0)
    {
        if (!material->IsValid())
        {
            CreateMaterialInstance(s_defaultMaterialName);
        }
        if (!text->empty() && s_drawEnabled != 0)
        {
            glyphBatch->AddText(*text, x, y, colour);
        }
    }
}

// FUNCTION: 0x00ACF6B0 `dynamic initializer for 'GraphicsStructures::Font::s_defaultMaterialName''
// FUNCTION: 0x00AD5D90 `dynamic atexit destructor for 'GraphicsStructures::Font::s_defaultMaterialName''
ECBase::ECString GraphicsStructures::Font::s_defaultMaterialName(L"Arial12.mao");

// FUNCTION: 0x00ACF6D0 `dynamic initializer for 'GraphicsStructures::Font::s_defaultDefinitionName''
// FUNCTION: 0x00AD5DA0 `dynamic atexit destructor for 'GraphicsStructures::Font::s_defaultDefinitionName''
ECBase::ECString GraphicsStructures::Font::s_defaultDefinitionName(L"Arial12.fnt");

// FUNCTION: 0x00ACF6F0 `dynamic initializer for 'GraphicsStructures::Font::s_defaultSemanticName''
// FUNCTION: 0x00AD5DB0 `dynamic atexit destructor for 'GraphicsStructures::Font::s_defaultSemanticName''
ECBase::ECString GraphicsStructures::Font::s_defaultSemanticName(L"Default");

// FUNCTION: 0x0053C770
GraphicsStructures::Font::Font(Graphics::GraphicsDriver *device, int sizeA_, int sizeB_)
{
    owner = device;
    sizeA = sizeA_;
    sizeB = sizeB_;
    material = 0;
    glyphBatch = CreateGlyphBatch(owner, s_defaultFontFace.c_str(), sizeA, sizeB);
    CreateMaterialInstance(s_defaultMaterialName);
    LoadDefinition();
}
