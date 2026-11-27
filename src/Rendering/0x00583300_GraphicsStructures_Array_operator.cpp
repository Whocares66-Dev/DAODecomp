// Candidate for 0x00583300 GraphicsStructures::Array<GraphicsStructures::MeshParticle>::operator[]

#include "GraphicsStructures/MeshParticle.h"
#include "GraphicsStructures/Array.h"
namespace GraphicsStructures {


template <>
class Array<MeshParticle> {
public:
    Array(int growBy);
    ~Array();
    void* operator[](unsigned int index);
private:
    int unk0, unk4, unk8;
};
}

// FUNCTION: 0x00583300
void* GraphicsStructures::Array<GraphicsStructures::MeshParticle>::operator[](unsigned int index)
{
    return (void*)(index * 0x60 + unk0);
}
