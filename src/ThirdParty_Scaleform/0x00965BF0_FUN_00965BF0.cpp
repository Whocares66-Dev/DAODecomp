struct GASObject { void vfunction9(int, int); };
struct GASMovieClipObject : GASObject {
    void FUN_00965B60(int, int, int);
    void vfunction9(int, int);
};
// Updates the movie clip and its object state with the supplied arguments.
// FUNCTION: 0x00965BF0
void GASMovieClipObject::vfunction9(int a, int b) {
    ((GASMovieClipObject*)((char*)this - 0x10))->FUN_00965B60(a, b, 1);
    GASObject::vfunction9(a, b);
}
