#include "Hall.h"
#include <gtest/gtest.h>
#include <stdexcept>

class HallTest : public testing::Test{
    protected:
        Hall hall {1, "Small Hall", 3, 5};
};

TEST_F(HallTest, ContainsValidSeat){
    EXPECT_TRUE(hall.contains(Seat{3,5}));
}

TEST_F(HallTest, RejectSeatBeyondRowSize){
    EXPECT_FALSE(hall.contains(Seat{3,6}));
}

TEST_F(HallTest, RejectSeatBeyondHallSize){
    EXPECT_FALSE(hall.contains(Seat{4,5}));
}

TEST_F(HallTest, ReturnsCorrectComponents){
    EXPECT_EQ(1, hall.getId());
    EXPECT_EQ("Small Hall", hall.getName());
    EXPECT_EQ(3, hall.getRowCount());
    EXPECT_EQ(5, hall.getSeatsPerRow());
}

TEST_F(HallTest, RejectsZeroId){
    EXPECT_THROW((Hall{0, "Small Hall", 3, 5}), std::invalid_argument);
}

TEST_F(HallTest, RejectsNegativeId){
    EXPECT_THROW((Hall{-1, "Small Hall", 3, 5}), std::invalid_argument);
}

TEST_F(HallTest, RejectsEmptyName){
    EXPECT_THROW((Hall{1, "", 3, 5}), std::invalid_argument);
}

TEST_F(HallTest, RejectsWhitespaceOnlyName){
    EXPECT_THROW((Hall{1, " \t\r\n\f\v", 3, 5}), std::invalid_argument);
}

TEST_F(HallTest, RejectsZeroRowCount){
    EXPECT_THROW((Hall{1, "Small Hall", 0, 5}), std::invalid_argument);
}

TEST_F(HallTest, RejectsNegativeRowCount){
    EXPECT_THROW((Hall{1, "Small Hall", -1, 5}), std::invalid_argument);
}

TEST_F(HallTest, RejectsZeroSeatsPerRow){
    EXPECT_THROW((Hall{1, "Small Hall", 3, 0}), std::invalid_argument);
}

TEST_F(HallTest, RejectsNegativeSeatsPerRow){
    EXPECT_THROW((Hall{1, "Small Hall", 3, -1}), std::invalid_argument);
}

TEST_F(HallTest, AcceptsNameWithSurroundingWhitespace){
    Hall hallWithSpaces{2, " Small Hall ", 3, 5};

    EXPECT_EQ(" Small Hall ", hallWithSpaces.getName());
}

TEST_F(HallTest, AcceptsSingleSeatHall){
    Hall singleSeatHall{2, "Single seat hall", 1, 1};

    EXPECT_TRUE(singleSeatHall.contains(Seat{1, 1}));
    EXPECT_FALSE(singleSeatHall.contains(Seat{2, 1}));
    EXPECT_FALSE(singleSeatHall.contains(Seat{1, 2}));
}
