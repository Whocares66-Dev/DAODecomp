#include <stdio.h>
struct {
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual void vfC();
    virtual void vf10(const char*);
    int unk4;
    // Formats and reports an error when reporting is enabled.
    // FUNCTION: 0x0041DF00
    int FUN_0041DF00(int error, const char* source, const char* file, long line) {
        int storage[96];
        if (error && unk4) {
            sprintf((char*)storage, "error %d from '%.128s' at %.128s:%ld\n", error, source, file, line);
            vf10((char*)storage);
        }
        return 0;
    }
} feslContext;
int use() { return feslContext.FUN_0041DF00(0, 0, 0, 0); }
