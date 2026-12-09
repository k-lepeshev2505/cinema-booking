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

TEST_F(DateTimeTest, AcceptsMinimumDateTime){
    DateTime minimum{1, 1, 1, 0, 0};

    EXPECT_EQ("0001-01-01 00:00", minimum.getDateTime());
}

TEST_F(DateTimeTest, AcceptsMaximumDateTime){
    DateTime maximum{9999, 12, 31, 23, 59};

    EXPECT_EQ("9999-12-31 23:59", maximum.getDateTime());
}

TEST_F(DateTimeTest, RejectsZeroYear){
    EXPECT_THROW((DateTime{0, 1, 1, 0, 0}), std::invalid_argument);
}

TEST_F(DateTimeTest, RejectsYearAboveMaximum){
    EXPECT_THROW((DateTime{10000, 1, 1, 0, 0}), std::invalid_argument);
}

TEST_F(DateTimeTest, RejectsZeroMonth){
    EXPECT_THROW((DateTime{2026, 0, 1, 0, 0}), std::invalid_argument);
}

TEST_F(DateTimeTest, RejectsZeroDay){
    EXPECT_THROW((DateTime{2026, 1, 0, 0, 0}), std::invalid_argument);
}

TEST_F(DateTimeTest, RejectsNegativeHour){
    EXPECT_THROW((DateTime{2026, 1, 1, -1, 0}), std::invalid_argument);
}

TEST_F(DateTimeTest, RejectsNegativeMinute){
    EXPECT_THROW((DateTime{2026, 1, 1, 0, -1}), std::invalid_argument);
}

TEST_F(DateTimeTest, RejectsFebruary29InNonLeapCentury){
    EXPECT_THROW((DateTime{1900, 2, 29, 12, 0}), std::invalid_argument);
}

TEST_F(DateTimeTest, AcceptsFebruary29InLeapCentury){
    EXPECT_NO_THROW((DateTime{2000, 2, 29, 12, 0}));
}

TEST_F(DateTimeTest, AcceptsLastDayOfShortMonths){
    EXPECT_NO_THROW((DateTime{2026, 4, 30, 12, 0}));
    EXPECT_NO_THROW((DateTime{2026, 6, 30, 12, 0}));
    EXPECT_NO_THROW((DateTime{2026, 9, 30, 12, 0}));
    EXPECT_NO_THROW((DateTime{2026, 11, 30, 12, 0}));
}

TEST_F(DateTimeTest, RejectsDay31InOtherShortMonths){
    EXPECT_THROW((DateTime{2026, 6, 31, 12, 0}), std::invalid_argument);
    EXPECT_THROW((DateTime{2026, 9, 31, 12, 0}), std::invalid_argument);
    EXPECT_THROW((DateTime{2026, 11, 31, 12, 0}), std::invalid_argument);
}

TEST_F(DateTimeTest, ComparesYearsBeforeOtherComponents){
    DateTime earlier{2025, 12, 31, 23, 59};
    DateTime later{2026, 1, 1, 0, 0};

    EXPECT_TRUE(earlier < later);
    EXPECT_FALSE(later < earlier);
}

TEST_F(DateTimeTest, ComparesMonthsBeforeDaysAndTime){
    DateTime earlier{2026, 1, 31, 23, 59};
    DateTime later{2026, 2, 1, 0, 0};

    EXPECT_TRUE(earlier < later);
    EXPECT_FALSE(later < earlier);
}

TEST_F(DateTimeTest, ComparesDaysBeforeTime){
    DateTime earlier{2026, 5, 1, 23, 59};
    DateTime later{2026, 5, 2, 0, 0};

    EXPECT_TRUE(earlier < later);
    EXPECT_FALSE(later < earlier);
}

TEST_F(DateTimeTest, ComparesHoursBeforeMinutes){
    DateTime earlier{2026, 5, 1, 9, 59};
    DateTime later{2026, 5, 1, 10, 0};

    EXPECT_TRUE(earlier < later);
    EXPECT_FALSE(later < earlier);
}

TEST_F(DateTimeTest, ComparesMinutes){
    DateTime earlier{2026, 5, 1, 10, 4};
    DateTime later{2026, 5, 1, 10, 5};

    EXPECT_TRUE(earlier < later);
    EXPECT_FALSE(later < earlier);
}

TEST_F(DateTimeTest, EqualDateTimesAreNotLessThanEachOther){
    DateTime sameDateTime{2026, 1, 2, 9, 5};

    EXPECT_FALSE(dateTime < sameDateTime);
    EXPECT_FALSE(sameDateTime < dateTime);
}

TEST_F(DateTimeTest, FromStringParsesBoundaryDateTimes){
    DateTime minimum = DateTime::fromString("0001-01-01 00:00");
    DateTime maximum = DateTime::fromString("9999-12-31 23:59");

    EXPECT_EQ("0001-01-01 00:00", minimum.getDateTime());
    EXPECT_EQ("9999-12-31 23:59", maximum.getDateTime());
}

TEST_F(DateTimeTest, FromStringRejectsZeroDateComponents){
    EXPECT_THROW(DateTime::fromString("0000-01-01 00:00"), std::invalid_argument);
    EXPECT_THROW(DateTime::fromString("2026-00-01 00:00"), std::invalid_argument);
    EXPECT_THROW(DateTime::fromString("2026-01-00 00:00"), std::invalid_argument);
}
