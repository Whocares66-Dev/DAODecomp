#include <stdio.h>

int fprintf(void *f, const char *fmt, ...);

class TiXmlComment
{
  public:
    char pad0[0x20];
    char *valueRep;
    void Print(FILE *cfile, int depth) const;
};

// FUNCTION: 0x004B57A0
void TiXmlComment::Print(FILE *cfile, int depth) const
{
    if (depth > 0)
    {
        do
        {
            fprintf(cfile, "    ");
            depth = depth - 1;
        } while (depth != 0);
    }
    fprintf(cfile, "<!--%s-->", this->valueRep + 8);
}
