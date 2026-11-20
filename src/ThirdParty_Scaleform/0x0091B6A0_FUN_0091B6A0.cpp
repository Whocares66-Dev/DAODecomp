class GFxResourceData {
public:
    void FUN_0091A950(int a, int b, int c);
};

class GFxMovieDataDef {
public:
    int pad0[7];
    GFxResourceData* resourceData;
    void vfunction13(int a, int b, int c);
};

// FUNCTION: 0x0091B6A0
void GFxMovieDataDef::vfunction13(int a, int b, int c) {
    resourceData->FUN_0091A950(a, b, c);
}
