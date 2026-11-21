
namespace Gff4 { bool __stdcall HasPcV40Header(const void* data, unsigned int size); }
// FUNCTION: 0x006454D0
bool __stdcall Gff4::HasPcV40Header(const void* data, unsigned int size)
{
const unsigned int* p=(const unsigned int*)data;
bool valid=p && size>28 && p[0]==0x20464647 && p[1]==0x302e3456;
if(!valid) return valid;
bool r=p[2]==0x20204350;
return r;
}
