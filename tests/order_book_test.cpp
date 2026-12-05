#include <gtest/gtest.h>
#include "order_book.hpp"

TEST(OrderBook, StartsEmpty) {
	OrderBook book;

	EXPECT_FALSE(book.best_bid().has_value());
}

TEST (OrderBook, AddLimit) {
	OrderBook book;

	book.add_limit(Side::bid, 100, 10);
	EXPECT_EQ(book.best_bid(), 100);
}

TEST(OrderBook, CancelOrder) {

	OrderBook book;

	auto id = book.add_limit(Side::bid, 100, 10);
	if (id)
		EXPECT_TRUE	(book.cancel(*id));

	EXPECT_FALSE(book.best_bid().has_value());

}

// EXPLICAR O PORQUE DE *ID