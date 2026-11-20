struct Target {
    void FUN_00917730(void* param_1, unsigned int param_2);
};
struct Inner {
    int pad[7];
    Target* target;
};
struct Middle {
    int pad[4];
    Inner* inner;
};
struct GFxMovieDefImpl {
    int pad[7];
    Middle* field_0x1C;
    void vfunction16(void* param_1, unsigned int param_2);
};
// FUNCTION: 0x00918670
void GFxMovieDefImpl::vfunction16(void* param_1, unsigned int param_2) {
    field_0x1C->inner->target->FUN_00917730(param_1, param_2);
}
