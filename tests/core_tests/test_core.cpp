#include <gtest/gtest.h>

#include "core/core.h"

TEST(CoreTest, GetProjectInfo) {
    const auto& info = core::get_project_info();
    EXPECT_EQ(info.name, "CPPTemplateProject");
    EXPECT_FALSE(info.version.empty());
    EXPECT_FALSE(info.description.empty());
}

TEST(CoreTest, Greet) {
    auto result = core::greet("Alice");
    EXPECT_NE(result.find("Alice"), std::string::npos);
}

TEST(CoreTest, GreetEmptyName) {
    auto result = core::greet("");
    EXPECT_FALSE(result.empty());
}

TEST(CoreTest, GetVersion) {
    auto version = core::get_version();
    EXPECT_FALSE(version.empty());
}

TEST(CoreTest, VersionConsistency) {
    EXPECT_EQ(core::get_version(), core::get_project_info().version);
}
