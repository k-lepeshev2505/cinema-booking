#include "DateTime.h"
#include "gtest/gtest.h"
#include <stdexcept>

class DateTimeTest : public testing::Test{
protected:
    DateTime dateTime{2026, 1, 2, 9, 5};
};

TEST_F(DateTimeTest, ReturnsCorrectComponents){
    EXPECT_EQ(2026, dateTime.getYear());
    EXPECT_EQ(1, dateTime.getMonth());
    EXPECT_EQ(2, dateTime.getDay());
    EXPECT_EQ(9, dateTime.getHour());
    EXPECT_EQ(5, dateTime.getMinute());
}

TEST_F(DateTimeTest, FormatsTimeWithLeadingZeros){
    EXPECT_EQ("09:05", dateTime.getTime());
}

TEST_F(DateTimeTest, FormatsDateWithLeadingZeros){
    EXPECT_EQ("2026-01-02", dateTime.getDate());
}

TEST_F(DateTimeTest, FormatsDateTimeWithLeadingZeros){
    EXPECT_EQ("2026-01-02 09:05", dateTime.getDateTime());
}

TEST_F(DateTimeTest, RejectsYearBeyondYearLength){
    EXPECT_THROW((DateTime{-1, 5, 31, 12, 0}), std::invalid_argument);
}

TEST_F(DateTimeTest, RejectsMonthBeyondMonthLength){
    EXPECT_THROW((DateTime{2026, 13, 31, 12, 0}), std::invalid_argument);
}

TEST_F(DateTimeTest, RejectsDayBeyondDayLength){
    EXPECT_THROW((DateTime{2026, 4, 31, 12, 0}), std::invalid_argument);
}

TEST_F(DateTimeTest, RejectsHourBeyondHourLength){
    EXPECT_THROW((DateTime{2026, 5, 31, 24, 0}), std::invalid_argument);
}

TEST_F(DateTimeTest, RejectsMinuteBeyondMinuteLength){
    EXPECT_THROW((DateTime{2026, 5, 31, 23, 60}), std::invalid_argument);
}

TEST_F(DateTimeTest, RejectsFebruary29InCommonYear){
    EXPECT_THROW((DateTime{2026, 2, 29, 12, 0}), std::invalid_argument);
}

TEST_F(DateTimeTest, AcceptsFebruary29InLeapYear){
    EXPECT_NO_THROW((DateTime{2024, 2, 29, 12, 0}));
}

TEST_F(DateTimeTest, FromStringParsesValidDateTime){
    DateTime result = DateTime::fromString("2026-11-20 18:05");

    EXPECT_EQ(result.getYear(), 2026);
    EXPECT_EQ(result.getMonth(), 11);
    EXPECT_EQ(result.getDay(), 20);
    EXPECT_EQ(result.getHour(), 18);
    EXPECT_EQ(result.getMinute(), 5);
}

TEST_F(DateTimeTest, FromStringPreservesLeadingZeros){
    DateTime result = DateTime::fromString("0001-01-02 03:04");

    EXPECT_EQ("0001-01-02 03:04", result.getDateTime());
}

TEST_F(DateTimeTest, FromStringRejectsInvalidLength){
    EXPECT_THROW(DateTime::fromString(""), std::invalid_argument);
    EXPECT_THROW(DateTime::fromString("03:04"), std::invalid_argument);
    EXPECT_THROW(DateTime::fromString("2026-11-20 18:05:00"), std::invalid_argument);
}

TEST_F(DateTimeTest, FromStringRejectsInvalidSeparators){
    EXPECT_THROW(DateTime::fromString("2026 11-20 18:05"), std::invalid_argument);
    EXPECT_THROW(DateTime::fromString("2026-11 20 18:05"), std::invalid_argument);
    EXPECT_THROW(DateTime::fromString("2026-11-20-18:05"), std::invalid_argument);
    EXPECT_THROW(DateTime::fromString("2026-11-20 18 05"), std::invalid_argument);
    EXPECT_NO_THROW(DateTime::fromString("2026-11-20 18:05"));
}

TEST_F(DateTimeTest, FromStringRejectsNonDigitCharacters){
    EXPECT_THROW(DateTime::fromString("20x6-11-20 19:05"), std::invalid_argument);
    EXPECT_THROW(DateTime::fromString("2026-1x-20 18:05"), std::invalid_argument);
    EXPECT_THROW(DateTime::fromString("2026-11-2x 18:05"), std::invalid_argument);
    EXPECT_THROW(DateTime::fromString("2026-11-20 1x:05"), std::invalid_argument);
    EXPECT_THROW(DateTime::fromString("2026-11-20 18:x5"), std::invalid_argument);
}

TEST_F(DateTimeTest, FromStringRejectsInvalidDate){
    EXPECT_THROW(DateTime::fromString("2026-02-30 18:00"), std::invalid_argument);
}

TEST_F(DateTimeTest, FromStringRejectsInvalidTime){
    EXPECT_THROW(DateTime::fromString("2026-11-20 24:00"), std::invalid_argument);
    EXPECT_THROW(DateTime::fromString("2026-11-20 18:60"), std::invalid_argument);
}