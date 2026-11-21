#include <string.h>
struct Buffer { int data[25]; };
// Splits a slash-prefixed path into three fixed-size components.
// FUNCTION: 0x00422E30
void __fastcall FUN_00422E30(char* self, void*, const char* path) {
    Buffer buffer;
    if (!path) return;
    if (*path != '/') {
        if (!*path) { self[0] = 0; self[33] = 0; self[66] = 0; }
        return;
    }
    strncpy((char*)&buffer, path, 100);
    char* a = strtok((char*)&buffer, "/");
    if (!a) a = "";
    char* b = strtok(0, "/");
    if (!b) b = "";
    char* c = strtok(0, "/");
    if (!c) c = "";
    if (!a) self[0] = 0; else strncpy(self, a, 33);
    char* d = self + 33;
    if (!b) *d = 0; else strncpy(d, b, 33);
    d = self + 66;
    if (!c) *d = 0; else strncpy(d, c, 33);
}
