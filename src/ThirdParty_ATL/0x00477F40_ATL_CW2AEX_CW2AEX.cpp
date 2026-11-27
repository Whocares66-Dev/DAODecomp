#include <stdlib.h>
namespace ATL {
template <int N> class CW2AEX {
public:
  void *m_psz;
  ~CW2AEX();
};
} // namespace ATL
// FUNCTION: 0x00477F40
ATL::CW2AEX<128>::~CW2AEX() {
  if (m_psz != (char *)this + 4)
    free(m_psz);
}
