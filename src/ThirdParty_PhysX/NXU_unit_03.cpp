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
    };
    Array<float3> vertices;
    Array<HalfEdge> edges;
    Array<Plane> facets;
};
} // namespace NXU
using namespace NXU;
ConvexH *FUN_008DADE0();
// Constructs the eight corners and six facets of an axis-aligned box.
// From src/ThirdParty_PhysX/0x008DB310_FUN_008DB310.cpp
// FUNCTION: 0x008DB310
ConvexH *FUN_008DB310(const float3 &bmin, const float3 &bmax)
{
    ConvexH *convex = FUN_008DADE0();
    convex->vertices[0] = float3(bmin.x, bmin.y, bmin.z);
    convex->vertices[1] = float3(bmin.x, bmin.y, bmax.z);
    convex->vertices[2] = float3(bmin.x, bmax.y, bmin.z);
    convex->vertices[3] = float3(bmin.x, bmax.y, bmax.z);
    convex->vertices[4] = float3(bmax.x, bmin.y, bmin.z);
    convex->vertices[5] = float3(bmax.x, bmin.y, bmax.z);
    convex->vertices[6] = float3(bmax.x, bmax.y, bmin.z);
    convex->vertices[7] = float3(bmax.x, bmax.y, bmax.z);
    convex->facets[0] = Plane(float3(-1, 0, 0), bmin.x);
    convex->facets[1] = Plane(float3(1, 0, 0), -bmax.x);
    convex->facets[2] = Plane(float3(0, -1, 0), bmin.y);
    convex->facets[3] = Plane(float3(0, 1, 0), -bmax.y);
    convex->facets[4] = Plane(float3(0, 0, -1), bmin.z);
    convex->facets[5] = Plane(float3(0, 0, 1), -bmax.z);
    return convex;
}
