// Candidate for 0x00A1E6D0 AMDMultiGPU::GetGPUCount.

int FUN_00A1E260();
int FUN_00A1E3D0(int *);
int FUN_00A1E480(int *);

class AMDMultiGPU {
public:
    static int GetGPUCount();
};

// FUNCTION: 0x00A1E6D0
int AMDMultiGPU::GetGPUCount()
{
    int local;
    int result;
    if (FUN_00A1E260() == 1)
        result = FUN_00A1E480(&local);
    else
        result = FUN_00A1E3D0(&local);
    if (result == 0 || local == 0)
        local = 1;
    return local;
}
