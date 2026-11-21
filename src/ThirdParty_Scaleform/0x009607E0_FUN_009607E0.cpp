template<class T>
struct GPodVector {
    unsigned size;
    unsigned capacity;
    T* data;

    __forceinline const T& operator[](unsigned index) const { return data[index]; }
};

typedef GPodVector<unsigned char> Data;

struct Reader {
    Data* data;
    unsigned pos;
    short x1, y1, x2, y2;
    int pad10[6];

    __declspec(noalias) Reader(Data*);
    __declspec(noalias) void FUN_0095F220(int);
};

template<class T>
struct GFxCompactedFont {
    int pad0[4];
    T* data;
    int unk14;
    unsigned unk18;

    __forceinline void ReadBounds(Reader& r, unsigned index) const {
        unsigned off = unk18 + index * 8;
        const unsigned char* p = data->data + off + 4;
        unsigned v = (unsigned(p[3]) << 24) | (unsigned(p[2]) << 16) | (unsigned(p[1]) << 8) | p[0];
        r.FUN_0095F220(v);
        if (r.x1 >= r.x2 || r.y1 >= r.y2) {
            r.x1 = 0;
            p = data->data + off + 2;
            r.x2 = short((unsigned(p[1]) << 8) | p[0]);
        }
    }

    float FUN_009607E0(unsigned index) const;
};

// Computes the glyph width from its decoded bounds, using the advance for empty bounds.
// FUNCTION: 0x009607E0
template<> float GFxCompactedFont<Data>::FUN_009607E0(unsigned index) const {
    Reader r(data);
    ReadBounds(r, index);
    return float(int(r.x2) - int(r.x1));
}
