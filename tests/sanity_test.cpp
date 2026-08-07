#include <gtest/gtest.h>

// Sanity check only: confirms the GoogleTest framework is wired up
// correctly (FetchContent downloaded it, it compiled, it linked, and
// CTest can discover and run it). Real NimbusDB tests start in Phase 2.
TEST(SanityCheck, BasicArithmetic) {
    EXPECT_EQ(2 + 2, 4);
}
