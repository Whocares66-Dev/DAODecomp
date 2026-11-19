// Candidate for 0x0076EBE0 ObjectScreenPosition. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

unsigned char __cdecl IsObjectOnScreen(void*object, void*offset, int marginX, int marginY);

// FUNCTION: 0x0076EBE0
void __stdcall ObjectScreenPosition(void* object, void* offset)
{
    IsObjectOnScreen(object, offset, 0, 0);
}
