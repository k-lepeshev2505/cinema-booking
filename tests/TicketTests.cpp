#include "Ticket.h"
#include <gtest/gtest.h>
#include <stdexcept>

class TicketTest : public testing::Test{
protected:
    Seat seat{2,5};
    Ticket ticket{1, 1, seat};
};

TEST_F(TicketTest, ReturnsCorrectComponents){
    EXPECT_EQ(1, ticket.getId());
    EXPECT_EQ(1, ticket.getSessionId());
    EXPECT_EQ(seat.getRow(), ticket.getSeat().getRow());
    EXPECT_EQ(seat.getNumber(), ticket.getSeat().getNumber());
}

TEST_F(TicketTest, StartsAsReserved){
    EXPECT_EQ(TicketStatus::Reserved, ticket.getStatus());
}

TEST_F(TicketTest, RejectsZeroId){
    EXPECT_THROW((Ticket{0, 15, Seat(2, 4)}), std::invalid_argument);
}

TEST_F(TicketTest, RejectsNegativeId){
    EXPECT_THROW((Ticket{-1, 15, Seat(2, 4)}), std::invalid_argument);
}

TEST_F(TicketTest, PreservesProvidedId){
    Seat seat2{3,5};
    Ticket ticket2{2, 1, seat2};
    EXPECT_EQ(2, ticket2.getId());
}

TEST_F(TicketTest, EqualsCopiedId){
    Ticket copied{ticket};
    EXPECT_EQ(ticket.getId(), copied.getId());
}

TEST_F(TicketTest, RejectsZeroSessionId){
    EXPECT_THROW((Ticket {1, 0, seat}), std::invalid_argument);
}

TEST_F(TicketTest, RejectsNegativeSessionId){
    EXPECT_THROW((Ticket {1, -1, seat}), std::invalid_argument);
}

TEST_F(TicketTest, SellsReservedTicket){
    const int oldId = ticket.getId();
    
    EXPECT_NO_THROW(ticket.sell());
    EXPECT_EQ(TicketStatus::Sold, ticket.getStatus());
    EXPECT_EQ(oldId, ticket.getId());
}

TEST_F(TicketTest, CancelsReservedTicket){
    const int oldId = ticket.getId();

    EXPECT_NO_THROW(ticket.cancel());
    EXPECT_EQ(TicketStatus::Cancelled, ticket.getStatus());
    EXPECT_EQ(oldId, ticket.getId());
}

TEST_F(TicketTest, RejectsSellingSoldTicket){
    Seat seat2{3,5};
    Ticket ticket2{2, 1, seat2};
    EXPECT_NO_THROW(ticket2.sell());
    EXPECT_THROW(ticket2.sell(), std::logic_error);
    EXPECT_EQ(TicketStatus::Sold, ticket2.getStatus());
}

TEST_F(TicketTest, RejectsCancellingSoldTicket){
    Seat seat2{3,5};
    Ticket ticket2{2, 1, seat2};
    EXPECT_NO_THROW(ticket2.sell());
    EXPECT_THROW(ticket2.cancel(), std::logic_error);
    EXPECT_EQ(TicketStatus::Sold, ticket2.getStatus());
}

TEST_F(TicketTest, RejectsCancellingCancelledTicket){
    Seat seat2{3,5};
    Ticket ticket2{2, 1, seat2};
    EXPECT_NO_THROW(ticket2.cancel());
    EXPECT_THROW(ticket2.cancel(), std::logic_error);
    EXPECT_EQ(TicketStatus::Cancelled, ticket2.getStatus());
}

TEST_F(TicketTest, RejectsSellingCancelledTicket){
    Seat seat2{3,5};
    Ticket ticket2{2, 1, seat2};
    EXPECT_NO_THROW(ticket2.cancel());
    EXPECT_THROW(ticket2.sell(), std::logic_error);
    EXPECT_EQ(TicketStatus::Cancelled, ticket2.getStatus());
}

TEST_F(TicketTest, PreservesProvidedReservedStatus){
    Ticket restored{42, 15, seat, TicketStatus::Reserved};

    EXPECT_EQ(TicketStatus::Reserved, restored.getStatus());
}

TEST_F(TicketTest, PreservesProvidedSoldStatus){
    Ticket restored{42, 15, seat, TicketStatus::Sold};

    EXPECT_EQ(TicketStatus::Sold, restored.getStatus());
}

TEST_F(TicketTest, PreservesProvidedCancelledStatus){
    Ticket restored{42, 15, seat, TicketStatus::Cancelled};

    EXPECT_EQ(TicketStatus::Cancelled, restored.getStatus());
}

TEST_F(TicketTest, RejectsInvalidStatus){
    Seat seat2{3,5};
    EXPECT_THROW((Ticket{2, 1, seat2, static_cast<TicketStatus>(99)}), std::invalid_argument);
}