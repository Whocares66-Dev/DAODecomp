
// Stores one byte by passing its address and a length of 1 to the buffer's
// storeBuffer slot.
class Px8D8NxStream
{
  public:
    virtual ~Px8D8NxStream()
    {
    }
    virtual void readByte() = 0;
    virtual void readWord() = 0;
    virtual void readDword() = 0;
    virtual void readFloat() = 0;
    virtual void readDouble() = 0;
    virtual void readBuffer() = 0;
    virtual Px8D8NxStream &storeByte(unsigned char value) = 0;
    virtual void storeWord() = 0;
    virtual void storeDword() = 0;
    virtual void storeFloat() = 0;
    virtual void storeDouble() = 0;
    virtual Px8D8NxStream &storeBuffer(const void *buffer, unsigned int size) = 0;
};

namespace NXU
{
class MemoryWriteBuffer : public Px8D8NxStream
{
  public:
    virtual ~MemoryWriteBuffer();
    virtual void readByte();
    virtual void readWord();
    virtual void readDword();
    virtual void readFloat();
    virtual void readDouble();
    virtual void readBuffer();
    virtual Px8D8NxStream &storeByte(unsigned char value);
    virtual void storeWord();
    virtual void storeDword();
    virtual void storeFloat();
    virtual void storeDouble();
    virtual Px8D8NxStream &storeBuffer(const void *buffer, unsigned int size);
};
} // namespace NXU

namespace NXU
{

class ImportMemoryReadBuffer
{
  public:
    int pad0;
    unsigned int *cursor; // +0x4
    float readFloat();
};

} // namespace NXU

class Px8D8Vector3
{
  public:
    static float Dot3(const float *, const float *);
};
// FUNCTION: 0x008D8B60
float Px8D8Vector3::Dot3(const float *a, const float *b)
{
    return a[1] * b[1] + a[0] * b[0] + a[2] * b[2];
}
// Finds the index of the vector with the largest dot product.

namespace GraphicsStructures
{
class Array
{
  public:
    void SetCapacity(unsigned int n);
    int *Add(int a, int b, int c, int d);

  private:
    int *unk0;
    int unk4;
    int unk8;
};
} // namespace GraphicsStructures

void *__cdecl operator_new(unsigned int);
inline void *__cdecl operator new(unsigned int n)
{
    return operator_new(n);
}
namespace NXU
{
class float3
{
  public:
    float x, y, z;
    float3()
    {
        x = 0;
        y = 0;
        z = 0;
    }
    float3(float _x, float _y, float _z)
    {
        x = _x;
        y = _y;
        z = _z;
    }
};
class Plane
{
  public:
    float3 normal;
    float dist;
    Plane(const float3 &n, float d) : normal(n), dist(d)
    {
    }
    Plane() : normal(), dist(0)
    {
    }
};
template <class Type> class Array
{
  public:
    Type *element;
    int count, array_size;
    Type &operator[](int i)
    {
        return element[i];
    }
};
class ConvexH
{
  public:
    class HalfEdge
    {
      public:
        short ea;
        unsigned char v, p;
        HalfEdge(short a, unsigned char b, unsigned char c) : ea(a), v(b), p(c)
        {
        }
    };
    Array<float3> vertices;
    Array<HalfEdge> edges;
    Array<Plane> facets;
    ConvexH(int, int, int) throw();
};
} // namespace NXU
// Creates a unit cube convex hull.

// From src/ThirdParty_PhysX/0x008D86A0_FUN_008D86A0.cpp
// FUNCTION: 0x008D86A0
Px8D8NxStream &NXU::MemoryWriteBuffer::storeByte(unsigned char value)
{
    storeBuffer(&value, 1);
    return *this;
}

// From src/ThirdParty_PhysX/0x008D8870_NXU_ImportMemoryReadBuffer_readFloat.cpp
// FUNCTION: 0x008D8870
float NXU::ImportMemoryReadBuffer::readFloat()
{
    unsigned int *next = this->cursor + 1;
    unsigned int v = next[-1];
    this->cursor = next;
    return *(float *)&v;
}

// From src/ThirdParty_PhysX/0x008DA080_FUN_008DA080.cpp
// FUNCTION: 0x008DA080
int FUN_008DA080(const float *vectors, int count, const float *direction)
{
    int best = 0;
    int i = 1;
    if (i < count)
    {
        int bestOffset = 0;
        int offset = 3;
        do
        {
            if (Px8D8Vector3::Dot3(vectors + offset, direction) > Px8D8Vector3::Dot3(vectors + bestOffset, direction))
            {
                best = i;
                bestOffset = offset;
            }
            ++i;
            offset += 3;
        } while (i < count);
    }
    return best;
}

// From src/ThirdParty_PhysX/0x008DA9C0_FUN_008DA9C0.cpp
// FUNCTION: 0x008DA9C0
int *GraphicsStructures::Array::Add(int a, int b, int c, int d)
{
    int capacity = unk8;
    if (unk4 == capacity)
    {
        if (capacity != 0)
            capacity *= 2;
        else
            capacity = 0x10;
        SetCapacity(capacity);
    }
    int *item = unk0 + unk4 * 4;
    item[0] = a;
    item[1] = b;
    item[2] = c;
    item[3] = d;
    ++unk4;
    return unk0 + unk4 * 4 - 4;
}

// From src/ThirdParty_PhysX/0x008DADE0_FUN_008DADE0.cpp
// FUNCTION: 0x008DADE0
NXU::ConvexH *FUN_008DADE0()
{
    NXU::ConvexH *h = new NXU::ConvexH(8, 24, 6);
    h->vertices[0] = NXU::float3(0, 0, 0);
    h->vertices[1] = NXU::float3(0, 0, 1);
    h->vertices[2] = NXU::float3(0, 1, 0);
    h->vertices[3] = NXU::float3(0, 1, 1);
    h->vertices[4] = NXU::float3(1, 0, 0);
    h->vertices[5] = NXU::float3(1, 0, 1);
    h->vertices[6] = NXU::float3(1, 1, 0);
    h->vertices[7] = NXU::float3(1, 1, 1);
    h->facets[0] = NXU::Plane(NXU::float3(-1, 0, 0), 0);
    h->facets[1] = NXU::Plane(NXU::float3(1, 0, 0), -1);
    h->facets[2] = NXU::Plane(NXU::float3(0, -1, 0), 0);
    h->facets[3] = NXU::Plane(NXU::float3(0, 1, 0), -1);
    h->facets[4] = NXU::Plane(NXU::float3(0, 0, -1), 0);
    h->facets[5] = NXU::Plane(NXU::float3(0, 0, 1), -1);
    h->edges[0] = NXU::ConvexH::HalfEdge(11, 0, 0);
    h->edges[1] = NXU::ConvexH::HalfEdge(23, 1, 0);
    h->edges[2] = NXU::ConvexH::HalfEdge(15, 3, 0);
    h->edges[3] = NXU::ConvexH::HalfEdge(16, 2, 0);
    h->edges[4] = NXU::ConvexH::HalfEdge(13, 6, 1);
    h->edges[5] = NXU::ConvexH::HalfEdge(21, 7, 1);
    h->edges[6] = NXU::ConvexH::HalfEdge(9, 5, 1);
    h->edges[7] = NXU::ConvexH::HalfEdge(18, 4, 1);
    h->edges[8] = NXU::ConvexH::HalfEdge(19, 0, 2);
    h->edges[9] = NXU::ConvexH::HalfEdge(6, 4, 2);
    h->edges[10] = NXU::ConvexH::HalfEdge(20, 5, 2);
    h->edges[11] = NXU::ConvexH::HalfEdge(0, 1, 2);
    h->edges[12] = NXU::ConvexH::HalfEdge(22, 3, 3);
    h->edges[13] = NXU::ConvexH::HalfEdge(4, 7, 3);
    h->edges[14] = NXU::ConvexH::HalfEdge(17, 6, 3);
    h->edges[15] = NXU::ConvexH::HalfEdge(2, 2, 3);
    h->edges[16] = NXU::ConvexH::HalfEdge(3, 0, 4);
    h->edges[17] = NXU::ConvexH::HalfEdge(14, 2, 4);
    h->edges[18] = NXU::ConvexH::HalfEdge(7, 6, 4);
    h->edges[19] = NXU::ConvexH::HalfEdge(8, 4, 4);
    h->edges[20] = NXU::ConvexH::HalfEdge(10, 1, 5);
    h->edges[21] = NXU::ConvexH::HalfEdge(5, 5, 5);
    h->edges[22] = NXU::ConvexH::HalfEdge(12, 7, 5);
    h->edges[23] = NXU::ConvexH::HalfEdge(1, 3, 5);
    return h;
}
