struct GFxResourceData {
    void FUN_00917850(void*, unsigned);
};
struct GFxMovieDataDef {
    char pad0[0x1c];
    GFxResourceData* resource;
    void vfunction12(void*, unsigned);
};
// FUNCTION: 0x00918260
void GFxMovieDataDef::vfunction12(void* a, unsigned b) {
    resource->FUN_00917850(a, b);
}
