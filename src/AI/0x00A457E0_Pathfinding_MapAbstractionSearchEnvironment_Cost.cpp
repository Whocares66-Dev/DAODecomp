namespace Pathfinding {
class MapAbstraction {
public:
    int unk0;
    void EntranceCell(int block, int entrance, int* outColumn, int* outRow);
    int EntranceCount(int block);
};

class Grid {
public:
    unsigned char CellKind(int row, int column);
    int CellCounter(int row, int column);
    int CellRingCounter(int row, int column);
    bool CanStepOnto(unsigned int row, unsigned int column);
};

class SearchEnvironment {
public:
    virtual ~SearchEnvironment();
    virtual void GetSuccessors() = 0;
    virtual void Cost() = 0;
    virtual bool IsDoorCell(unsigned int node) = 0;
    bool wide;
};

class MapAbstractionSearchEnvironment : public SearchEnvironment {
public:
    virtual ~MapAbstractionSearchEnvironment();
    virtual void GetSuccessors();
    virtual bool IsDoorCell(unsigned int node);
    float Cost(unsigned int param_2, unsigned int param_3, unsigned int param_4);

    MapAbstraction* abstraction;
    Grid* grid;
    int routeMask[4];
};
}

// FUNCTION: 0x00A457E0
float Pathfinding::MapAbstractionSearchEnvironment::Cost(unsigned int param_2, unsigned int param_3, unsigned int param_4)
{
    float local_10;
    int local_14;
    int local_4;
    int local_8;
    abstraction->EntranceCell(param_2 >> 16, param_2 & 0xffff, &local_8, &local_4);
    int block = param_3 >> 16;
    abstraction->EntranceCell(block, param_3 & 0xffff, (int*)&param_2, &local_14);

    int a = local_8 > (int)param_2 ? local_8 - (int)param_2 : (int)param_2 - local_8;
    int b = local_4 > local_14 ? local_4 - local_14 : local_14 - local_4;
    if (a > b) {
        a = a - b;
        local_10 = (float)b * 1.4142135381698608 + (float)a;
    } else {
        b = b - a;
        local_10 = (float)a * 1.4142135381698608 + (float)b;
    }

    if (param_3 == param_4 || local_10 == 0.0f) return local_10;
    {
        {
            unsigned char uVar1 = grid->CellKind(local_14, param_2);
            int cnt = abstraction->EntranceCount(block);
            if (cnt != 1) {
                local_10 = local_10 + 1.0;
            }
            if (grid->CellCounter(local_14, param_2) != 0) {
                param_3 = abstraction->unk0 * 2;
                local_10 = (float)(int)param_3 + local_10;
            }
            if (grid != 0) {
                unsigned char kind = grid->CellKind(local_14, param_2);
                bool penalty = false;
                if (kind >= 8 || uVar1 == 6) {
                    penalty = true;
                } else {
                    int ring = grid->CellRingCounter(local_14, param_2);
                    if (ring != 0) {
                        penalty = true;
                    } else if ((unsigned char)wide != ring) {
                        bool ok = grid->CanStepOnto(local_14 + 1, param_2)
                            && grid->CanStepOnto(local_14 - 1, param_2)
                            && grid->CanStepOnto(local_14, param_2 + 1)
                            && grid->CanStepOnto(local_14, param_2 - 1)
                            && grid->CanStepOnto(local_14 + 1, param_2 + 1)
                            && grid->CanStepOnto(local_14 + 1, param_2 - 1)
                            && grid->CanStepOnto(local_14 - 1, param_2 + 1)
                            && grid->CanStepOnto(local_14 - 1, param_2 - 1);
                        if (!ok) penalty = true;
                    }
                }
                if (penalty) {
                    *(volatile unsigned int*)&param_3 = abstraction->unk0 * 2;
                    local_10 = (float)(int)param_3 + local_10;
                }
            }
        }
    }
    return local_10;
}




