struct State;
struct Object;
struct Context;
struct Argument;
struct FUN_00982E40 { void Run(const char*, int, int); };
struct Check { bool FUN_00982E20(int); };
struct State { char* FUN_00983430(unsigned); };
struct Value { Object* FUN_00983120(Context*); };
struct ScaleformWrapper { void SetProperties(int, int*); };
struct FUN_009A6860_Class { void FUN_009A6860(Argument*, double*); };
struct Rect { void FUN_009A60A0(char*, double*); };
void FUN_009C6A80(Object*, Context*, double*);
extern int DAT_00C3FBA0;
class GASRectangleProto { public: static void inflatePoint(void*); };
__forceinline void Process(char* self, char* p, void* param) {
        
        Object* obj = ((Value*)((State*)param)->FUN_00983430(0))->FUN_00983120(*(Context**)(p+0x18));
        if (!obj) {
            ((ScaleformWrapper*)self)->SetProperties((int)*(char**)(p+0x18)+0x78, &DAT_00C3FBA0);
            return;
        }
        double rect[4], point[2];
        ((FUN_009A6860_Class*)self)->FUN_009A6860(*(Argument**)(p+0x18), rect);
        FUN_009C6A80(*(Object**)(p+0x18), (Context*)obj, point);
        rect[0] -= point[0];
        rect[2] += point[0];
        rect[1] -= point[1];
        rect[3] += point[1];
        ((Rect*)self)->FUN_009A60A0(*(char**)(p+0x18), rect);
}
// FUNCTION: 0x009A6FE0
void GASRectangleProto::inflatePoint(void* param) {
    char* p = (char*)param;
    if (*(int*)(p+0x1c) > 0) {
        if (!((Check*)param)->FUN_00982E20(0x11)) {
            ((FUN_00982E40*)param)->Run("Rectangle", 0, 0);
            return;
        }
        char* v = *(char**)(p+8);
        char* self = v ? v-0x10 : 0;
        Process(self, p, param);
    }
}

