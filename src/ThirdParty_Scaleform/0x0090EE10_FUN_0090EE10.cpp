int __stdcall FUN_0090E7B0(char**);
// Counts bytes consumed while advancing through bounded characters.
// FUNCTION: 0x0090EE10
int __stdcall FUN_0090EE10(int count, char* start, int limit)
{
    char* p = start;
    if (limit != -1) {
        if (limit > 0) {
            do {
                if (count <= 0) break;
                --count;
                int ok = FUN_0090E7B0(&p);
                char* current = p;
                if (!ok) return p - start;
            } while (p - start < limit);
        }
        return p - start;
    }
    while (count > 0) {
        --count;
        int ok = FUN_0090E7B0(&p);
                char* current = p;
                if (!ok) return p - start;
    }
done:
    return p - start;
}



