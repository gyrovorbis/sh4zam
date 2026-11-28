#include <sh4zam/shz_version.h>

#include "shz_ie64_guest.h"

int main(void)
{
    const shz_version_t linked = shz_version_linked();
    uint8_t major = SHZ_VERSION_MAJOR ^ UINT8_MAX;
    uint16_t minor = SHZ_VERSION_MINOR ^ UINT16_MAX;
    uint8_t patch = SHZ_VERSION_PATCH ^ UINT8_MAX;
    shz_version_fields(linked, &major, &minor, &patch);

    bool linked_matches = linked == SHZ_VERSION;
#ifdef SHZ_IE64_EXPECT_FAIL
    linked_matches = !linked_matches;
#endif
    const bool fields_match = major == SHZ_VERSION_MAJOR &&
                              minor == SHZ_VERSION_MINOR &&
                              patch == SHZ_VERSION_PATCH;
    shz_guest_exit(linked_matches && fields_match ? 73u : 74u);
}
