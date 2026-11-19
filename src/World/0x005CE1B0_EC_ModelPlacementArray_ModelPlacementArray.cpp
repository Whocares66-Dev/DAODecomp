namespace EC {
class ModelPlacement {
public:
    virtual ~ModelPlacement() {}
};

class ModelPlacementArray {
public:
    ~ModelPlacementArray();
    char* base;
};
}

extern "C" void __stdcall __ehvec_dtor(void* ptr, unsigned int size, int count, void (__thiscall* dtor)(void*));
void __cdecl operator_delete(void* p);
void FUN_005CD610(void* p);

// FUNCTION: 0x005CE1B0
EC::ModelPlacementArray::~ModelPlacementArray()
{
    char* p = base;
    if (p != 0) {
        int count = *(int*)(p - 0x10);
        __ehvec_dtor(p, 0x140, count, (void (__thiscall*)(void*))FUN_005CD610);
        operator_delete(p - 0x10);
    }
}
