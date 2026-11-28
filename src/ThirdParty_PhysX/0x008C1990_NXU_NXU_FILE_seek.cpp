#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>
#include <stdio.h>
class NXU_FILE
{
  public:
    FILE *file;
    int unk04;
    int length;
    int position;
    int read(void *, unsigned int, unsigned int);
    int write(void *, unsigned int, unsigned int);
    int seek(int, int);
};
// FUNCTION: 0x008C1990
int NXU_FILE::seek(int offset, int origin)
{
    int result = 0;
    FILE *f = file;
    if (f != 0)
    {
        result = fseek(f, offset, origin);
    }
    else if (origin == 0)
    {
        if (offset <= length)
        {
            position = offset;
            result = 1;
        }
    }
    else if (origin == 2)
    {
        position = length;
    }
    return result;
}
