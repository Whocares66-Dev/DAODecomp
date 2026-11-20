struct State;
void __fastcall FUN_00980BF0(State*);
struct GASValue {
    unsigned char type; unsigned char a,b,c; int d,e,f;
    GASValue* FUN_00983020(GASValue*, unsigned int);
    void FUN_00980E50(GASValue*);
    void FUN_00983360();
};
struct GASMovieClipObject { void vfunction13(void*, void*, GASValue*, GASValue**); };


// Copies a value, dispatches it to the movie clip, and releases the temporary.
// FUNCTION: 0x0096A440
bool __fastcall FUN_0096A440(void* self, void*, int** env, GASValue* value)
{
    GASValue temp;
    ((GASValue*)((char*)self + 0x3c))->FUN_00980E50(value->FUN_00983020(&temp, 0));
    FUN_00980BF0((State*)&temp);
    *(unsigned char*)&value = 3;
    temp.type = 10;
    ((GASMovieClipObject*)((char*)self + 0x10))->vfunction13(env, *env + 0x49, &temp, &value);
    if (temp.type >= 5) temp.FUN_00983360();
    return true;
}

