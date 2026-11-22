struct Point {
    float x, y;
};

typedef Point Entry;

class GFx_PagedPairArray {
public:
    unsigned count, capacity;
    int unk8;
    Entry** pages;
    int unk10;

    void Add(const Entry&);
};

struct Edge {
    unsigned first, second;
    float slope;
};

struct Path {
    Edge* edge;
    char pad4[0x18];
    int unk1C, unk20, unk24, unk28;
    unsigned flags;
};

struct {
    char pad0[0x3c];
    Point** pages;
    char pad40[0xc8];
    float tolerance;
    char pad10C[0x10];
    GFx_PagedPairArray array;
    Point last;

    int FUN_009E6AD0(const Point*);

    __forceinline Point& GetPoint(unsigned index) {
        return pages[index >> 10][index & 0x3ff];
    }

    // Uses an endpoint at the requested height or interpolates a point along the edge.
    // FUNCTION: 0x009E6B60
    __declspec(noinline) int FUN_009E6B60(Path* path, float y, bool force) {
        unsigned index;
        if (!force && path->unk1C == path->unk20 && path->unk24 == path->unk28) {
            if (path->flags & 8) {
                index = path->edge->first;
                if (GetPoint(index).y == y)
                    return FUN_009E6AD0(&GetPoint(path->edge->first));
            }
            return -1;
        }

        {
            Edge* edge = path->edge;
            index = edge->first;
            if (GetPoint(index).y == y)
                return FUN_009E6AD0(&GetPoint(edge->first));

            if (path->flags & 2) {
                index = edge->second;
                if (GetPoint(index).y == y) {
                    return FUN_009E6AD0(&GetPoint(edge->second));
                }
            }

            Point** table = pages;
            index = static_cast<const volatile unsigned&>(edge->first);
            const Point& start = table[index >> 10][index & 1023];
            float x = (y - start.y) * edge->slope + start.x;
            if (last.y < y) {
                Point point = { x, y };
                last = point;
                array.Add(last);
            } else if (x - last.x > tolerance) {
                Point point = { x, y };
                last = point;
                array.Add(last);
            }
            return array.count - 1;
        }

    }
} instance;

int use(Path* path, float y, bool force) {
    return instance.FUN_009E6B60(path, y, force);
}
