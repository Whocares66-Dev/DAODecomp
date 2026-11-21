// FLAGS: /O1 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR
#include <windows.h>
extern void *DAT_00c3f9a0, *DAT_00c3f9a4, *DAT_00c3f9a8, *DAT_00c3f9ac, *DAT_00c3f9b0;
extern "C" void* _encoded_null();
extern "C" void* _encode_pointer(void*);
extern "C" void* _decode_pointer(void*);


extern "C" void _invoke_watson(const wchar_t*,const wchar_t*,const wchar_t*,unsigned,uintptr_t);
typedef int (WINAPI *MB)(HWND,LPCSTR,LPCSTR,UINT);
typedef HWND (WINAPI *GA)();
typedef HWND (WINAPI *GL)(HWND);
typedef HWINSTA (WINAPI *GP)();
typedef BOOL (WINAPI *GU)(HANDLE,int,PVOID,DWORD,LPDWORD);
// FUNCTION: 0x009037F2
int __cdecl __crtMessageBoxA(const char* text, const char* caption, unsigned type) {
 void* nullvalue = _encoded_null();
 HWND window = 0;
 unsigned platform = 0;
 unsigned major = 0;
 if (!DAT_00c3f9a0) {
  HMODULE module = LoadLibraryA("USER32.DLL");
  if (!module) goto fail;
  FARPROC proc = GetProcAddress(module,"MessageBoxA");
  if (!proc) goto fail;
  DAT_00c3f9a0 = _encode_pointer((void*)proc);
  DAT_00c3f9a4 = _encode_pointer((void*)GetProcAddress(module,"GetActiveWindow"));
  DAT_00c3f9a8 = _encode_pointer((void*)GetProcAddress(module,"GetLastActivePopup"));
  if (_get_osplatform(&platform)) _invoke_watson(0,0,0,0,0);
  if (platform == 2) {
   DAT_00c3f9b0 = _encode_pointer((void*)GetProcAddress(module,"GetUserObjectInformationA"));
   if (DAT_00c3f9b0) DAT_00c3f9ac = _encode_pointer((void*)GetProcAddress(module,"GetProcessWindowStation"));
  }
 }
 if (DAT_00c3f9ac != nullvalue && DAT_00c3f9b0 != nullvalue) {
  GP gp = (GP)_decode_pointer(DAT_00c3f9ac);
  GU gu = (GU)_decode_pointer(DAT_00c3f9b0);
  USEROBJECTFLAGS flags; DWORD needed;
  HWINSTA station;
  if (gp && gu && (!(station = gp()) || !gu(station,1,&flags,12,&needed) || !(flags.dwFlags & 1))) {
   if (_get_winmajor(&major)) _invoke_watson(0,0,0,0,0);
   if (major >= 4) type |= 0x200000; else type |= 0x40000;
   goto show;
  }
 }
 if (DAT_00c3f9a4 != nullvalue) {
  GA ga = (GA)_decode_pointer(DAT_00c3f9a4);
  if (ga && (window = ga()) && DAT_00c3f9a8 != nullvalue) {
   GL gl = (GL)_decode_pointer(DAT_00c3f9a8);
   if (gl) window = gl(window);
  }
 }
show:
 MB mb = (MB)_decode_pointer(DAT_00c3f9a0);
 if (mb != 0) { int r = mb(window,text,caption,type); return r; }
fail:
 return 0;
}


