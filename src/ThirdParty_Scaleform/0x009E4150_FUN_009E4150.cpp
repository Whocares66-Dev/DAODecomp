struct Point {
    float x, y;
};

struct FUN_009E4150_Class {
    char pad[0x128];
    Point **points;
    char pad12c[0x9c];
    unsigned count1;
    char pad1cc[8];
    unsigned **list1;
    char pad1d8[4];
    unsigned count2;
    char pad1e0[8];
    unsigned **list2;
    char pad1ec[0x1c];
    int state, side1, side2;

    bool FUN_009E4150(unsigned index);
};

static __forceinline Point *point(Point **p, unsigned i) {
    return &p[i >> 10][i & 1023];
}

static __forceinline unsigned item(unsigned **p, unsigned i) {
    return p[i >> 8][i & 255];
}

static __forceinline void cross(float &out, Point *p, Point *a, Point *b) {
    out = (p->x - b->x) * (b->y - a->y)
        - (b->x - a->x) * (p->y - b->y);
}

// Checks a vertex against the winding directions of the two chains.
// FUNCTION: 0x009E4150
bool FUN_009E4150_Class::FUN_009E4150(unsigned index) {
    unsigned char side = (unsigned char)(index >> 30) & 1;
    Point **vertices = points;
    Point *p = point(vertices, index & 0xbfffffff);
    float c;

    if (side) {
        unsigned count = count1;
        if (count < 2) return true;

        Point *a = point(vertices, item(list1, count - 2));
        Point *b = point(vertices, item(list1, count - 1));
        cross(c, p, a, b);
        if (c == 0) return true;
        if (!side1) side1 = c < 0 ? 3 : 4;
        else if ((side1 == 3) != (c < 0)) return false;
    } else {
        unsigned count = count2;
        if (count < 2) return true;

        Point *a = point(vertices, item(list2, count - 2));
        Point *b = point(vertices, item(list2, count - 1));
        cross(c, p, a, b);
        if (c == 0) return true;
        if (!side2) side2 = c < 0 ? 3 : 4;
        else if ((side2 == 3) != (c < 0)) return false;
    }

    if (!state && side1 && side2) {
        bool high = side1 == 4;
        bool low = side2 == 4;
        int table[4] = {3, 1, 2, 4};
        state = table[(int(high) << 1) | int(low)];
    }

    switch (state) {
    case 2:
        // The volatile y read preserves the x87 factor order in both branches.
        if (side) {
            Point *a = point(vertices, item(list2, count2 - 2));
            Point *b = point(vertices, item(list2, count2 - 1));
            float c = (p->x - b->x) * (b->y - a->y)
                    - (static_cast<const volatile Point*>(p)->y - b->y) * (b->x - a->x);
            if (c > 0) return false;
        } else {
            Point *a = point(vertices, item(list1, count1 - 2));
            Point *b = point(vertices, item(list1, count1 - 1));
            float c = (p->x - b->x) * (b->y - a->y)
                    - (static_cast<const volatile Point*>(p)->y - b->y) * (b->x - a->x);
            if (c < 0) return false;
        }
        break;

    case 3: {
        Point *a = point(vertices, item(list2, count2 - 2));
        Point *b = point(vertices, item(list2, count2 - 1));
        if (side) {
            float c;
            cross(c, p, a, b);
            if (c > 0) return false;
        }
        break;
    }

    case 4: {
        Point *a = point(vertices, item(list1, count1 - 2));
        Point *b = point(vertices, item(list1, count1 - 1));
        if (!side) {
            float c;
            cross(c, p, a, b);
            if (c < 0) return false;
        }
        break;
    }
    }
    return true;
}
