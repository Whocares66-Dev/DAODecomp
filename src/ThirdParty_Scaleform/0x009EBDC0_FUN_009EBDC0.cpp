struct Vertex
{
    unsigned a, b, c;
};
struct Point2
{
    float x, y;
};
struct Point3
{
    float x, y, z;
};
struct Input
{
    int valid;
    int unk4;
    void *data;
    int *type;
};
void __cdecl FUN_009EB390(Point2 *, Point2 *, Point2 *, unsigned, unsigned, unsigned);
void __cdecl FUN_009EB820(Point3 *, Point3 *, Point3 *, unsigned, unsigned, unsigned);
struct FUN_009EBDC0_Class
{
    char pad0[12];
    Vertex **vertices;
    char pad10[0x60];
    unsigned count;
    char pad74[8];
    Vertex **triangles;
    void FUN_009EBDC0(Input *input);
};
// Processes indexed triangles using the input's coordinate format.
// FUNCTION: 0x009EBDC0
void FUN_009EBDC0_Class::FUN_009EBDC0(Input *input)
{
    if (input->valid)
    {
        switch (*input->type)
        {
        case 3: {
            Point2 *points = (Point2 *)input->data;
            for (unsigned i = 0; i < count; ++i)
            {
                Vertex *t = &triangles[i >> 6][i & 63];
                unsigned c = t->c, b = t->b, a = t->a;
                FUN_009EB390(&points[a], &points[b], &points[c], vertices[a >> 6][a & 63].c, vertices[b >> 6][b & 63].c,
                             vertices[c >> 6][c & 63].c);
            }
            break;
        }
        case 4: {
            Point3 *points = (Point3 *)input->data;
            for (unsigned i = 0; i < count; ++i)
            {
                Vertex *t = &triangles[i >> 6][i & 63];
                unsigned c = t->c, b = t->b, a = t->a;
                FUN_009EB820(&points[a], &points[b], &points[c], vertices[a >> 6][a & 63].c, vertices[b >> 6][b & 63].c,
                             vertices[c >> 6][c & 63].c);
            }
            break;
        }
        }
    }
}
