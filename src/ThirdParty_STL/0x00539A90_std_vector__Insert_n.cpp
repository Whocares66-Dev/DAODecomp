#include <vector>
namespace Math { class CollisionOutputParameter { public: virtual ~CollisionOutputParameter() {} CollisionOutputParameter(); CollisionOutputParameter(const CollisionOutputParameter&); CollisionOutputParameter& operator=(const CollisionOutputParameter& x) { for (int i=0;i<15;++i) data[i]=x.data[i]; return *this; } int data[15]; }; }
// FUNCTION: 0x00539A90 std::vector<Math::CollisionOutputParameter>::_Insert_n
template class std::vector<Math::CollisionOutputParameter>;
