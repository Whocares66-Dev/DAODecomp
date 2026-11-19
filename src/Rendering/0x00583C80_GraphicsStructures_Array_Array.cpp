namespace GraphicsStructures {
class MeshParticle;

template <class T>
class Array {
public:
    Array(unsigned int capacity);
    void SetCapacity(unsigned int n);
private:
    int unk0, unk4, unk8;
};
}

// FUNCTION: 0x00583C80
template <class T>
GraphicsStructures::Array<T>::Array(unsigned int capacity)
{
    unk4 = 0;
    unk8 = 0;
    unk0 = 0;
    if (capacity != 0) {
        SetCapacity(capacity);
    }
}

template GraphicsStructures::Array<GraphicsStructures::MeshParticle>::Array(unsigned int);
