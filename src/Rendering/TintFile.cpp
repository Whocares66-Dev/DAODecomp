#include "TintFile.h"
#include "CRules.h"
#include "C2DASource.h"
#include "GdaStore.h"
#include "Resources.h"
#include "Gff4/ImageView.h"
#include "Gff4/StructReader.h"
#include "Math/Float4.h"
#include "Math/Vector4f.h"
#include "GraphicsStructures/ZeroVector4.h"

inline Resources::~Resources()
{
    Release();
}

extern CRules *g_rules;
extern const unsigned int DAT_00AF046C;

// FUNCTION: 0x00748860
ECBase::ECString __cdecl TintFile::GetFileNameFromGdaRow(int row, int table)
{
    ECBase::ECString result;
    CRules *rules = g_rules;
    GdaStore *store = rules->gdaStore;
    C2DASource *src = store->FindTable(table);
    if (src != 0)
    {
        src->GetStringByRowId(row, 0xaba37ea1, &result);
    }
    return result;
}

// FUNCTION: 0x00749600
bool TintFile::Load(TintBlock *block, ECBase::ECString *name)
{
    if (!name->empty())
    {
        Resources res = Resources::Find(*name, DAT_00AF046C);
        if (res.resource != 0)
        {
            Gff4::ImageView view;
            unsigned int size = res.Size();
            view.data = res.Data();
            view.size = size;
            if (view.IsValid())
            {
                struct Locals
                {
                    Gff4::StructReader reader;
                    Math::Float4 one;
                    Math::Vector4f out;
                } locals;
                view.GetRootStructReader(&locals.reader);

                block->Colour(0).Math::VectorUA4f::VectorUA4f(*(Math::VectorUA4f *)locals.reader.ReadFloatVector4ById(
                    &locals.one, 0x36b8, const_cast<float *>(&GraphicsStructures::GetZeroVector4()->x)));
                block->Colour(1).Math::VectorUA4f::VectorUA4f(*(Math::VectorUA4f *)locals.reader.ReadFloatVector4ById(
                    &locals.one, 0x36b9, const_cast<float *>(&GraphicsStructures::GetZeroVector4()->x)));

                locals.one.w = locals.one.z = locals.one.y = locals.one.x = 1.0f;
                block->Colour(3).Math::VectorUA4f::VectorUA4f(
                    *(Math::VectorUA4f *)locals.reader.ReadFloatVector4ById(&locals.out, 14000, &locals.one.x));
                locals.one.w = locals.one.z = locals.one.y = locals.one.x = 1.0f;
                block->Colour(4).Math::VectorUA4f::VectorUA4f(
                    *(Math::VectorUA4f *)locals.reader.ReadFloatVector4ById(&locals.out, 0x36b1, &locals.one.x));
                locals.one.w = locals.one.z = locals.one.y = locals.one.x = 1.0f;
                block->Colour(5).Math::VectorUA4f::VectorUA4f(
                    *(Math::VectorUA4f *)locals.reader.ReadFloatVector4ById(&locals.out, 0x36b2, &locals.one.x));
                locals.one.w = locals.one.z = locals.one.y = locals.one.x = 1.0f;
                block->Colour(2).Math::VectorUA4f::VectorUA4f(
                    *(Math::VectorUA4f *)locals.reader.ReadFloatVector4ById(&locals.out, 0x36b6, &locals.one.x));
                locals.one.w = locals.one.z = locals.one.y = locals.one.x = 1.0f;
                block->Colour(7).Math::VectorUA4f::VectorUA4f(
                    *(Math::VectorUA4f *)locals.reader.ReadFloatVector4ById(&locals.out, 0x36b3, &locals.one.x));
                locals.one.w = locals.one.z = locals.one.y = locals.one.x = 1.0f;
                block->Colour(8).Math::VectorUA4f::VectorUA4f(
                    *(Math::VectorUA4f *)locals.reader.ReadFloatVector4ById(&locals.out, 0x36b4, &locals.one.x));
                locals.one.w = locals.one.z = locals.one.y = locals.one.x = 1.0f;
                block->Colour(9).Math::VectorUA4f::VectorUA4f(
                    *(Math::VectorUA4f *)locals.reader.ReadFloatVector4ById(&locals.out, 0x36b5, &locals.one.x));
                locals.one.w = locals.one.z = locals.one.y = locals.one.x = 1.0f;
                block->Colour(6).Math::VectorUA4f::VectorUA4f(
                    *(Math::VectorUA4f *)locals.reader.ReadFloatVector4ById(&locals.out, 0x36b7, &locals.one.x));
                return true;
            }
        }
    }
    return false;
}

// FUNCTION: 0x007498F0
bool TintFile::LoadFromGdaRow(TintBlock *block, int row, int tableId)
{
    ECBase::ECString name = GetFileNameFromGdaRow(row, tableId);
    if (!name.empty())
    {
        return Load(block, &name);
    }
    return false;
}

// FUNCTION: 0x007499B0
bool TintFile::LoadFromGdaRowAndMerge(TintBlock *out, int row, int tableId, Merge mergeFn)
{
    ECBase::ECString name = GetFileNameFromGdaRow(row, tableId);
    if (!name.empty())
    {
        TintBlock block;
        if (Load(&block, &name))
        {
            if (mergeFn != 0)
            {
                mergeFn(this, out, &block);
            }
            return true;
        }
    }
    return false;
}

// FUNCTION: 0x00749AE0
bool TintFile::LoadMaterialTypeTint(TintBlock *out, int row)
{
    if (row == 0)
    {
        return true;
    }
    // CopyColors uses the same two stack arguments and ignores the ECX receiver.
    return LoadFromGdaRowAndMerge(out, row, 0x59, &TintBlock::CopyColors);
}

// FUNCTION: 0x00749B10
bool TintFile::LoadTintOverride(TintBlock *out, int row)
{
    if (row == 0)
    {
        return true;
    }
    return LoadFromGdaRowAndMerge(out, row, 0x57, &TintBlock::CopyColors);
}
