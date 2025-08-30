/**
 * Google Test Main Runner
 * Copyright (C) 2025 STM32F4 Implementation
 */

#include <gtest/gtest.h>

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
