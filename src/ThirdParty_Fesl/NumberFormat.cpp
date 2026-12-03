// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include <stdio.h>
#include <string.h>

// FUNCTION: 0x00420C20
void FUN_00420C20(const __int64 *values, unsigned count, char *output, unsigned capacity, char separator)
{
    *output = 0;
    if (count >= 1)
    {

        char sep[2];
        unsigned length = 0;
        sep[0] = separator;
        sep[1] = 0;
        for (unsigned i = 0; i < count; ++i)
        {
            int bufferStorage[9];
            char *buffer = (char *)bufferStorage;
            sprintf(buffer, "%I64d", values[i]);
            unsigned n = strlen(buffer);
            if (length + n + 1 >= capacity)
                return;
            if (i > 0)
            {
                strcat(output, sep);
                ++length;
            }
            strcat(output, buffer);
            length += n;
        }
    }
}
