// Maps Fesl status codes and records the original status.
// FUNCTION: 0x00437650
int __fastcall FUN_00437650(int* self, int, int code)
{
    int result;
    switch (code) {
    case 0: result = 0; break;
    case -102: result = -102; break;
    case -109: case -105: case -104: case -103: case -100: case 20: result = -702; break;
    case 99: result = -701; break;
    case 19052: result = -722; break;
    case 19042: result = -709; break;
    case 19001: result = -721; break;
    case 19020: case 19021: case 19023: result = -717; break;
    default: result = code; break;
    }
    self[14] = code;
    return result;
}
