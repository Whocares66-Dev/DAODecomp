// The original translation unit of the object 0x00A48870..0x00A48E30 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "Pathfinding/MapAbstractionBuilder.h"
#include <vector>
#include <math.h>
#include "ECBase/ECDynArray.h"
#include <stdlib.h>
#include "Pathfinding/Grid.h"
#include "Pathfinding/MapAbstraction.h"

using namespace Pathfinding;

void __cdecl _invalid_parameter_noinfo();

struct CellCoordinates
{
    int row, column;
};

static __forceinline CellCoordinates CellPosition(int side, int blockRow, int blockColumn, int cell)
{
    CellCoordinates c;
    c.column = side * blockColumn + cell % side;
    c.row = side * blockRow + cell / side;
    return c;
}

static __forceinline unsigned char CellKindAt(Grid *grid, CellCoordinates c)
{
    return grid->CellKind(c.row, c.column);
}

typedef MapAbstractionBuilder::EdgeRecord EdgeRecord;

// The template body, as every unit including the original header saw it
// (EncodeFirstLevel 0x00A4EFB0 calls <unsigned char> 0x00474F20).
template <class T> unsigned int ECBase::ECDynArray<T>::GetCount()
{
    return this->size();
}

template <> void std::vector<int>::resize(unsigned, int);

template <> void std::vector<Block>::resize(unsigned int, Block);

template <> void std::vector<unsigned int>::push_back(const unsigned int &);

template <> std::vector<unsigned int>::vector(unsigned int, const unsigned int &);

template <> void std::vector<int>::resize(unsigned);

template <> void std::vector<EdgeRecord>::push_back(const EdgeRecord &);

template <> std::vector<int>::vector(unsigned int);

template <> void std::vector<std::vector<int> >::resize(unsigned, std::vector<int>);

template <> void std::vector<std::vector<EdgeRecord> >::resize(unsigned, std::vector<EdgeRecord>);

#include "Pathfinding/AreaGridMap.h"
#include "Gff4/Field.h"
#include "Gff4/FieldIds.h"
#include "Gff4/ImageView.h"
#include "Gff4/StructReader.h"
#include <float.h>

extern const double DAT_00AE7FF0;

inline __declspec(noinline) void *Gff4::StructReader::MakeListReader(void *valueRef, void *result)
{
    unsigned int local_8[2];
    if (result != 0)
    {
        Field *field = static_cast<Field *>(result);
        unsigned int idx = *reinterpret_cast<unsigned int *>(dataPtr + field->unk08);
        if (idx != 0xffffffff)
        {
            ImageHeader *header = *reinterpret_cast<ImageHeader **>(GetQword_0x0(local_8));
            char *data = reinterpret_cast<char *>(header) + header->dataBase;
            ListPointer *vr = static_cast<ListPointer *>(valueRef);
            vr->offset = idx;
            vr->data = data;
            return valueRef;
        }
    }
    ListPointer *vr = static_cast<ListPointer *>(valueRef);
    vr->data = 0;
    vr->offset = 0xffffffff;
    return valueRef;
}

inline __declspec(noinline) void *Gff4::StructReader::GetListReaderById(void *out, unsigned int id)
{
    TemplateView buf;
    Field *f = GetTemplateView(&buf)->FindFieldById(id);
    MakeListReader(out, f);
    return out;
}

inline __declspec(noinline) Math::Vector4f *Gff4::StructReader::ReadFloatVector3(Math::Vector4f *out,
                                                                                 const void *fieldRef,
                                                                                 const Math::Vector4f &fallback)
{
    if (fieldRef != 0)
    {
        unsigned int imageInfo[2];
        Gff4::ImageHeader *header = reinterpret_cast<Gff4::ImageHeader *>(*GetQword_0x0(imageInfo));
        const Gff4::Field *field = static_cast<const Gff4::Field *>(fieldRef);
        const char *dataBase = reinterpret_cast<const char *>(header) + header->dataBase;
        int offset = dataPtr + field->unk08 - dataBase;
        Gff4::CopyFloatVector3(&out->x, dataBase, offset);
    }
    else
    {
        out->x = fallback.x;
        out->y = fallback.y;
        out->z = fallback.z;
    }
    return out;
}

static __forceinline unsigned int ReadDwordDef(Gff4::StructReader &reader, Gff4::Field *field, unsigned int fallback)
{
    return reader.ReadDword(field, &fallback);
}

static __forceinline float ReadFloatDef(Gff4::StructReader &reader, Gff4::Field *field, float fallback)
{
    return reader.ReadFloat(field, &fallback);
}

typedef Gff4::StructReader::ListPointer ListPointer;

template <class T> static __forceinline bool ListData(const ListPointer &list, T *&data, unsigned *count)
{
    if (!list.data || list.offset == ~0u)
        return false;
    data = reinterpret_cast<T *>(list.data + list.offset + 4);
    if (count)
        *count = *reinterpret_cast<unsigned *>(list.data + list.offset);
    return true;
}

template <class T>
static __forceinline bool ReadArrayInlZero(Gff4::StructReader &reader, Gff4::Field *field, T *&data, unsigned *count)
{
    ListPointer list;
    reader.MakeListReader(&list, field);
    *count = 0;
    return ListData(list, data, count);
}

template <class T>
static __forceinline bool ReadArrayInl(Gff4::StructReader &reader, Gff4::Field *field, T *&data, unsigned *count)
{
    ListPointer list;
    reader.MakeListReader(&list, field);
    return ListData(list, data, count);
}

template <class T>
static __forceinline bool ReadArrayById(Gff4::StructReader &reader, unsigned int id, T *&data, unsigned *count)
{
    ListPointer list;
    reader.GetListReaderById(&list, id);
    return ListData(list, data, count);
}

// FUNCTION: 0x00A48870
MapAbstractionBuilder::~MapAbstractionBuilder()
{
}

// FUNCTION: 0x00A48900
void Pathfinding::AreaGridEntry::Load(Gff4::StructReader key, bool loadAbstraction, void *extra)
{
    static float s_minCellSize = 0.01f;
    Gff4::StructReader reader;
    Gff4::TemplateView lightView;
    Gff4::Field *field = key.GetTemplateView().FindFieldById(Gff4::FieldId::AreaGridArea);
    if (field)
    {
        key.GetStructField(&reader, field);

        unsigned columns =
            ReadDwordDef(reader, reader.GetTemplateView().FindFieldById(Gff4::FieldId::AreaGridNbColumns), 0);
        Grid *current = grid;
        current->columns = columns;
        current->lightSubsetColumns = columns;
        unsigned rows = ReadDwordDef(reader, reader.GetTemplateView().FindFieldById(Gff4::FieldId::AreaGridNbRows), 0);
        current = grid;
        current->rows = rows;
        current->lightSubsetRows = rows;

        float cellSize =
            ReadFloatDef(reader, reader.GetTemplateView().FindFieldById(Gff4::FieldId::AreaGridCellSize), 0.0f);
        Grid *cellGrid = grid;
        cellGrid->cellSize = cellSize < DAT_00AE7FF0 ? s_minCellSize : cellSize;
        float halfCellSize = cellSize * 0.5;
        float padding = ReadFloatDef(reader, reader.GetTemplateView().FindFieldById(Gff4::FieldId::AreaGridCellPadding),
                                     halfCellSize);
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
        float clearance =
            ReadFloatDef(reader, reader.GetTemplateView().FindFieldById(Gff4::FieldId::AreaGridClearance), 0.0f);
        Grid *clearanceGrid = grid;
        clearanceGrid->clearance = clearance;

        {
            Math::Vector4f value;
            reader.ReadFloatVector3(&value, reader.GetTemplateView().FindFieldById(Gff4::FieldId::AreaGridBasePos),
                                    Math::Vector4f(0.0f, 0.0f, 0.0f));
            Grid *originGrid = grid;
            _mm_store_ps(&originGrid->originX, value.v);
            reader.ReadFloatVector3(&value, reader.GetTemplateView().FindFieldById(Gff4::FieldId::AreaGridNormal),
                                    Math::Vector4f(0.0f, 0.0f, 0.0f));
            grid->SetNormal(&value);
        }

        unsigned char *cells = 0;
        {
            ListPointer cellList;
            reader.MakeListReader(&cellList, reader.GetTemplateView().FindFieldById(Gff4::FieldId::AreaGridData));
            ListData(cellList, cells, 0);
        }

        unsigned char *soundData = 0;
        field = reader.GetTemplateView().FindFieldById(Gff4::FieldId::AreaGridSoundData);
        if (field && (field->typeWord & 0xffff) == 1)
        {
            ReadArrayById(reader, Gff4::FieldId::AreaGridSoundData, soundData, 0);
        }

        unsigned char *lightSubsets8 = 0;
        unsigned short *lightSubsets16 = 0;
        unsigned int lightCount;
        if (!ReadArrayInlZero(
                reader, reader.GetTemplateView(&lightView)->FindFieldById(Gff4::FieldId::AreaGridLightSubsetData8),
                lightSubsets8, &lightCount))
        {
            ReadArrayInl(reader,
                         reader.GetTemplateView(&lightView)->FindFieldById(Gff4::FieldId::AreaGridLightSubsetData16),
                         lightSubsets16, &lightCount);
        }

        short *heights = 0;
        field = reader.GetTemplateView().FindFieldById(Gff4::FieldId::AreaGridHeight);
        if (field)
        {
            unsigned int heightType = field->typeWord & 0xffff;
            if (heightType == 3)
            {
                ReadArrayById(reader, Gff4::FieldId::AreaGridHeight, heights, 0);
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
}

// FUNCTION: 0x00A48D90
Pathfinding::AreaGridEntry::AreaGridEntry(AreaGridBounds bounds, bool loadAbstraction, void *extra)
{
    grid = new Grid();
    Load(bounds, loadAbstraction, extra);
}
