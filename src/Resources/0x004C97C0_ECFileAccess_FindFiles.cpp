#include <windows.h>
#include <wchar.h>
namespace std {
struct wstring {
 int unk0; union { wchar_t buf[8]; wchar_t* ptr; } storage;
 unsigned size, capacity;
 wstring(); wstring(const wstring&); ~wstring();
 wstring& append(unsigned, wchar_t); wstring& append(const wstring&);
 wstring& operator=(const wstring&);
 const wchar_t* c_str() const { return capacity >= 8 ? storage.ptr : storage.buf; }
 const wchar_t& operator[](unsigned i) const { if (i <= size) return c_str()[i]; return c_str()[size]; }
};
template<class T> class vector { public: void FUN_004C93E0(const T&); void FUN_004C9550(); };
}
namespace ECBase { class ECString { public: std::wstring text; void Assign(const wchar_t*); }; }
class ECFileAccess {
public:
 struct DirectoryEntry { std::wstring name; int unk1C; unsigned __int64 unk20; unsigned unk28; bool unk2C; DirectoryEntry() : unk20(0), unk28(0), unk2C(false) {} };
 static bool FindFiles(const std::wstring&, const std::wstring&, std::vector<DirectoryEntry>&, bool);
};
// FUNCTION: 0x004C97C0
bool ECFileAccess::FindFiles(const std::wstring& path, const std::wstring& pattern, std::vector<DirectoryEntry>& files, bool sort)
{
 bool result = false, done = false;
 std::wstring search(path);
 DirectoryEntry entry;
 if (search[search.size - 1] != L'\\') search.append(1, L'\\');
 search.append(pattern);
 WIN32_FIND_DATAW data;
 HANDLE handle = FindFirstFileW(search.c_str(), &data);
 if (handle != INVALID_HANDLE_VALUE) {
  BOOL (WINAPI *nextFile)(HANDLE, LPWIN32_FIND_DATAW) = FindNextFileW;
  result = true;
  do {
   ECBase::ECString name;
   if (wcscmp(data.cFileName, L".") != 0 && wcscmp(data.cFileName, L"..") != 0) {
    entry.unk2C = (data.dwFileAttributes >> 4) & 1;
    name.Assign(data.cFileName);
    entry.name = name.text;
    entry.unk28 = data.nFileSizeLow;
    entry.unk20 = (((unsigned __int64)data.ftLastWriteTime.dwHighDateTime << 32) | data.ftLastWriteTime.dwLowDateTime) - 116444736000000000ULL;
    entry.unk20 /= 10000000;
    files.FUN_004C93E0(entry);
   }
   if (!nextFile(handle, &data)) { if (GetLastError() != ERROR_NO_MORE_FILES) { done = true; result = false; } else { done = true; } }
  } while (!done);
  if (sort) files.FUN_004C9550();
  FindClose(handle);
 }
 return result;
}




