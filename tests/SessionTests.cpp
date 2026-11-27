#include "Session.h"
#include <gtest/gtest.h>
#include <stdexcept>

class SessionTest : public testing::Test{
protected:
    DateTime startsAt{2026, 11, 15, 18, 0};
    DateTime endsAt{2026, 11, 15, 20, 0};
    Session session{10, "Film A", 1, startsAt, endsAt};
};

TEST_F(SessionTest, ReturnsCorrectComponents){
    EXPECT_EQ(10, session.getId());
    EXPECT_EQ("Film A", session.getFilmTitle());
    EXPECT_EQ(1, session.getHallId());
    EXPECT_EQ(startsAt.getDateTime(), session.getStartsAt().getDateTime());
    EXPECT_EQ(endsAt.getDateTime(), session.getEndsAt().getDateTime());
}

TEST_F(SessionTest, PreservesProvidedId){
    Session session2{11, "Film B", 2, startsAt, endsAt};

    EXPECT_EQ(11, session2.getId());
}

TEST_F(SessionTest, EqualsCopiedId){
    Session copied{session};

    EXPECT_EQ(session.getId(), copied.getId());
}

TEST_F(SessionTest, RejectsZeroId){
    EXPECT_THROW((Session{0, "Film C", 1, startsAt, endsAt}), std::invalid_argument);
}

TEST_F(SessionTest, RejectsNegativeId){
    EXPECT_THROW((Session{-1, "Film C", 1, startsAt, endsAt}), std::invalid_argument);
}

TEST_F(SessionTest, RejectsEmptyFilmTitle){
    EXPECT_THROW((Session{10, "", 1, startsAt, endsAt}), std::invalid_argument);
}

TEST_F(SessionTest, RejectsWhitespaceOnlyFilmTitle) {
    EXPECT_THROW((Session{10, " \t\r\n\f\v", 1, startsAt, endsAt}), std::invalid_argument);
}

TEST_F(SessionTest, RejectsZeroHallId){
    EXPECT_THROW((Session{10, "Film C", 0, startsAt, endsAt}), std::invalid_argument);
}

TEST_F(SessionTest, RejectsNegativeHallId){
    EXPECT_THROW((Session{10, "Film C", -1, startsAt, endsAt}), std::invalid_argument);
}

TEST_F(SessionTest, RejectsEndEqualToStart){
    EXPECT_THROW((Session{10, "Film C", 1, startsAt, startsAt}), std::invalid_argument);
}

TEST_F(SessionTest, RejectsEndBeforeStart){
    DateTime testTime{2026, 11, 15, 17, 0};
    EXPECT_THROW((Session{10, "Film C", 1, startsAt, testTime}), std::invalid_argument);
}

TEST_F(SessionTest, RejectsEndOnPreviousDate){
    DateTime testTime{2026, 11, 14, 20, 0};
    EXPECT_THROW((Session{10, "Film C", 1, startsAt, testTime}), std::invalid_argument);
}

TEST_F(SessionTest, AcceptsSessionAcrossMidnight){
    DateTime start1{2026, 11, 15, 23, 0};
    DateTime end1{2026, 11, 16, 1, 0};
    EXPECT_NO_THROW((Session{10, "Film C", 1, start1, end1}));
}