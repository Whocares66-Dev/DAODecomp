namespace GraphicsStructures {
class ByteBuffer {
public:
    ByteBuffer(size_t size = 0);
    ~ByteBuffer();
    int unk0;
    int unk4;
};
}

template <class T>
class FixedArray {
public:
    FixedArray(unsigned int count = 0);
    ~FixedArray();
    int unk0;
    int unk4;
};

class ClusterEntry {
public:
    int unk0;
    int unk4;
    FixedArray<unsigned int> arr8;
    GraphicsStructures::ByteBuffer buf10;
    FixedArray<unsigned int> arr18;
    ClusterEntry();
    ~ClusterEntry();
};

// FUNCTION: 0x00669DE0
ClusterEntry::ClusterEntry()
{
    unk4 = 0;
    unk0 = 0;
}
