#include <string.h>
class FeslConnection {
public:
    virtual void vfunction0();
    virtual int vfunction1(const char*, int, int);
    int FUN_00427F60(const char*, int, const char*, int, int);
};
// Builds a FESL hostname and forwards it to the connection.
// FUNCTION: 0x00427F60
int FeslConnection::FUN_00427F60(const char* name, int unused, const char* suffix, int a, int b)
{
    int storage[33];
    char* host = (char*)storage;
    host[0] = 0;
    if (strlen(name) + strlen(suffix) + 13 < 130) {
    strcat(host, name);
    strcat(host, ".fesl");
    if (suffix && *suffix) {
        strcat(host, ".");
        strcat(host, suffix);
    }
    strcat(host, ".ea.com");
    return vfunction1(host, a, b);
    }
    return 0;
}


