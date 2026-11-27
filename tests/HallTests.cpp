#include "Hall.h"
#include <gtest/gtest.h>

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