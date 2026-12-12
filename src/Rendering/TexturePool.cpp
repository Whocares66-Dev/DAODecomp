// The original translation unit of 0x008477B0..0x00849B90 (TexturePool).

#include "PCH/GraphicsPCH.h"
#include "TexManager.h"
#include "TexManager/TexturePool.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "Eclipse/IGraphicsInternal.h"
#include "Graphics/GraphicsDriver.h"
#include "Graphics/Texture2D.h"
#include "Multithreading/ScopedLock.h"

extern Eclipse::IGraphicsInternal *g_graphics;

typedef ECBase::ECDynArray<TexManager::PoolEntry> PoolEntries;

typedef Map<TexManager::TextureShape, PoolEntries> ShapeTable;

namespace TexManager
{
extern bool g_texturePoolEnabled;
}

static inline TexManager::TexturePool::Spec DefaultTexturePoolSpec()
{
    TexManager::TexturePool::Spec s;
    s.a = 0;
    s.b = 0;
    s.c = 0;
    s.d = 0;
    s.e = 0;
    s.count = 0;
    return s;
}

// FUNCTION: 0x00AD3AC0 `dynamic initializer for 'ECBase::ECDynArray<TexManager::TexturePool::Spec>::s_default''
template <>
TexManager::TexturePool::Spec ECBase::ECDynArray<TexManager::TexturePool::Spec>::s_default = DefaultTexturePoolSpec();

// FUNCTION: 0x00AD3AF0 `dynamic initializer for 'ECBase::ECDynArray<TexManager::PoolEntry>::s_default''
template <> TexManager::PoolEntry ECBase::ECDynArray<TexManager::PoolEntry>::s_default = TexManager::PoolEntry();

// FUNCTION: 0x008477B0
void TexManager::TexturePool::AddTextureSize(Graphics::TextureInternal *texture)
{
    int memory = 0;
    int videoMemory = 0;
    texture->GetMemoryFootprint(&memory, &videoMemory);
    unk64 += memory;
    pooledBytes += videoMemory;
}

// FUNCTION: 0x008477F0
void TexManager::TexturePool::SubtractTextureSize(Graphics::TextureInternal *texture)
{
    int memory = 0;
    int videoMemory = 0;
    texture->GetMemoryFootprint(&memory, &videoMemory);
    unk64 -= memory;
    pooledBytes -= videoMemory;
}

// FUNCTION: 0x00847830
Graphics::TextureInternal *TexManager::TexturePool::CreatePooledDeviceTexture(const TextureShape *shape,
                                                                              Graphics::GraphicsDriver *renderer)
{
    Graphics::Texture2D *texture = renderer->CreateTexture2D(shape->a, shape->b, shape->c, 0, shape->d, shape->e);
    if (texture == 0)
    {
        return 0;
    }
    texture->flag1C = true;
    return texture;
}

// FUNCTION: 0x00847870
bool TexManager::TextureShape::operator<(const TextureShape &other) const
{
    return (a < other.a) || (a == other.a && b < other.b) || (a == other.a && b == other.b && c < other.c) ||
           (a == other.a && b == other.b && c == other.c && d < other.d) ||
           (a == other.a && b == other.b && c == other.c && d == other.d && e < other.e);
}

// FUNCTION: 0x008478F0
void TexManager::EnableTexturePool()
{
    g_texturePoolEnabled = true;
}

// FUNCTION: 0x00847900 std::vector<TexManager::TexturePool::Spec>::size
// FUNCTION: 0x00847920 std::_Fill<TexManager::TexturePool::Spec *,TexManager::TexturePool::Spec>
// FUNCTION: 0x00847960 std::_Copy_opt<TexManager::TexturePool::Spec *,TexManager::TexturePool::Spec *>
// FUNCTION: 0x008479A0 std::_Copy_backward_opt<TexManager::TexturePool::Spec *,TexManager::TexturePool::Spec *>
// FUNCTION: 0x008479F0 std::_Tree<std::_Tmap_traits<TexManager::TextureShape,ECBase::ECDynArray<TexManager::PoolEntry> > >::_Lbound
// FUNCTION: 0x00847A30 std::_Tree<std::_Tmap_traits<TexManager::TextureShape,ECBase::ECDynArray<TexManager::PoolEntry> > >::_Lrotate
// FUNCTION: 0x00847A80 std::_Uninit_copy<TexManager::TexturePool::Spec *,TexManager::TexturePool::Spec *>
// FUNCTION: 0x00847AD0 std::_Tree<std::_Tmap_traits<TexManager::TextureShape,ECBase::ECDynArray<TexManager::PoolEntry> > >::_Buynode
// FUNCTION: 0x00847B10 stdext::unchecked_copy<TexManager::TexturePool::Spec *,TexManager::TexturePool::Spec *>
// FUNCTION: 0x00847B70 std::_Tree<std::_Tmap_traits<TexManager::TextureShape,ECBase::ECDynArray<TexManager::PoolEntry> > >::find

// FUNCTION: 0x00847BE0 Map<TexManager::TextureShape,ECBase::ECDynArray<TexManager::PoolEntry> >::TryFind

// FUNCTION: 0x00847C40 std::vector<TexManager::TexturePool::Spec>::_Ufill

// FUNCTION: 0x00847C80
void TexManager::TexturePool::RecreateTextures()
{
    if (g_graphics->f_c8)
    {
        ShapeTable::Iterator it;
        for (shapes.Begin(it); it.valid; shapes.Next(it))
        {
            PoolEntries &entries = const_cast<PoolEntries &>(shapes.Value(it));
            for (unsigned i = 0; i < entries.size(); ++i)
            {
                if (entries[i].inUse)
                {
                    entries[i].texture->flag1C = false;
                    Graphics::GetSubmitDriver()->DestroyTexture(entries[i].texture);
                    D3DDriver::D3DGraphicsDriverManager *manager = D3DDriver::D3DGraphicsDriverManager::Get();
                    const TextureShape *shape;
                    if (it.valid)
                        shape = &it.it->first;
                    else
                        shape = &shapes.key;
                    PoolEntry &entry = entries[i];
                    entry.texture = CreatePooledDeviceTexture(shape, manager->GetCurrentDriver());
                }
            }
        }
    }
}

// FUNCTION: 0x00847E80 ECBase::ECDynArray<TexManager::PoolEntry>::VectorEraseAt

// FUNCTION: 0x00847F20 std::vector<TexManager::TexturePool::Spec>::_Insert_n

// FUNCTION: 0x008481F0
void TexManager::TexturePool::DestroyFreeTextures(int limit)
{
    if (freeCount <= 0)
    {
        return;
    }

    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    int destroyed = 0;
    ShapeTable::Iterator cursor((ShapeTable::Iterator::UninitTag()));
    shapes.Begin(cursor);
    while (cursor.valid)
    {
        PoolEntries &entries = const_cast<PoolEntries &>(shapes.Value(cursor));
        for (unsigned index = 0; index < entries.size(); ++index)
        {
            if (entries[index].inUse == true)
            {
                SubtractTextureSize(entries[index].texture);
                entries[index].texture->flag1C = false;
                Graphics::GraphicsDriver *driver = Graphics::GetSubmitDriver();
                driver->DestroyTexture(entries[index].texture);
                entries[index].texture = 0;
                entries.VectorEraseAt(index);
                --freeCount;
                ++destroyed;
                --index;
                if (destroyed >= limit)
                {
                    return;
                }
            }
        }
        shapes.Next(cursor);
    }
}

// FUNCTION: 0x00848410
void TexManager::TexturePool::ReleaseTexture(Graphics::TextureInternal *ptr)
{
    Graphics::TextureInternal *texture = ptr;
    if (!g_texturePoolEnabled)
    {
        if (texture)
        {
            delete texture;
        }
        return;
    }
    if (pooledBytes >= 0x9600000)
    {
        DestroyFreeTextures(10);
    }

    TextureShape shape;
    shape.a = texture->GetWidth();
    shape.b = texture->GetHeight();
    shape.c = texture->GetLevels();
    shape.d = texture->GetFormat();
    shape.e = texture->GetPool();

    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    ShapeTable::Iterator found((ShapeTable::Iterator::UninitTag()));
    found = shapes.TryFind(shape);
    if (found.valid)
    {
        PoolEntries &entries = *shapes.ValuePtr(found);
        for (unsigned i = 0; i < entries.size(); ++i)
        {
            if (entries[i].texture == texture)
            {
                if (entries[i].texture && entries[i].texture->HasDeviceTexture())
                {
                    entries[i].inUse = true;
                    ++freeCount;
                }
                else
                {
                    entries[i].texture->flag1C = false;
                    SubtractTextureSize(entries[i].texture);
                    Graphics::GraphicsDriver *driver = Graphics::GetSubmitDriver();
                    driver->DestroyTexture(entries[i].texture);
                    entries.VectorEraseAt(i);
                }
                break;
            }
        }
    }
}

// FUNCTION: 0x00848690 std::pair<TexManager::TextureShape const,ECBase::ECDynArray<TexManager::PoolEntry> >::~pair

// FUNCTION: 0x008486A0 std::vector<TexManager::TexturePool::Spec>::reserve

// FUNCTION: 0x008487C0 std::vector<TexManager::TexturePool::Spec>::resize

// FUNCTION: 0x008488A0 ECBase::ECDynArray<TexManager::TexturePool::Spec>::Reserve

namespace ECBase
{
// FUNCTION: 0x008488E0 ECBase::ECDynArray<TexManager::TexturePool::Spec>::ECDynArray
// the default element is all zero words

template <> inline void ECDynArrayResizeDefault(std::vector<TexManager::TexturePool::Spec> &v, unsigned int n)
{
    TexManager::TexturePool::Spec zero;
    memset(&zero, 0, sizeof zero);
    v.resize(n, zero);
}
} // namespace ECBase

// FUNCTION: 0x00848960 ECBase::ECDynArray<TexManager::PoolEntry>::ECDynArray
// FUNCTION: 0x008489C0 std::_Tree<std::_Tmap_traits<TexManager::TextureShape,ECBase::ECDynArray<TexManager::PoolEntry> > >::erase
// FUNCTION: 0x00848C90 std::_Tree<std::_Tmap_traits<TexManager::TextureShape,ECBase::ECDynArray<TexManager::PoolEntry> > >::_Erase
// FUNCTION: 0x00848CD0 std::_Tree_nod<std::_Tmap_traits<TexManager::TextureShape,ECBase::ECDynArray<TexManager::PoolEntry> > >::_Node::_Node
// FUNCTION: 0x00848D30 std::_Tree<std::_Tmap_traits<TexManager::TextureShape,ECBase::ECDynArray<TexManager::PoolEntry> > >::erase
// FUNCTION: 0x00848E00 std::_Tree<std::_Tmap_traits<TexManager::TextureShape,ECBase::ECDynArray<TexManager::PoolEntry> > >::_Buynode
// FUNCTION: 0x00848EA0 std::_Tree<std::_Tmap_traits<TexManager::TextureShape,ECBase::ECDynArray<TexManager::PoolEntry> > >::_Insert

// FUNCTION: 0x008490A0
void TexManager::TexturePool::DestroyAll()
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    ShapeTable::Iterator cursor;
    shapes.Begin(cursor);
    while (cursor.valid)
    {
        PoolEntries &entries = const_cast<PoolEntries &>(shapes.Value(cursor));
        for (unsigned i = 0; i < entries.size(); ++i)
        {
            entries[i].texture->flag1C = false;
            SubtractTextureSize(entries[i].texture);
            Graphics::GraphicsDriver *driver = Graphics::GetSubmitDriver();
            driver->DestroyTexture(entries[i].texture);
            entries[i].texture = 0;
        }
        shapes.Next(cursor);
    }
    shapes.entries.clear();
    freeCount = 0;
}

// FUNCTION: 0x00849290 std::_Tree<std::_Tmap_traits<TexManager::TextureShape,ECBase::ECDynArray<TexManager::PoolEntry> > >::insert
// FUNCTION: 0x00849380 std::map<TexManager::TextureShape,ECBase::ECDynArray<TexManager::PoolEntry> >::~map
// FUNCTION: 0x008493C0 std::_Tree<std::_Tmap_traits<TexManager::TextureShape,ECBase::ECDynArray<TexManager::PoolEntry> > >::insert

// FUNCTION: 0x008495B0 Map<TexManager::TextureShape,ECBase::ECDynArray<TexManager::PoolEntry> >::Map
template __declspec(noinline) ShapeTable::Map(PoolEntries value);

// FUNCTION: 0x00849650 Map<TexManager::TextureShape,ECBase::ECDynArray<TexManager::PoolEntry> >::~Map
// FUNCTION: 0x00849690 std::map<TexManager::TextureShape,ECBase::ECDynArray<TexManager::PoolEntry> >::operator[]

// FUNCTION: 0x00849780
TexManager::TexturePool::~TexturePool()
{
    DestroyAll();
}

#pragma inline_depth(0)
// FUNCTION: 0x00849820
void TexManager::TexturePool::PreallocateTextures()
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    Graphics::GraphicsDriver *renderer = D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver();
    unsigned i = 0;
    if (specs.size() > 0)
    {
        do
        {
            Spec *spec = &specs[i];
            unsigned k = 0;
            if (spec->count > 0)
            {
                do
                {
                    PoolEntry entry;
                    entry.texture = CreatePooledDeviceTexture(spec, renderer);
                    entry.inUse = true;
                    AddTextureSize(entry.texture);
                    std::vector<PoolEntry> &entries = shapes.entries[*spec];
                    entries.push_back(entry);
                    ++freeCount;
                    ++k;
                } while (k < spec->count);
            }
            ++i;
        } while (i < specs.size());
    }
}
#pragma inline_depth(255)

// FUNCTION: 0x00849960
bool TexManager::TexturePool::Initialize(const ECBase::ECString &)
{
    if (g_texturePoolEnabled)
    {
        DestroyAll();
        PreallocateTextures();
    }
    return true;
}

// FUNCTION: 0x00849980
Graphics::TextureInternal *TexManager::TexturePool::AcquireTexture(int width, int height, int mips, int format, int flags)
{
    TextureShape shape;
    shape.a = width;
    shape.b = height;
    shape.c = mips;
    shape.d = format;
    shape.e = flags;

    Graphics::GraphicsDriver *renderer = D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver();
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);

    if (!g_texturePoolEnabled)
    {
        return CreatePooledDeviceTexture(&shape, renderer);
    }

    ShapeTable::Iterator r((ShapeTable::Iterator::UninitTag()));
    r = shapes.TryFind(shape);
    if (r.valid)
    {
        ECBase::ECDynArray<PoolEntry> &entries = r.it->second;
        for (unsigned int i = 0; i < entries.size(); ++i)
        {
            if (entries[i].inUse)
            {
                entries[i].inUse = false;
                --freeCount;
                return entries[i].texture;
            }
        }
    }

    if (unk10 == 0)
    {
        Graphics::TextureInternal *tex = CreatePooledDeviceTexture(&shape, renderer);
        PoolEntry entry;
        entry.texture = tex;
        if (tex != 0)
        {
            entry.inUse = false;
            AddTextureSize(tex);
            std::vector<PoolEntry> &vec = shapes.entries[shape];
            vec.push_back(entry);
            return tex;
        }
    }
    return 0;
}

// FUNCTION: 0x00849B90
TexManager::TexturePool::TexturePool() : specs(0), unk10(0), shapes(PoolEntries(0)), mutex(true, 0)
{
    unk64 = 0;
    pooledBytes = 0;
    freeCount = 0;
    specs.Reserve(0x20);
    Initialize(L"");
}
