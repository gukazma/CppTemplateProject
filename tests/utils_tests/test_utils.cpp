#include <gtest/gtest.h>

#include <nlohmann/json.hpp>

#include "utils/utils.h"

TEST(UtilsTest, ProjectInfoToJson) {
    auto json_str = utils::project_info_to_json();
    auto j = nlohmann::json::parse(json_str);
    EXPECT_TRUE(j.contains("name"));
    EXPECT_TRUE(j.contains("version"));
    EXPECT_TRUE(j.contains("description"));
    EXPECT_EQ(j["name"], "CPPTemplateProject");
}

TEST(UtilsTest, ToJson) {
    auto json_str = utils::to_json("greeting", "hello");
    auto j = nlohmann::json::parse(json_str);
    EXPECT_EQ(j["greeting"], "hello");
}

TEST(UtilsTest, ToUpper) {
    EXPECT_EQ(utils::to_upper("hello"), "HELLO");
    EXPECT_EQ(utils::to_upper("Hello World"), "HELLO WORLD");
    EXPECT_EQ(utils::to_upper(""), "");
}

TEST(UtilsTest, ToUpperDigitsAndSpecialChars) {
    EXPECT_EQ(utils::to_upper("abc123"), "ABC123");
    EXPECT_EQ(utils::to_upper("hello!@#"), "HELLO!@#");
    EXPECT_EQ(utils::to_upper("ALREADY"), "ALREADY");
}
