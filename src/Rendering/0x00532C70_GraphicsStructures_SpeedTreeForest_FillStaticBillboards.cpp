#include "GraphicsStructures/SpeedTreeInstance.h"  // verified class header (tools/adopt.py)
#include "GraphicsStructures/SpeedTreeForest.h"
// FUNCTION: 0x00532C70
void GraphicsStructures::SpeedTreeForest::FillStaticBillboards(void* vertices, void* indices)
{


    int total = 0;
    unsigned int index = 0;
    if (GetModelGroupCount() > 0) {
        do {
            ModelGroup* g = GetModelGroupAt(index);
            if (*(unsigned char*)((char*)g->model + 0xd58) == 0) {
                int n = g->instances.size();
                total += n;
            }
            ++index;
        } while (index < GetModelGroupCount());
    }
    unk30 = 0;
    if (total > 0) {

        unsigned short id = 0;
        unsigned int local8 = 0;
        if (GetModelGroupCount() > 0) {
            unsigned short* puVar6 = (unsigned short*)indices;
            void* out = vertices;
            do {
                ModelGroup* g = GetModelGroupAt(local8);
                if (*(unsigned char*)((char*)g->model + 0xd58) == 0) {
                    g->instances.GetRange((SpeedTreeInstance***)&indices, (SpeedTreeInstance***)&vertices);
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
                            unk30 = unk30 + 1;
                            indices = (char*)indices + 4;
                            id = id + 4;

                            out = (char*)out + 0x140;
                        } while ((char*)indices < (char*)vertices);
                    }
                }
                ++local8;
            } while (local8 < GetModelGroupCount());
        }
    }
}



