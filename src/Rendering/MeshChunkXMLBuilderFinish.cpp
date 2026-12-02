#include "GraphicsStructures/MeshChunkXMLBuilder.h"
#include "GraphicsStructures/StreamDataXMLBuilder.h"
#include "GraphicsStructures/MeshChunk.h"
#include "GraphicsStructures/VertexElement.h"
#include "ECBase/ECDynArray.h"
#include "Math/Sphere.h"
#include "Math/AABB.h"
#include "Math/Vector4f.h"
#include <algorithm>
#include <math.h>
#include <string.h>
#include <xmmintrin.h>

namespace GraphicsStructures
{

VertexElement *__cdecl GroupVertexElementsByStream(VertexElement *elements, unsigned int count);
float *__cdecl ConvertFloat16ToFloat32(float *out, unsigned short *in, unsigned int count);

static void FindIndexRange32(const unsigned int *indices, unsigned int count, unsigned int &minIndex,
                             unsigned int &maxIndex)
{
    for (unsigned int i = 0; i < count; ++i)
    {
        if (indices[i] < minIndex)
        {
            minIndex = indices[i];
        }
        if (indices[i] > maxIndex)
        {
            maxIndex = indices[i];
        }
    }
}

static void FindIndexRange16(const unsigned short *indices, unsigned int count, unsigned int &minIndex,
                             unsigned int &maxIndex)
{
    for (unsigned int i = 0; i < count; ++i)
    {
        if (indices[i] < minIndex)
        {
            minIndex = indices[i];
        }
        if (indices[i] > maxIndex)
        {
            maxIndex = indices[i];
        }
    }
}

} // namespace GraphicsStructures

// The extra-stream arrays use the out-of-line vector cleanup in this unit.
template __declspec(noinline) void std::vector<char *>::_Tidy() throw();
template __declspec(noinline) void std::vector<int>::_Tidy() throw();
template __declspec(noinline) void std::vector<unsigned char>::_Tidy() throw();

template <> __forceinline ECBase::ECDynArray<char *>::~ECDynArray()
{
}
template <> __forceinline ECBase::ECDynArray<int>::~ECDynArray()
{
}
template <> __forceinline ECBase::ECDynArray<unsigned char>::~ECDynArray()
{
}

__forceinline Math::Sphere::Sphere(const void *point, const void *r) : center()
{
    const float *xyz = static_cast<const float *>(point);
    center.x = xyz[0];
    center.y = xyz[1];
    center.z = xyz[2];
    radius = *static_cast<const float *>(r);
}

inline Math::Sphere::~Sphere()
{
}
inline Math::CollisionObject::~CollisionObject()
{
}

typedef std::vector<GraphicsStructures::StreamDataXMLBuilder *>::iterator StreamIterator;

static __forceinline GraphicsStructures::StreamDataXMLBuilder *StreamAt(const StreamIterator &it)
{
    return *it;
}

// FUNCTION: 0x00581BE0
void GraphicsStructures::MeshChunkXMLBuilder::Finish()
{
    reinterpret_cast<MeshChunk *>(meshChunk)->name = name;

    if (streams.ids.size() == 0)
    {
        buildFailed = true;
        return;
    }

    unsigned int vertexStride = 0;
    VertexElement *elements = new VertexElement[streams.ids.size()];
    std::vector<unsigned int> seenUsages;

    StreamDataXMLBuilder *countSource = reinterpret_cast<StreamDataXMLBuilder *>(streams.ids[0]);
    StreamDataXMLBuilder *freqSource = reinterpret_cast<StreamDataXMLBuilder *>(streams.ids[0]);
    vertexCount = freqSource->GetFrequency() * countSource->GetElementCount();
    if (vertexCount == 0)
    {
        delete[] elements;
        buildFailed = true;
        return;
    }

    bool hasIndices = false;
    unsigned int nextStreamIdx = 1;
    ECBase::ECDynArray<char *> extraBufs(0);
    ECBase::ECDynArray<int> extraCounts(0);
    ECBase::ECDynArray<int> extraStrides(0);
    ECBase::ECDynArray<int> extraFreqs(0);
    ECBase::ECDynArray<unsigned char> extraLooping(0);
    ECBase::ECDynArray<unsigned char> extraInstanced(0);

    bool allInstanced = true;
    StreamIterator it;
    for (it = streams.ids.begin(); it != streams.ids.end(); ++it)
    {
        if (!StreamAt(it)->HasSemantic() || !StreamAt(it)->IsInstanced())
        {
            allInstanced = false;
            break;
        }
    }

    unsigned int elemIdx = 0;
    for (it = streams.ids.begin(); it != streams.ids.end(); ++it)
    {
        if (reinterpret_cast<StreamDataXMLBuilder *>(*it)->isEmpty == 1)
        {
            buildFailed = true;
            break;
        }
        if (StreamAt(it)->HasSemantic() == true)
        {
            bool isMain = false;
            if (allInstanced == true)
            {
                allVertexStreamsInstanced = true;
                reinterpret_cast<MeshChunk *>(meshChunk)->instanceCount = StreamAt(it)->GetElementCount();
                isMain = true;
            }
            else if (StreamAt(it)->GetFrequency() == 1 && StreamAt(it)->IsInstanced() != true &&
                     StreamAt(it)->IsLooping() != true)
            {
                isMain = true;
            }
            if (isMain)
            {
                elements[elemIdx].stream = 0;
                elements[elemIdx].offset = vertexStride;
                vertexStride += StreamAt(it)->GetStride();
            }
            else
            {
                elements[elemIdx].stream = nextStreamIdx++;
                elements[elemIdx].offset = 0;
                // The builder queries both virtual accessors again for the allocation.
                int streamBytes = StreamAt(it)->GetElementCount() * StreamAt(it)->GetStride();
                (void)streamBytes;
                StreamDataXMLBuilder *countSource = StreamAt(it);
                StreamDataXMLBuilder *strideSource = StreamAt(it);
                char *buf = new char[strideSource->GetStride() * countSource->GetElementCount()];
                memset(buf, 0, StreamAt(it)->GetElementCount() * StreamAt(it)->GetStride());
                extraBufs.push_back(buf);
                extraStrides.push_back(StreamAt(it)->GetStride());
                extraFreqs.push_back(StreamAt(it)->GetFrequency());
                extraCounts.push_back(StreamAt(it)->GetElementCount());
                if (StreamAt(it)->GetFrequency() == 1)
                {
                    if (StreamAt(it)->IsLooping() == true)
                    {
                        extraLooping.push_back(1);
                        extraInstanced.push_back(0);
                    }
                    else if (StreamAt(it)->IsInstanced() == true)
                    {
                        extraLooping.push_back(0);
                        extraInstanced.push_back(1);
                    }
                    else
                    {
                        extraLooping.push_back(0);
                        extraInstanced.push_back(0);
                    }
                }
                else
                {
                    extraLooping.push_back(0);
                    extraInstanced.push_back(0);
                }
            }
            elements[elemIdx].type = StreamAt(it)->GetDataType();
            elements[elemIdx].usage = StreamAt(it)->GetUsage();
            elements[elemIdx].usageIndex =
                (int)std::count(seenUsages.begin(), seenUsages.end(), (unsigned int)StreamAt(it)->GetUsage());
            seenUsages.push_back((unsigned int)StreamAt(it)->GetUsage());
            ++elemIdx;
            continue;
        }
        if (StreamAt(it)->IsSignaled() == true)
        {
            hasIndices = true;
            indexCount = StreamAt(it)->GetIndexCount();
            streams.indexFormat = StreamAt(it)->GetIndexType();
            primitiveType = StreamAt(it)->GetPrimitiveType();
        }
    }

    if (buildFailed == true)
    {
        delete[] elements;
        unsigned int count = extraBufs.InlineSize();
        for (unsigned int i = 0; i < count; ++i)
        {
            delete[] extraBufs[i];
        }
        return;
    }

    unsigned int numElements = (unsigned int)streams.ids.size();
    if (hasIndices == true)
    {
        --numElements;
    }
    elements[numElements].stream = -1;

    reinterpret_cast<MeshChunk *>(meshChunk)->vertexSize = vertexStride;
    reinterpret_cast<MeshChunk *>(meshChunk)->storedVertexCount = vertexCount;
    reinterpret_cast<MeshChunk *>(meshChunk)->indexCount = indexCount;
    reinterpret_cast<MeshChunk *>(meshChunk)->primitiveType = primitiveType;
    reinterpret_cast<MeshChunk *>(meshChunk)->indexFormat = streams.indexFormat;

    if (!LogOptimization())
    {
        buildFailed = true;
    }

    Math::Vector4f minPos(0.0f, 0.0f, 0.0f);
    Math::Vector4f maxPos(0.0f, 0.0f, 0.0f);
    bool firstPos = true;

    buf58 = new char[vertexCount * vertexStride];
    memset(buf58, 0, vertexCount * vertexStride);
    buf5c = new char[(streams.indexFormat != 0 ? 4 : 2) * indexCount];
    memset(buf5c, 0, (streams.indexFormat != 0 ? 4 : 2) * indexCount);

    StreamIterator indexIter;
    unsigned int declIdx = 0;
    for (it = streams.ids.begin(); it != streams.ids.end(); ++it)
    {
        if (StreamAt(it)->HasSemantic())
        {
            for (int v = 0; v < StreamAt(it)->GetElementCount(); ++v)
            {
                bool isMain = false;
                if (allInstanced == true)
                {
                    isMain = true;
                }
                else if (StreamAt(it)->GetFrequency() == 1 && StreamAt(it)->IsInstanced() != true &&
                         StreamAt(it)->IsLooping() != true)
                {
                    isMain = true;
                }
                if (isMain)
                {
                    memcpy(buf58 + elements[declIdx].offset + v * vertexStride,
                           (char *)StreamAt(it)->GetColumnCount() + v * StreamAt(it)->GetStride(),
                           StreamAt(it)->GetStride());
                    if (elements[declIdx].usage == 0)
                    {
                        Math::Vector4f pos(0.0f, 0.0f, 0.0f);
                        if (elements[declIdx].type == 3 || elements[declIdx].type == 2)
                        {
                            const float *xyz = reinterpret_cast<const float *>(
                                reinterpret_cast<const char *>(StreamAt(it)->GetColumnCount()) +
                                v * StreamAt(it)->GetStride());
                            Math::Vector4f tmp;
                            if (!xyz)
                            {
                                memset(&tmp.x, 0, 3 * sizeof(float));
                            }
                            else
                            {
                                memcpy(&tmp.x, xyz, 3 * sizeof(float));
                            }
                            pos.v = tmp.v;
                        }
                        else if (elements[declIdx].type == 0x10)
                        {
                            ConvertFloat16ToFloat32(&pos.x,
                                                    (unsigned short *)((char *)StreamAt(it)->GetColumnCount() +
                                                                       v * StreamAt(it)->GetStride()),
                                                    3);
                        }
                        if (firstPos)
                        {
                            firstPos = false;
                            maxPos.x = pos.x;
                            maxPos.y = pos.y;
                            maxPos.z = pos.z;
                            minPos.v = maxPos.v;
                        }
                        else
                        {
                            minPos.v = _mm_min_ps(minPos.v, pos.v);
                            maxPos.v = _mm_max_ps(maxPos.v, pos.v);
                        }
                    }
                }
                else
                {
                    memcpy(extraBufs[elements[declIdx].stream - 1] + v * StreamAt(it)->GetStride(),
                           (char *)StreamAt(it)->GetColumnCount() + v * StreamAt(it)->GetStride(),
                           StreamAt(it)->GetStride());
                }
            }
        }
        else
        {
            indexIter = it;
        }
        ++declIdx;
    }

    Math::Vector4f sum;
    sum.v = _mm_add_ps(minPos.v, maxPos.v);
    float cx = (float)(sum.x * 0.5);
    float cy = (float)(sum.y * 0.5);
    float cz = (float)(sum.z * 0.5);
    Math::Vector4f center(cx, cy, cz);
    Math::Vector4f diff;
    diff.v = _mm_sub_ps(minPos.v, center.v);
    float radius = sqrtf(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z);

    Math::Sphere sphere(&center, &radius);
    Math::AABB aabb;
    aabb.min.v = minPos.v;
    aabb.max.v = maxPos.v;
    reinterpret_cast<MeshChunk *>(meshChunk)->SetBounds(&sphere, &aabb);

    VertexElement *grouped = GroupVertexElementsByStream(elements, numElements);
    reinterpret_cast<MeshChunk *>(meshChunk)->vertexElements = grouped;

    if (hasIndices == true)
    {
        memcpy(buf5c, (void *)StreamAt(indexIter)->GetColumnCount(), (streams.indexFormat != 0 ? 4 : 2) * indexCount);
    }

    unsigned int minIdx = 0xFFFFFFFF;
    unsigned int maxIdx = 0;
    if (streams.indexFormat == 1)
    {
        FindIndexRange32(reinterpret_cast<const unsigned int *>(buf5c), indexCount, minIdx, maxIdx);
    }
    else
    {
        FindIndexRange16(reinterpret_cast<const unsigned short *>(buf5c), indexCount, minIdx, maxIdx);
    }
    reinterpret_cast<MeshChunk *>(meshChunk)->unk48 = minIdx;
    reinterpret_cast<MeshChunk *>(meshChunk)->vertexCount = maxIdx - minIdx + 1;

    if (reinterpret_cast<MeshChunk *>(meshChunk)->indexData != 0)
    {
        delete[] (char *)reinterpret_cast<MeshChunk *>(meshChunk)->indexData;
    }
    reinterpret_cast<MeshChunk *>(meshChunk)->indexData = new char[vertexCount * vertexStride];
    memset(reinterpret_cast<MeshChunk *>(meshChunk)->indexData, 0, vertexCount * vertexStride);
    memcpy(reinterpret_cast<MeshChunk *>(meshChunk)->indexData, buf58,
           reinterpret_cast<MeshChunk *>(meshChunk)->storedVertexCount *
               reinterpret_cast<MeshChunk *>(meshChunk)->vertexSize);

    if (reinterpret_cast<MeshChunk *>(meshChunk)->vertexData != 0)
    {
        delete[] (char *)reinterpret_cast<MeshChunk *>(meshChunk)->vertexData;
        reinterpret_cast<MeshChunk *>(meshChunk)->vertexData = 0;
    }
    if (hasIndices)
    {
        reinterpret_cast<MeshChunk *>(meshChunk)->vertexData =
            new char[(streams.indexFormat != 0 ? 4 : 2) * indexCount];
        memset(reinterpret_cast<MeshChunk *>(meshChunk)->vertexData, 0,
               (streams.indexFormat != 0 ? 4 : 2) * indexCount);
        memcpy(reinterpret_cast<MeshChunk *>(meshChunk)->vertexData, buf5c,
               (streams.indexFormat != 0 ? 4 : 2) * indexCount);
    }

    reinterpret_cast<MeshChunk *>(meshChunk)->vertexByteOffset = s3.b;
    reinterpret_cast<MeshChunk *>(meshChunk)->startIndex = s3.c;

    if (flatRef.file != 0)
    {
        WriteChunkHeader();
        WriteVertexDeclarators(reinterpret_cast<const VertexDeclarator *>(grouped), (unsigned int)streams.ids.size());
        Math::Vector4f sp(sphere.center.x, sphere.center.y, sphere.center.z, sphere.radius);
        Math::Vector4f bmax(aabb.max.x, aabb.max.y, aabb.max.z, 1.0f);
        Math::Vector4f bmin(aabb.min.x, aabb.min.y, aabb.min.z, 1.0f);
        WriteBounds(&bmin.x, &bmax.x, &sp.x);
    }

    // Chunk records advance to the next 16-byte boundary, even for aligned lengths.
    unsigned __int64 chunkBytes = (streams.indexFormat != 0 ? 4u : 2u) * indexCount;
    s3.a = 16 + static_cast<unsigned>(chunkBytes) - (static_cast<unsigned>(chunkBytes) & 15);
    chunkBytes = reinterpret_cast<MeshChunk *>(meshChunk)->vertexSize * vertexCount;
    s3.b += 16 + static_cast<unsigned>(chunkBytes) - (static_cast<unsigned>(chunkBytes) & 15);
    s3.c += indexCount;
}
