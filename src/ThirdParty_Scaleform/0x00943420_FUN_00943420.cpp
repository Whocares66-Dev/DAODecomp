struct Source { int FUN_00915F70(int); int FUN_00916080(int); };
struct Pair { int x; float y; };
struct FUN_00943420_Context { Pair* data; void FUN_00943320(int); void FUN_00943420(Source*, int, int, int); };
// Reads pairs of values from a source into a resized array.
// FUNCTION: 0x00943420
void FUN_00943420_Context::FUN_00943420(Source* source, int count, int a, int b) {
FUN_00943320(count); int i=0; while (i<count) { Pair* p=&data[i]; p->x=source->FUN_00915F70(a); p=&data[i]; p->y=(float)source->FUN_00916080(b); ++i; }
}
