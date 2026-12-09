#include "Seat.h"
#include <gtest/gtest.h>
#include <stdexcept>

class SeatTest : public testing::Test{
protected:
    Seat seat{2, 5};
};

TEST_F(SeatTest, ReturnsCorrectComponents){
    EXPECT_EQ(2, seat.getRow());
    EXPECT_EQ(5, seat.getNumber());
}

TEST_F(SeatTest, AcceptsFirstSeat){
    Seat firstSeat{1, 1};

    EXPECT_EQ(1, firstSeat.getRow());
    EXPECT_EQ(1, firstSeat.getNumber());
}

TEST_F(SeatTest, RejectsZeroRow){
    EXPECT_THROW((Seat{0, 5}), std::invalid_argument);
}

TEST_F(SeatTest, RejectsNegativeRow){
    EXPECT_THROW((Seat{-1, 5}), std::invalid_argument);
}

TEST_F(SeatTest, RejectsZeroNumber){
    EXPECT_THROW((Seat{2, 0}), std::invalid_argument);
}

TEST_F(SeatTest, RejectsNegativeNumber){
    EXPECT_THROW((Seat{2, -1}), std::invalid_argument);
}
