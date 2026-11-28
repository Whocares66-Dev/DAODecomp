struct Point
{
    unsigned x, y, flags;
};
struct Node
{
    unsigned a, b, x, y;
    int e;
    unsigned f, g;
};
struct Pair
{
    unsigned a, b;
};
struct PageTable
{
    unsigned count, capacity, unk8;
    Pair **pages;
    int unk10;
    void FUN_009E2760(unsigned);
    __forceinline void add(Pair p)
    {
        unsigned page = count >> 4;
        if (page >= capacity)
            FUN_009E2760(page);
        pages[page][count & 15] = p;
        ++count;
    }
};
struct Storage
{
    unsigned count, capacity, unk8;
    Node **pages;
    int unk10;
    void FUN_009E27D0(unsigned);
    __forceinline void add(Node node)
    {
        unsigned page = count >> 8;
        if (page >= capacity)
            FUN_009E27D0(page);
        pages[page][count & 255] = node;
        ++count;
    }
};
void FUN_009E2740();
void __cdecl FUN_009E2840(void *, void (*)(), int);
void __fastcall FUN_009E2F20(char *);
__forceinline Point &getPoint(Point **pages, unsigned n)
{
    return pages[n >> 8][n & 255];
}
struct S
{
    unsigned x, y, index, limitX, limitY;
    unsigned count, cap, unk1c;
    Point **points;
    int unk24;
    unsigned outCount;
    char pad2c[0x10];
    PageTable output;
    Storage nodes;
    void FUN_009E2FD0(unsigned, unsigned);
    void FUN_009E30C0();
};
// Sorts points and builds groups of connected entries.
// FUNCTION: 0x009E30C0
void S::FUN_009E30C0()
{
    outCount = 0;
    output.count = 0;
    nodes.count = 0;
    if (count)
    {
        FUN_009E2840(&count, FUN_009E2740, 0);
        limitX = getPoint(points, count - 1).x;
        limitY = getPoint(points, count - 1).y;
        index = 0;
        do
        {
            unsigned old = index;
            nodes.count = 0;
            Node node = {0, 0, x, y, -1, (unsigned)-1, (unsigned)-1};
            nodes.add(node);
            FUN_009E2FD0(0, 0);
            if (index > old)
            {
                Pair pair;
                pair.a = outCount;
                FUN_009E2F20((char *)this);
                pair.b = outCount - pair.a;
                output.add(pair);
            }
        } while (index < count);
    }
}
