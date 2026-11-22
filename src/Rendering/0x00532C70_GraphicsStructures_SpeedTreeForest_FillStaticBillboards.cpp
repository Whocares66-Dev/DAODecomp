#include "GraphicsStructures/SpeedTreeInstance.h"  // verified class header (tools/adopt.py)
#include "GraphicsStructures/SpeedTreeForest/ModelGroup.h"  // verified class header (tools/adopt.py)
class Core {
public:
    template<class T> void GetVectorRange(T** begin, T** end);
};

namespace GraphicsStructures {
namespace SpeedTreeForest {
class Forest {
public:



    void FillStaticBillboards(void* vertices, void* indices);
    char pad0[0x30];
    int unk30;
    int unk34, unk38, groupBegin, groupEnd;
};
}

namespace SpeedTreeForest {
/*struct GroupIndex {
    unsigned int value;
    GroupIndex(unsigned int index) : value(index) {}
};
*/
ModelGroup* GetModelGroupAt(Forest* forest, unsigned int index);
unsigned int __fastcall GetModelGroupCount(Forest* forest)
{
    int begin = forest->groupBegin;
    if (begin == 0) return 0;
    return (forest->groupEnd - begin) >> 2;
}

}
}

// FUNCTION: 0x00532C70
void GraphicsStructures::SpeedTreeForest::Forest::FillStaticBillboards(void* vertices, void* indices)
{


    int total = 0;
    unsigned int index = 0;
    if (reinterpret_cast<unsigned int (__thiscall *)(Forest*)>(&GetModelGroupCount)(this) > 0) {
        do {
            ModelGroup* g = reinterpret_cast<ModelGroup* (__thiscall *)(Forest*, unsigned int)>(&GetModelGroupAt)(this, index);
            if (*(unsigned char*)((char*)g->model + 0xd58) == 0) {
                int n = g->instances.pad[1] == 0 ? 0 : (g->instances.pad[2] - g->instances.pad[1]) >> 2;
                total += n;
            }
            ++index;
        } while (index < reinterpret_cast<unsigned int (__thiscall *)(Forest*)>(&GetModelGroupCount)(this));
    }
    this->unk30 = 0;
    if (total > 0) {

        unsigned short id = 0;
        unsigned int local8 = 0;
        if (reinterpret_cast<unsigned int (__thiscall *)(Forest*)>(&GetModelGroupCount)(this) > 0) {
            unsigned short* puVar6 = (unsigned short*)indices;
            void* out = vertices;
            do {
                ModelGroup* g = reinterpret_cast<ModelGroup* (__thiscall *)(Forest*, unsigned int)>(&GetModelGroupAt)(this, local8);
                if (*(unsigned char*)((char*)g->model + 0xd58) == 0) {
                    ((Core*)&g->instances)->GetVectorRange((void**)&indices, (void**)&vertices);
                    if ((char*)indices < (char*)vertices) {

                        do {
                            unsigned short uVar5 = (unsigned short)(id + 2);
                            SpeedTreeInstance* inst = *(SpeedTreeInstance**)(void* volatile&)indices;
                            inst->BuildBillboardData(out, id);
                            *puVar6++ = id;
                            *puVar6++ = (unsigned short)(id + 1);
                            *puVar6++ = uVar5;
                            *puVar6++ = id;
                            *puVar6++ = uVar5;
                            *puVar6++ = uVar5 + 1;
                            *(float*)((char*)out + 0x1c) = 1.0f;
                            *(float*)((char*)out + 0x6c) = 1.0f;
                            *(float*)((char*)out + 0xbc) = 1.0f;

                            *(float*)((char*)out + 0x10c) = 1.0f;
                            this->unk30 = this->unk30 + 1;
                            indices = (char*)indices + 4;
                            id = id + 4;

                            out = (char*)out + 0x140;
                        } while ((char*)indices < (char*)vertices);
                    }
                }
                ++local8;
            } while (local8 < reinterpret_cast<unsigned int (__thiscall *)(Forest*)>(&GetModelGroupCount)(this));
        }
    }
}



