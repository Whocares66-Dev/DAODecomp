#include <new>

struct Buffer;

struct PtrArray {
    Buffer** items;
    int size;
    int capacity;

    __declspec(nothrow) void** FUN_008DAA90(void* value);
};

extern PtrArray DAT_00C3EC30;
extern int DAT_00C14F1C;

struct Buffer {
    struct Indices {
        int at[3];

        __forceinline Indices(int a, int b, int c) {
            at[0] = a;
            at[1] = b;
            at[2] = c;
        }
    };

    Indices vertices;
    Indices neighbors;
    int id;
    int unk1C;
    float unk20;

    __declspec(nothrow) Buffer(int a, int b, int c);
    int* FUN_008D91A0(int a, int b);
};

inline Buffer::Buffer(int a, int b, int c)
    : vertices(a, b, c), neighbors(-1, -1, -1)
{
    id = DAT_00C3EC30.size;
    DAT_00C3EC30.FUN_008DAA90(this);
    unk20 = 0;
    unk1C = -1;
}

__declspec(noinline) int* Buffer::FUN_008D91A0(int a, int b)
{
    for (int i = 0; i < 3; ++i) {
        int next = (i + 1) % 3;
        int opposite = (i + 2) % 3;
        if (vertices.at[i] == a && vertices.at[next] == b)
            return &neighbors.at[opposite];
        if (vertices.at[i] == b && vertices.at[next] == a)
            return &neighbors.at[opposite];
    }
    return &DAT_00C14F1C;
}

namespace NXU {
    __declspec(noinline) int __cdecl hasvert(Buffer* triangle, int vertex)
    {
        return triangle->vertices.at[0] == vertex ||
               triangle->vertices.at[1] == vertex ||
               triangle->vertices.at[2] == vertex;
    }
}

void FUN_008DBF00(Buffer* first, Buffer* second);
void __cdecl operator_delete(void* p);

// Splits a triangle into three and updates its adjacent triangles.
// FUNCTION: 0x008DBF50
void FUN_008DBF50(Buffer* original, int vertex)
{
    int base = DAT_00C3EC30.size;
    Buffer::Indices v = original->vertices;

    Buffer* first = new Buffer(vertex, v.at[1], v.at[2]);
    first->neighbors = Buffer::Indices(original->neighbors.at[0], base + 1, base + 2);
    *DAT_00C3EC30.items[original->neighbors.at[0]]->FUN_008D91A0(v.at[1], v.at[2]) = base;

    Buffer* second = new Buffer(vertex, v.at[2], v.at[0]);
    second->neighbors = Buffer::Indices(original->neighbors.at[1], base + 2, base);
    *DAT_00C3EC30.items[original->neighbors.at[1]]->FUN_008D91A0(v.at[2], v.at[0]) = base + 1;

    Buffer* third = new Buffer(vertex, v.at[0], v.at[1]);
    third->neighbors = Buffer::Indices(original->neighbors.at[2], base, base + 1);
    *DAT_00C3EC30.items[original->neighbors.at[2]]->FUN_008D91A0(v.at[0], v.at[1]) = base + 2;

    Buffer* adj0 = DAT_00C3EC30.items[first->neighbors.at[0]];
    if (NXU::hasvert(adj0, vertex))
        FUN_008DBF00(first, adj0);

    Buffer* adj1 = DAT_00C3EC30.items[second->neighbors.at[0]];
    if (NXU::hasvert(adj1, vertex))
        FUN_008DBF00(second, adj1);

    Buffer* adj2 = DAT_00C3EC30.items[third->neighbors.at[0]];
    if (NXU::hasvert(adj2, vertex))
        FUN_008DBF00(third, adj2);

    DAT_00C3EC30.items[original->id] = 0;
    operator_delete(original);
}
