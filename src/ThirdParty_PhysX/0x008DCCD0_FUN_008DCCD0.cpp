struct Buffer { void* values[3]; int unkC[3]; int id; };
struct PtrArray { void** items; int size; int capacity; void** FUN_008DAA90(void*); };
struct BufferState { void** items; int size; int capacity; void Clear() throw(); ~BufferState() throw() { Clear(); } };
namespace GraphicsStructures { struct Array : BufferState { Array(unsigned); void FUN_008DAA50(unsigned); }; }
extern Buffer** DAT_00C3EC30;
extern int DAT_00C3EC34;
int __cdecl FUN_008DC5A0(int, int, int);
void __cdecl operator_delete(void*);
// Collects the three values from each buffer and releases the buffers.
// FUNCTION: 0x008DCCD0
int FUN_008DCCD0(int a, int b, void*** out, int* count, int e) {
    int ok = FUN_008DC5A0(a,b,e); if (ok == 0) return false;
    GraphicsStructures::Array result(0);
    for (int i=0; i<DAT_00C3EC34; ++i) {
        if (DAT_00C3EC30[i]) {
            for (int j=0; j<3; ++j)
                ((PtrArray*)&result)->FUN_008DAA90(DAT_00C3EC30[i]->values[j]);
            Buffer* p = DAT_00C3EC30[i];
            if (p) { DAT_00C3EC30[p->id]=0; operator_delete(p); }
        }
    }
    *count = result.size / 3;
    *out = result.items;
    result.items=0; result.capacity=0; result.size=0;
    ((GraphicsStructures::Array*)&DAT_00C3EC30)->FUN_008DAA50(0);
    return 1;
}





