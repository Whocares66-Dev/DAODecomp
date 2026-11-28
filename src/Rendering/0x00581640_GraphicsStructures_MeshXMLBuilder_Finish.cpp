#include <stddef.h>
#include <string.h>
#define _interlockedbittestandset sdk_interlockedbittestandset
#define _interlockedbittestandreset sdk_interlockedbittestandreset
#include "GraphicsStructures/MeshChunkXMLBuilder.h"
#undef _interlockedbittestandset
#undef _interlockedbittestandreset
#include "ECBase/ECString.h"
#include "GraphicsStructures/MeshChunk.h"
namespace GraphicsStructures
{
class MeshChunkXMLBuilder;
}
namespace std
{
template <> class vector<unsigned int, allocator<unsigned int> >
{
  public:
    typedef unsigned int T;
    int allocatorStorage;
    T *first;
    T *last;
    T *limit;
    class iterator
    {
      public:
        const vector *owner;
        T *ptr;
        iterator(T *p, const vector *v)
        {
            if (!(v != 0 && v->first <= p && p <= v->last))
                _invalid_parameter_noinfo();
            owner = v;
            ptr = p;
        }
        T &operator*() const
        {
            if (!owner)
                _invalid_parameter_noinfo();
            if (!(ptr < owner->last))
                _invalid_parameter_noinfo();
            return *ptr;
        }
        T *operator->() const
        {
            return &**this;
        }
        iterator &operator++()
        {
            if (!owner)
                _invalid_parameter_noinfo();
            if (!(ptr < owner->last))
                _invalid_parameter_noinfo();
            ++ptr;
            return *this;
        }
        bool operator==(const iterator &other) const
        {
            if (!(owner != 0 && owner == other.owner))
                _invalid_parameter_noinfo();
            return ptr == other.ptr;
        }
        bool operator!=(const iterator &other) const
        {
            return !(*this == other);
        }
    };
    iterator begin()
    {
        return iterator(first, this);
    }
    iterator end()
    {
        return iterator(last, this);
    }
    unsigned size() const
    {
        return first == 0 ? 0 : last - first;
    }
    unsigned capacity() const
    {
        return first == 0 ? 0 : limit - first;
    }
    bool empty() const
    {
        return size() == 0;
    }
    T &front()
    {
        return *begin();
    }
    iterator insert(iterator, const T &);
    void push_back(T value, const T &slowValue)
    {
        if (size() < capacity())
        {
            T *dest = last;
            *dest++ = value;
            last = dest;
        }
        else
            insert(end(), slowValue);
    }
};

template <>
class vector<GraphicsStructures::MeshChunkXMLBuilder *, allocator<GraphicsStructures::MeshChunkXMLBuilder *> >
{
  public:
    typedef GraphicsStructures::MeshChunkXMLBuilder *T;
    int allocatorStorage;
    T *first;
    T *last;
    T *limit;
    class iterator
    {
      public:
        const vector *owner;
        T *ptr;
        iterator(T *p, const vector *v)
        {
            if (!(v != 0 && v->first <= p && p <= v->last))
                _invalid_parameter_noinfo();
            owner = v;
            ptr = p;
        }
        T &operator*() const
        {
            if (!owner)
                _invalid_parameter_noinfo();
            if (!(ptr < owner->last))
                _invalid_parameter_noinfo();
            return *ptr;
        }
        T *operator->() const
        {
            return &**this;
        }
        iterator &operator++()
        {
            if (!owner)
                _invalid_parameter_noinfo();
            if (!(ptr < owner->last))
                _invalid_parameter_noinfo();
            ++ptr;
            return *this;
        }
        bool operator==(const iterator &other) const
        {
            if (!(owner != 0 && owner == other.owner))
                _invalid_parameter_noinfo();
            return ptr == other.ptr;
        }
        bool operator!=(const iterator &other) const
        {
            return !(*this == other);
        }
    };
    iterator begin()
    {
        return iterator(first, this);
    }
    iterator end()
    {
        return iterator(last, this);
    }
    unsigned size() const
    {
        return first == 0 ? 0 : last - first;
    }
    unsigned capacity() const
    {
        return first == 0 ? 0 : limit - first;
    }
    bool empty() const
    {
        return size() == 0;
    }
    T &front()
    {
        return *begin();
    }
    iterator insert(iterator, const T &);
    void push_back(T value, const T &slowValue)
    {
        if (size() < capacity())
        {
            T *dest = last;
            *dest++ = value;
            last = dest;
        }
        else
            insert(end(), slowValue);
    }
};

} // namespace std
namespace Graphics
{
class GraphicsDriver
{
  public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void *CreateVertexBuffer(void *, int, int, int, bool, int);
    virtual void *CreateIndexBuffer(void *, int, int, int);
};
class Model
{
  public:
    char pad0[8];
    ECBase::ECString name;
    int version;
    GraphicsDriver *driver;
    void *vertexBuffer;
    void *indexBuffer;
    int indexFormat;
    std::vector<unsigned int> chunks;
};
} // namespace Graphics
namespace Stub
{
class Holder
{
  public:
    Graphics::Model *GetDword_0x0();
};
} // namespace Stub
namespace GraphicsStructures
{
class MeshXMLBuilder : public XMLBuilder
{
  public:
    ECBase::ECString name;
    int version;
    Stub::Holder model;
    int pad2c;
    std::vector<MeshChunkXMLBuilder *> chunks;
    void Finish();
    void WriteIndexFormat();
    void WriteVertexAndIndexData(int, int, int, int, bool);
};
} // namespace GraphicsStructures
// FUNCTION: 0x00581640
void GraphicsStructures::MeshXMLBuilder::Finish()
{
    model.GetDword_0x0()->name = name;
    model.GetDword_0x0()->version = version;
    unsigned int indexBytes, vertexBytes, indexOffset;
    indexBytes = 0;
    vertexBytes = 0;
    indexOffset = 0;
    if (!chunks.empty())
    {
#pragma pack(push, 1)
        struct
        {
            unsigned int value;
        } finish;
#pragma pack(pop)
        bool submitFlag;
        submitFlag = false;
        MeshChunkXMLBuilder *firstChunk = chunks.front();
        model.GetDword_0x0()->indexFormat = firstChunk->streams.unk0;
        union {
            void *vertices;
            union {
                unsigned __int64 q;
                struct
                {
                    unsigned low, high;
                } w;
            } n;
        } storage;
        std::vector<MeshChunkXMLBuilder *>::iterator it = chunks.begin();
        while (it != chunks.end())
        {
            ((MeshChunk *)(*it)->meshChunk)->unk40 = 0;
            ((MeshChunk *)(*it)->meshChunk)->unk44 = vertexBytes;
            ((MeshChunk *)(*it)->meshChunk)->unk50 = indexOffset;

            storage.n.q = ((*it)->streams.unk0 == 0 ? 2u : 4u) * (*it)->unk4C;
            indexBytes += 16 + storage.n.w.low - (storage.n.w.low & 15);
            storage.n.q = ((MeshChunk *)(*it)->meshChunk)->vertexSize * (*it)->unk50;
            vertexBytes += 16 + storage.n.w.low - (storage.n.w.low & 15);
            indexOffset += (*it)->unk4C;
            submitFlag = (*it)->unk84;
            ++it;
        }
        storage.vertices = ::operator new(vertexBytes);
        memset(storage.vertices, 0, vertexBytes);
        void *indices = 0;
        if (indexBytes > 0)
        {
            indices = ::operator new(indexBytes);
            memset(indices, 0, indexBytes);
        }
        std::vector<MeshChunkXMLBuilder *>::iterator it2 = chunks.begin();
        while (it2 != chunks.end())
        {
            MeshChunkXMLBuilder *chunk = *it2;
            const unsigned vertexCount = chunk->unk50;
            MeshChunk *descriptor = ((MeshChunk *)chunk->meshChunk);
            const unsigned bytes = vertexCount * descriptor->vertexSize;
            memcpy((char *)storage.vertices + descriptor->unk44, chunk->buf58, bytes);
            if ((int)((MeshChunk *)chunk->meshChunk)->indexCount > 0)
            {
                int size = 2 + 2 * (chunk->streams.unk0 != 0);
                memcpy((char *)indices + ((MeshChunk *)chunk->meshChunk)->unk50 * size, chunk->buf5c,
                       chunk->unk4C * size);
            }
            unsigned int chunkValue = reinterpret_cast<unsigned>(chunk->TakeMeshChunk());
            finish.value = chunkValue;
            model.GetDword_0x0()->chunks.push_back(chunkValue, finish.value);
            ++it2;
        }
        WriteVertexAndIndexData((int)storage.vertices, (int)indices, vertexBytes,
                                static_cast<const volatile unsigned &>(indexBytes), submitFlag);
        if (model.GetDword_0x0()->driver)
        {
            void *vb =
                model.GetDword_0x0()->driver->CreateVertexBuffer(storage.vertices, vertexBytes, 2, 1, submitFlag, 0);
            model.GetDword_0x0()->vertexBuffer = vb;
            if (indexBytes > 0)
            {
                Graphics::GraphicsDriver *__restrict driver = model.GetDword_0x0()->driver;
                model.GetDword_0x0()->indexBuffer =
                    driver->CreateIndexBuffer(indices, indexBytes, 2, model.GetDword_0x0()->indexFormat);
            }
            else
            {
                model.GetDword_0x0()->indexBuffer = 0;
            }
        }
        ::operator delete(storage.vertices);
        ::operator delete(indices);
    }
    WriteIndexFormat();
}
