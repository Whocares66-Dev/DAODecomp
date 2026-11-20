#include <vector>
struct LockerUploadRequest { int d[26]; LockerUploadRequest(); LockerUploadRequest(const LockerUploadRequest&); ~LockerUploadRequest(); bool operator==(const LockerUploadRequest& o) const { return d[0] == o.d[0]; } bool operator<(const LockerUploadRequest& o) const { return d[0] < o.d[0]; } };
// FUNCTION: 0x00493F20 std::vector<LockerUploadRequest>::push_back
template class std::vector<LockerUploadRequest>;

