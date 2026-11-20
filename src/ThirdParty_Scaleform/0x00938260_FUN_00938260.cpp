struct State { char* current; char* start; char* end; char* previous; void* blocksData; };
struct StateCursor { char* end; int unused; void* limit; };
void __fastcall FUN_00925520(State* s);
void FUN_00933C10(void* arg, int value, ...);
extern const char DAT_00B4AE78[];
struct GASActionBuffer_EnumerateOpVisitor {
    void* unk0;
    State* state;
    int log;
    void vfunction2(int* param_1, int, int);
};
// Pushes an enumerated value and optionally logs it.
// FUNCTION: 0x00938260
void GASActionBuffer_EnumerateOpVisitor::vfunction2(int* param_1, int, int) {
    State* s = state;
    StateCursor* cursor = (StateCursor*)((char*)s + 8);
    cursor->end += 0x10;
    if ((unsigned)cursor->end >= (unsigned)cursor->limit)
        FUN_00925520((State*)cursor);
    char* entry = cursor->end;
    if (entry) {
        *entry = 5;
        int value = *param_1;
        *(int*)(entry + 4) = value;
        ++*(int*)(value + 0xc);
    }
    int logger = log;
    if (logger) {
        int value = *param_1;
        FUN_00933C10((void*)logger, (int)DAT_00B4AE78, *(int*)value);
    }
}

