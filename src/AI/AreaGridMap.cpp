// The original translation unit of the object 0x00A48570..0x00A48E30 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/AIPCH.h"
#include "Pathfinding/AreaGridMap.h"
#include "Pathfinding/Grid.h"
#include "Pathfinding/MapAbstraction.h"
#include "Pathfinding/MapAbstractionBuilder.h"
#include "Gff4/Field.h"
#include "Gff4/FieldIds.h"
#include "Gff4/ImageView.h"
#include "Gff4/StructReader.h"
#include <float.h>
#include "Gff4/ListReader.h"
#include "Gff4/ValueRef.h"
#include <string>
#include <intrin.h>
#include <xmmintrin.h>

extern const double DAT_00AE7FF0;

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
        int offset = dataPtr + field->offset - dataBase;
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

typedef Gff4::StructReader::ListPointer ListPointer;

typedef std::wstring WideString;

namespace Gff4
{
__declspec(noinline) void *ReadStringPtrAt(void *base, int offset);

__declspec(noinline) float ReadFloat(void *base, int fieldOffset);

} // namespace Gff4

typedef std::map<int, Pathfinding::AreaGridEntry *>::_Mybase ClipTree;

template __declspec(noinline) void ClipTree::_Erase(_Nodeptr);

template <> __declspec(noinline) ClipTree::_Nodeptr ClipTree::_Buynode()
{
    _Nodeptr node = this->_Alnod.allocate(1);
    this->_Alptr.construct(&_Left(node), 0);
    this->_Alptr.construct(&_Parent(node), 0);
    this->_Alptr.construct(&_Right(node), 0);
    _Color(node) = _Black;
    _Isnil(node) = false;
    return node;
}

template <> __declspec(noinline) void ClipTree::const_iterator::_Inc()
{
    _SCL_SECURE_VALIDATE(this->_Mycont != NULL);
    if (_Isnil(_Ptr))
    {
        _SCL_SECURE_OUT_OF_RANGE;
    }
    else if (!_Isnil(_Right(_Ptr)))
    {
        _Ptr = _Min(_Right(_Ptr));
    }
    else
    {
        _Nodeptr parent;
        while (!_Isnil(parent = _Parent(_Ptr)) && _Ptr == _Right(parent))
            _Ptr = parent;
        _Ptr = parent;
    }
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

// The executable calls the VC8 string copy constructor out of line.
#pragma inline_depth(0)
#pragma inline_depth()

// From src/Resources/0x00A485A0_Gff4_StructReader_MakeListReader.cpp
// FUNCTION: 0x00A485A0
inline __declspec(noinline) void *Gff4::StructReader::MakeListReader(void *valueRef, void *result)
{
    unsigned int local_8[2];
    if (result != 0)
    {
        unsigned int idx = *(unsigned int *)((char *)((Field *)result)->offset + (unsigned int)dataPtr);
        if (idx != 0xffffffff)
        {
            char *base = *(char **)GetQword_0x0(local_8);
            unsigned int off = *(unsigned int *)(base + 0x18);
            char *data = base + off;
            ListPointer *vr = static_cast<ListPointer *>(valueRef);
            vr->offset = idx;
            vr->data = data;
            return valueRef;
        }
    }
    unsigned int *vr = (unsigned int *)valueRef;
    vr[0] = 0;
    vr[1] = 0xffffffff;
    return valueRef;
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
int Pathfinding::AreaGridMap::Find(int key)
{
    return (int)FindValue(key);
}

// FUNCTION: 0x00A486B0
void Pathfinding::AreaGridMap::FUN_00A486B0(int *key)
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
        FUN_00A486B0(&key);
    }
    return true;
}

// FUNCTION: 0x00A487A0
Pathfinding::AreaGridMap::AreaGridMap()
{
    defaultValue = 0;
}

// FUNCTION: 0x00A487D0
Pathfinding::AreaGridMap::~AreaGridMap()
{
    Clear();
}

static __forceinline unsigned int ReadDwordDef(Gff4::StructReader &reader, Gff4::Field *field, unsigned int fallback)
{
    return reader.ReadDword(field, &fallback);
}

static __forceinline float ReadFloatDef(Gff4::StructReader &reader, Gff4::Field *field, float fallback)
{
    return reader.ReadFloat(field, &fallback);
}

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
Pathfinding::MapAbstractionBuilder::~MapAbstractionBuilder()
{
}

// FUNCTION: 0x00A48900
void Pathfinding::AreaGridEntry::Load(Gff4::StructReader key, bool loadAbstraction, void *extra)
{
    static const float s_minCellSize = 0.01f;
    Gff4::TemplateView lightView;
    Gff4::Field *field = key.GetTemplateView().FindFieldById(Gff4::FieldId::AreaGridArea);
    if (field)
    {
        Gff4::StructReader reader = key.GetStructField(field);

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

// 0x00842950 is the compiler-emitted COMDAT for entries.insert(...) instantiated in this TU.
// FUNCTION: 0x00842950 std::_Tree<std::_Tmap_traits<int,Pathfinding::AreaGridEntry *,std::less<int>,std::allocator<std::pair<int const ,Pathfinding::AreaGridEntry *> >,0> >::insert
// FUNCTION: 0x00A48E30
bool Pathfinding::AreaGridMap::AddAreaGrid(int areaId, unsigned int s0, AreaGridBounds bounds, void *extra)
{
    if (Find(areaId) == 0)
    {
        AreaGridEntry *node = new AreaGridEntry(bounds, true, extra);
        node->areaId = areaId;
        node->gridFlags = s0;
        bounds.v1 = (unsigned int)node;
        bounds.v0 = areaId;
        entries.insert(*reinterpret_cast<std::pair<const int, AreaGridEntry *> *>(&bounds.v0));
    }
    return true;
}
