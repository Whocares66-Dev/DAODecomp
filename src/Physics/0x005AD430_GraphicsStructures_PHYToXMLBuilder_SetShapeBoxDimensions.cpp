#include <windows.h>
#include <vector>
int swprintf(wchar_t*, const wchar_t*, ...);
namespace GraphicsStructures {
class PHYToXMLBuilder {
public:
 char pad0[8];
 std::vector<void*> nodes8;
 bool SetAttribute(void*, void*, void*);
 void SetShapeBoxDimensions(float x,float y,float z);
};
}
// FUNCTION: 0x005AD430
void GraphicsStructures::PHYToXMLBuilder::SetShapeBoxDimensions(float x,float y,float z) {
 static wchar_t* s_DimX = (wchar_t*)L"DimX";
 static wchar_t* s_DimY = (wchar_t*)L"DimY";
 static wchar_t* s_DimZ = (wchar_t*)L"DimZ";
 wchar_t buf[256];
 swprintf(buf,L"%f",(double)x);
 SetAttribute(*nodes8.rbegin(),s_DimX,buf);
 swprintf(buf,L"%f",(double)y);
 SetAttribute(*nodes8.rbegin(),s_DimY,buf);
 swprintf(buf,L"%f",(double)z);
 SetAttribute(*nodes8.rbegin(),s_DimZ,buf);
}
