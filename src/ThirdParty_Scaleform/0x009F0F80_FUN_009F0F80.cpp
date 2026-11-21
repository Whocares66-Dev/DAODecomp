template<class T> struct PagedArray {
    unsigned size, pageCount, capacity;
    T** pages;
    unsigned growBy;

    __forceinline T& operator[](unsigned i) const {
        return pages[i >> 6][i & 63];
    }
};
struct Point { short x, y; };
struct Path { unsigned start, count; };
struct Data {
    unsigned unk0;
    PagedArray<Path> paths;
    PagedArray<Point> points;
    char pad2C[0x38];
    short minX, minY, maxX, maxY;
    unsigned winding;

    void FUN_009F0F80();
};

// Records the winding of the last contour that expands the overall bounds.
// FUNCTION: 0x009F0F80
void Data::FUN_009F0F80() {
    short minX = 32767, minY = 32767, maxX = -32767, maxY = -32767;
    this->minX = 32767;
    this->minY = 32767;
    this->maxX = -32767;
    this->maxY = -32767;
    for (unsigned i = 0; i < paths.size; ++i) {
        Path& p = paths[i];
        if (p.count > 2) {
            unsigned count = p.count;
            unsigned start = p.start;
            Point prev = points[start + count - 1];
            int area = 0;
            for (unsigned n = 0; n < count; ++n) {
                Point& cur = points[start + n];
                if (cur.x < minX) minX = cur.x;
                if (cur.y < minY) minY = cur.y;
                if (cur.x > maxX) maxX = cur.x;
                if (cur.y > maxY) maxY = cur.y;
                area += cur.y * prev.x - prev.y * cur.x;
                prev = cur;
            }
            if (minX < this->minX || minY < this->minY || maxX > this->maxX || maxY > this->maxY) {
                this->minY = minY;
                this->maxX = maxX;
                this->minX = minX;
                this->maxY = maxY;
                winding = (area > 0) + 1;
            }
        }
    }
}
