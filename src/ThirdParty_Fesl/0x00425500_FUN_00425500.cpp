extern int PTR_FUN_00AE36D4;
extern int DAT_00C1DA0C;

class FeslState {
public:
    FeslState();
};

// Initializes Fesl state and assigns a monotonically increasing ID.
// FUNCTION: 0x00425500
FeslState::FeslState()
{
    unsigned char* p = (unsigned char*)this;
    *(int*)p = (int)&PTR_FUN_00AE36D4;
    p[4] = 0;
    *(int*)(p + 0x88) = 0;
    *(int*)(p + 0x8c) = 0;
    *(int*)(p + 0x90) = 0;
    *(int*)(p + 0x94) = 0;
    p[0xb8] = 0;
    p[0xdd] = 0;
    *(int*)(p + 0x9c) = 0;
    *(int*)(p + 0xa0) = 0;
    *(int*)(p + 0xa4) = 0;
    p[0xa8] = 0;
    *(int*)(p + 0x98) = DAT_00C1DA0C;
    DAT_00C1DA0C = DAT_00C1DA0C + 1;
}
