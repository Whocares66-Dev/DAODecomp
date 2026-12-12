// The original translation unit of the object 0x00A48570..0x00A48E30 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/AIPCH.h"
#include "Pathfinding/AreaGridMap.h"
#include "Pathfinding/MapAbstraction.h"
#include "Pathfinding/MapAbstractionBuilder.h"
#include "Gff4/Field.h"
#include "Gff4/FieldIds.h"
#include "Gff4/ImageView.h"
#include "Gff4/ReadFloatVector3.h"
#include <float.h>

typedef Gff4::StructReader::ListPointer ListPointer;
typedef Pathfinding::AreaGridMap::Tree::_Mybase GridTree;

// Clear calls the out-of-line tree eraser at 0x004D94A0.
template __declspec(noinline) void GridTree::_Erase(_Nodeptr);

static inline unsigned int ReadDwordDef(Gff4::StructReader &reader, Gff4::Field *field, unsigned int fallback = 0)
{
    return reader.ReadDword(field, &fallback);
}

static inline float ReadFloatDef(Gff4::StructReader &reader, Gff4::Field *field, float fallback = 0.0f)
{
    return reader.ReadFloat(field, &fallback);
}

template <class T> static inline bool ListData(const ListPointer &list, T *&data, unsigned *count = 0)
{
    if (!list.data || list.offset == ~0u)
        return false;
    // The grid borrows these mutable arrays from the image.
    data = const_cast<T *>(ListPointer::EntriesAt<T>(list.data, list.offset));
    if (count)
        *count = *ListPointer::HeaderAt(list.data, list.offset);
    return true;
}

// FUNCTION: 0x00A48570
Pathfinding::AreaGridEntry::~AreaGridEntry()
{
    if (grid != 0)
    {
        delete grid;
        grid = 0;
    }
}

// FUNCTION: 0x00A485A0
inline __declspec(noinline) Gff4::StructReader::ListPointer *Gff4::StructReader::MakeListReader(ListPointer *out,
                                                                                                Field *field)
{
    if (field)
    {
        unsigned int offset = *ListPointer::HeaderAt(dataPtr, field->offset);
        if (offset != ~0u)
        {
            ImageView imageView;
            out->data = GetQword_0x0(&imageView)->data->Data();
            out->offset = offset;
            return out;
        }
    }
    out->data = 0;
    out->offset = ~0u;
    return out;
}

// FUNCTION: 0x00A48600
void Pathfinding::AreaGridMap::Clear()
{
    for (Tree::iterator it = entries.begin(); it != entries.end(); ++it)
    {
        delete it->second;
    }
    entries.clear();
}

// FUNCTION: 0x00A486A0
Pathfinding::AreaGridEntry *Pathfinding::AreaGridMap::Find(int key)
{
    return FindValue(key);
}

// FUNCTION: 0x00A486B0
void Pathfinding::AreaGridMap::EraseAreaGrid(int *key)
{
    Tree::iterator it;
    it = entries.find(*key);
    if (it != entries.end())
    {
        delete it->second;
        entries.erase(it);
    }
}

// FUNCTION: 0x00A48730
bool Pathfinding::AreaGridMap::RemoveAreaGrid(int key)
{
    if (Find(key) != 0)
    {
        EraseAreaGrid(&key);
    }
    return true;
}

// FUNCTION: 0x00A487A0
Pathfinding::AreaGridMap::AreaGridMap()
{
}

// FUNCTION: 0x00A487D0
Pathfinding::AreaGridMap::~AreaGridMap()
{
    Clear();
}

// FUNCTION: 0x00A48870
Pathfinding::MapAbstractionBuilder::~MapAbstractionBuilder()
{
}

// FUNCTION: 0x00A48900
void Pathfinding::AreaGridEntry::Load(Gff4::StructReader root, bool loadAbstraction, const wchar_t *name)
{
    static const float s_minCellSize = 0.01f;
    Gff4::Field *field = root.GetTemplateView().FindFieldById(Gff4::FieldId::AreaGridArea);
    if (!field)
        return;

    Gff4::StructReader reader = root.GetStructField(field);

    unsigned columns = ReadDwordDef(reader, reader.GetTemplateView().FindFieldById(Gff4::FieldId::AreaGridNbColumns));
    Grid *current = grid;
    current->columns = columns;
    current->lightSubsetColumns = columns;
    unsigned rows = ReadDwordDef(reader, reader.GetTemplateView().FindFieldById(Gff4::FieldId::AreaGridNbRows));
    current = grid;
    current->rows = rows;
    current->lightSubsetRows = rows;

    float cellSize = ReadFloatDef(reader, reader.GetTemplateView().FindFieldById(Gff4::FieldId::AreaGridCellSize));
    Grid *cellGrid = grid;
    cellGrid->cellSize = s_minCellSize > cellSize ? s_minCellSize : cellSize;
    float halfCellSize = cellSize * 0.5f;
    float padding =
        ReadFloatDef(reader, reader.GetTemplateView().FindFieldById(Gff4::FieldId::AreaGridCellPadding), halfCellSize);
    if (!_isnan(padding))
    {
        cellGrid = grid;
        cellGrid->cellPadding = padding;
    }
    else
    {
        cellGrid = grid;
        cellGrid->cellPadding = halfCellSize;
    }
    float clearance = ReadFloatDef(reader, reader.GetTemplateView().FindFieldById(Gff4::FieldId::AreaGridClearance));
    Grid *clearanceGrid = grid;
    clearanceGrid->clearance = clearance;

    {
        Math::Vector4f value;
        reader.ReadFloatVector3(&value, reader.GetTemplateView().FindFieldById(Gff4::FieldId::AreaGridBasePos),
                                Math::Vector4f(0.0f, 0.0f, 0.0f).v.m128_f32);
        Grid *originGrid = grid;
        _mm_store_ps(&originGrid->originX, value.v);
        reader.ReadFloatVector3(&value, reader.GetTemplateView().FindFieldById(Gff4::FieldId::AreaGridNormal),
                                Math::Vector4f(0.0f, 0.0f, 0.0f).v.m128_f32);
        grid->SetNormal(&value);
    }

    unsigned char *cells = 0;
    ListPointer cellList;
    reader.MakeListReader(&cellList, reader.GetTemplateView().FindFieldById(Gff4::FieldId::AreaGridData));
    ListData(cellList, cells);

    unsigned char *soundData = 0;
    field = reader.GetTemplateView().FindFieldById(Gff4::FieldId::AreaGridSoundData);
    if (field && (field->typeWord & 0xffff) == 1)
    {
        ListPointer soundList;
        reader.GetListReaderById(&soundList, Gff4::FieldId::AreaGridSoundData);
        ListData(soundList, soundData);
    }

    unsigned char *lightSubsets8 = 0;
    unsigned short *lightSubsets16 = 0;
    Gff4::TemplateView lightView;
    ListPointer lightList;
    reader.MakeListReader(&lightList,
                          reader.GetTemplateView(&lightView)->FindFieldById(Gff4::FieldId::AreaGridLightSubsetData8));
    unsigned int lightCount = 0;
    if (!ListData(lightList, lightSubsets8, &lightCount))
    {
        ListPointer fallbackList;
        reader.MakeListReader(
            &fallbackList, reader.GetTemplateView(&lightView)->FindFieldById(Gff4::FieldId::AreaGridLightSubsetData16));
        ListData(fallbackList, lightSubsets16, &lightCount);
    }

    short *heights = 0;
    field = reader.GetTemplateView().FindFieldById(Gff4::FieldId::AreaGridHeight);
    if (field)
    {
        unsigned int heightType = field->typeWord & 0xffff;
        if (heightType == 3)
        {
            ListPointer heightList;
            reader.GetListReaderById(&heightList, Gff4::FieldId::AreaGridHeight);
            ListData(heightList, heights);
        }
    }
    grid->SetArrays(cells, heights, soundData, lightSubsets8, lightSubsets16, lightCount);

    if (loadAbstraction)
    {
        MapAbstraction *abstraction = MapAbstraction::Load(&reader, grid);
        if (abstraction)
        {
            grid->SetAbstraction(abstraction);
        }
        else
        {
            MapAbstractionBuilder builder(grid, -1);
            grid->SetAbstraction(builder.Build());
        }
    }
}

// FUNCTION: 0x00A48D90
Pathfinding::AreaGridEntry::AreaGridEntry(Gff4::StructReader reader, bool loadAbstraction, const wchar_t *name)
{
    grid = new Grid();
    Load(reader, loadAbstraction, name);
}

// FUNCTION: 0x00A48E30
bool Pathfinding::AreaGridMap::AddAreaGrid(int areaId, unsigned int gridFlags, Gff4::StructReader reader,
                                           const wchar_t *name)
{
    if (Find(areaId) == 0)
    {
        AreaGridEntry *node = new AreaGridEntry(reader, true, name);
        node->areaId = areaId;
        node->gridFlags = gridFlags;
        entries.insert(Tree::value_type(areaId, node));
    }
    return true;
}
