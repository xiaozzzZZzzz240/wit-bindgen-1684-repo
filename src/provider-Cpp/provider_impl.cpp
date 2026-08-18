// Minimal provider implementation for this reproduction.
//
// The interesting function is F: it receives two own<res0> handles and
// simply hands the first one back to the caller. The second own handle
// (a1) is intentionally left unused, so it is dropped when the wrapper
// object goes out of scope at the end of F. That drop is where the
// generated glue misbehaves: Deregister calls ResourceDrop with the
// *stale* handle index stored in the object at construction time, which
// (after slot reuse) destroys the resource behind a0 instead.
#include "provider_cpp.h"
#include <utility>

namespace exports {
  namespace mydefined {
    namespace min {
      namespace itf {

        Res0::Res0(wit::string name) {
          this->name = std::move(name);
        }

        wit::string Res0::GetName() {
          wit::string copy = this->name;
          return copy;
        }

        Res0::Owned F(Res0::Owned a0, Res0::Owned a1) {
          // Return the very same resource the caller passed in as a0.
          // Its name must therefore survive the round trip.
          return std::move(a0);
        }

      }
    }
  }
}
