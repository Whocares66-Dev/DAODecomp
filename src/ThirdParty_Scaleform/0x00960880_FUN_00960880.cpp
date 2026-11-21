template<class T> struct GPodVector;
struct Reader {
    GPodVector<unsigned char>* data;
    unsigned pos;
    short unk8, unkA, unkC, unkE;
    int pad[6];
    Reader(GPodVector<unsigned char>*);
    void FUN_0095F220(int);
};
template<class T> struct GPodVector {
 unsigned size, capacity; T* data;
 __forceinline const T& operator[](unsigned index) const { return data[index]; }
};
typedef GPodVector<unsigned char> Data;
struct BufferReader {
 Data* data;
 __forceinline unsigned Read(unsigned offset) const {
    return ((((*data)[offset+3] << 8) | (*data)[offset+2]) << 8 | (*data)[offset+1]) << 8 | (*data)[offset];
 }
};
template<class T> struct GFxCompactedFont { int pad[4]; BufferReader reader; int unk14; int unk18; float FUN_00960880(int index); };
// Decodes a record and returns its vertical extent when its bounds are valid.
// FUNCTION: 0x00960880
template<> float GFxCompactedFont<Data>::FUN_00960880(int index) {
    Reader r(reader.data);
    int offset = this->unk18 + index * 8 + 4;
    unsigned value = this->reader.Read(offset);
    r.FUN_0095F220(value);
    if (r.unk8 < r.unkC) {
        if (r.unkA < r.unkE) goto done;
    }
    r.unkA = r.unkE = 0;
done:
    return float(int(r.unkE) - int(r.unkA));
}
