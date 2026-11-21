namespace std {
struct wstring {
 int pad0; wchar_t buffer[8]; int pad1[2];
 wstring();
 ~wstring();
 wstring& operator=(const wstring&);
// Caller ABI stand-in for the library-recorded LTCG std::operator+:
// lhs arrives in ecx; the result pointer and rhs are stack arguments.
// This convention is documented in include/Renderer/SubmissionQueueProgram.h.
 wstring operator+(const wchar_t*) const;

};

}
class AddInsManager { public: bool IsModuleAddInEnabled(const std::wstring&); void FindAddInFolder(const std::wstring&, bool*, bool*, bool*); };
class EclipseGame { public: static EclipseGame* Get(); AddInsManager* GetAddInManager(); };
std::wstring ConcatWString(const wchar_t*, const std::wstring&);
class Resources { public: static std::wstring __stdcall BuildModulePath(const std::wstring&, unsigned char); };
// FUNCTION: 0x005D4550
std::wstring __stdcall Resources::BuildModulePath(const std::wstring& name, unsigned char forWrite)
{
 std::wstring result;
 AddInsManager* mgr = EclipseGame::Get()->GetAddInManager();
 if (mgr->IsModuleAddInEnabled(name) == true) {
  bool a, b, flag;
  mgr->FindAddInFolder(name, &a, &b, &flag);
  if (flag)
   result = ConcatWString(L"BUILD_ADDINS:", name) + L"\\" + L"Module";
  else
   result = ConcatWString(L"ADDINS:", name) + L"\\" + L"Module";
 } else {
  if (forWrite)
   result = ConcatWString(L"WRITE_MODULES:", name);
  else
   result = ConcatWString(L"MODULES:", name);
 }
 return result;
}






