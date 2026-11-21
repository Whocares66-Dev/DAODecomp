#include <GraphicsStructures/VertexPool.h>
#include <map>
extern void __cdecl _invalid_parameter_noinfo();
extern "C" void* __cdecl memmove(void* dst, const void* src, unsigned int count);

namespace GraphicsStructures {
class SplatObjectVertexPool : public VertexPool {
public:
    void* AllocateSlot(unsigned int* outId);
private:
    unsigned int unk34;
    int pad1[(0x3C - 0x38) / 4];
    unsigned int unk3C;
    unsigned int unk40;
    unsigned int unk44;
    unsigned int unk48;
    std::map<unsigned int, unsigned int> unk4C;
    unsigned int unk58;
    unsigned int unk5C;
    unsigned int unk60;
    unsigned char* unk64;
};
}

// FUNCTION: 0x00562B40
void* GraphicsStructures::SplatObjectVertexPool::AllocateSlot(unsigned int* outId)
{
    if (unk3C <= unk40) {
        *outId = 0;
        return 0;
    }
    unsigned int stride = unk34 * unk2C;
    if (unk48 >= unk3C) {
        unsigned int key;
        struct { std::map<unsigned int, unsigned int>::const_iterator iter; bool valid; } it;
        std::map<unsigned int, unsigned int>* map = &unk4C;
        if (!map->empty()) {
            bool valid = true;
            it.iter = map->begin();
            it.valid = valid;
            do {
                bool c = valid;
                const unsigned int* p;
                if (c) {
                    p = &it.iter->first;
                } else p = &unk58;
                key = *p;
                unsigned int* a = &map->operator[](key);
                unsigned int* b = &map->operator[](key);
                *b = *a - unk44;
                if (!c) break;
                it.iter._Inc();
                if (it.iter == map->end()) break;
                valid = it.valid;
            } while (valid);
        }
        memmove(unk64, unk64 + unk44 * stride, unk40 * stride);
        unk44 = 0;
        unk48 = unk40;
    }
    void* base = unk64 + unk48 * stride;
    unsigned int* slot = &unk4C.operator[](unk60);
    *slot = unk48;
    *outId = unk60;
    unk60 = unk60 + 1;
    unk40 = unk40 + 1;
    unk48 = unk48 + 1;
    return base;
}
