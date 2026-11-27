CREATE TABLE halls (
    id INTEGER GENERATED ALWAYS AS IDENTITY PRIMARY KEY,
    name TEXT NOT NULL,
    row_count INTEGER NOT NULL CHECK (row_count > 0),
    seats_per_row INTEGER NOT NULL CHECK (seats_per_row > 0),

    CONSTRAINT halls_name_not_blank
        CHECK (name ~ '[^[:space:]]')
);

CREATE EXTENSION IF NOT EXISTS btree_gist;

CREATE TABLE sessions (
    id INTEGER GENERATED ALWAYS AS IDENTITY PRIMARY KEY,
    film_title TEXT NOT NULL,
    hall_id INTEGER NOT NULL REFERENCES halls(id),
    starts_at TIMESTAMP WITHOUT TIME ZONE NOT NULL,
    ends_at TIMESTAMP WITHOUT TIME ZONE NOT NULL,

    CONSTRAINT sessions_title_not_blank
        CHECK (film_title ~ '[^[:space:]]'),

    CONSTRAINT sessions_valid_interval
        CHECK (starts_at < ends_at),

    CONSTRAINT sessions_supported_dates
        CHECK(
            starts_at >= TIMESTAMP '0001-01-01'
            AND ends_at < TIMESTAMP '10000-01-01'
        ),

    CONSTRAINT sessions_minute_precision
        CHECK(
            starts_at = date_trunc('minute', starts_at)
            AND ends_at = date_trunc('minute', ends_at)
        ),

    CONSTRAINT sessions_no_overlap
        EXCLUDE USING gist (
            hall_id WITH =,
            tsrange(starts_at, ends_at, '[)') WITH &&
        )
);

CREATE TABLE tickets(
    id INTEGER GENERATED ALWAYS AS IDENTITY PRIMARY KEY,
    session_id INTEGER NOT NULL REFERENCES sessions(id),
    seat_row INTEGER NOT NULL CHECK (seat_row > 0),
    seat_number INTEGER NOT NULL CHECK (seat_number > 0),
    "status" TEXT NOT NULL DEFAULT 'Reserved',

    CONSTRAINT tickets_valid_status
        CHECK (status IN ('Reserved', 'Sold', 'Cancelled'))
);

CREATE UNIQUE INDEX tickets_unique_occupied_seat
    ON tickets (session_id, seat_row, seat_number)
    WHERE "status" IN ('Reserved', 'Sold');