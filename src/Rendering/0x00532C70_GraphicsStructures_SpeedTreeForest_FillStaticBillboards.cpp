namespace GraphicsStructures {
class SpeedTreeInstance {
public:
    void BuildBillboardData(void* out, unsigned short id);
};
}

class Core {
public:
    template<class T> void GetVectorRange(T** begin, T** end);
};

namespace GraphicsStructures {
class SpeedTreeForest {
public:
    struct ModelGroup {
        char* owner;
        Core core;
        void** begin;
        void** end;
    };
    unsigned int GetModelGroupCount();
    ModelGroup* GetModelGroupAt(unsigned int index);
    void FillStaticBillboards(void* vertices, void* indices);
    char pad0[0x30];
    int unk30;
    int unk34, unk38, groupBegin, groupEnd;
};
}

unsigned int GraphicsStructures::SpeedTreeForest::GetModelGroupCount()
{
    int begin = this->groupBegin;
    if (begin == 0) return 0;
    return (this->groupEnd - begin) >> 2;
}

// FUNCTION: 0x00532C70
void GraphicsStructures::SpeedTreeForest::FillStaticBillboards(void* vertices, void* indices)
{

    int total = 0;
    unsigned int index = 0;
    if (GetModelGroupCount() > 0) {
        do {
            ModelGroup* g = GetModelGroupAt(index);
            if (*(unsigned char*)(g->owner + 0xd58) == 0) {
                int n = g->begin == 0 ? 0 : ((int)g->end - (int)g->begin) >> 2;
                total += n;
            }
            ++index;
        } while (index < GetModelGroupCount());
    }
    this->unk30 = 0;
    if (total > 0) {

        unsigned short id = 0;
        unsigned int local8 = 0;
        if (GetModelGroupCount() > 0) {
            unsigned short* puVar6 = (unsigned short*)indices;
            void* out = vertices;
            do {
                ModelGroup* g = GetModelGroupAt(local8);
                if (*(unsigned char*)(g->owner + 0xd58) == 0) {
                    g->core.GetVectorRange((void**)&indices, (void**)&vertices);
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
            } while (local8 < GetModelGroupCount());
        }
    }
}



