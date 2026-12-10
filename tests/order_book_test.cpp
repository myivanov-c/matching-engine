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

	ASSERT_TRUE(id.has_value());
	
	EXPECT_TRUE	(book.cancel(id->orderId));

	EXPECT_FALSE(book.best_bid().has_value());

}


TEST(OrderBook, TwoDifferentBidOrdersAndCancel) {
	OrderBook book;

	auto id1 = book.add_limit(Side::bid, 100, 10);
	auto id2 = book.add_limit(Side::bid, 140, 2);

	ASSERT_TRUE(id1.has_value());
	ASSERT_TRUE(id2.has_value());

	EXPECT_EQ(book.best_bid(), 140);

	EXPECT_TRUE(book.cancel(id2->orderId));

	EXPECT_EQ(book.best_bid(), 100);

}

TEST(OrderBook, TwoSameBidOrdersAndCancel) {
	OrderBook book;

	auto id1 = book.add_limit(Side::bid, 100, 10);
	auto id2 = book.add_limit(Side::bid, 100, 2);

	ASSERT_TRUE(id1.has_value());
	ASSERT_TRUE(id2.has_value());

	EXPECT_EQ(book.best_bid(), 100);

	EXPECT_TRUE(book.cancel(id1->orderId));

	EXPECT_EQ(book.best_bid(), 100);
}

TEST (OrderBook, TwoDifferentAskOrdersAndCancel) {
	OrderBook book;

	auto id1 = book.add_limit(Side::ask, 100, 10);
	auto id2 = book.add_limit(Side::ask, 140, 2);

	ASSERT_TRUE(id1.has_value());
	ASSERT_TRUE(id2.has_value());

	EXPECT_EQ(book.best_ask(), 100);

	EXPECT_TRUE(book.cancel(id1->orderId));

	EXPECT_EQ(book.best_ask(), 140);
}

TEST (OrderBook, TwoSameAskOrdersAndCancel) {
	OrderBook book;

	auto id1 = book.add_limit(Side::ask, 100, 10);
	auto id2 = book.add_limit(Side::ask, 100, 2);

	ASSERT_TRUE(id1.has_value());
	ASSERT_TRUE(id2.has_value());

	EXPECT_EQ(book.best_ask(), 100);

	EXPECT_TRUE(book.cancel(id1->orderId));

	EXPECT_EQ(book.best_ask(), 100);

}

TEST (OrderBook, CancelNonExistingID) {

	OrderBook book;

	EXPECT_FALSE(book.cancel(234));
}

TEST (OrderBook, AddLimitWithInvalidPrice) {
	OrderBook book;

	auto id = book.add_limit(Side::bid, -12, 23);

	EXPECT_FALSE(id.has_value());

	EXPECT_FALSE(book.best_bid().has_value());
	EXPECT_FALSE(book.best_ask().has_value());
}

TEST (OrderBook, AddLimitWithPrice0) {
	OrderBook book;

	auto id = book.add_limit(Side::bid, 0, 23);

	EXPECT_FALSE(id.has_value());

	EXPECT_FALSE(book.best_bid().has_value());
	EXPECT_FALSE(book.best_ask().has_value());
}

TEST (OrderBook, AddLimitWithQuantity0) {
	OrderBook book;

	auto id = book.add_limit(Side::bid, 123, -2);

	EXPECT_FALSE(id.has_value());

	EXPECT_FALSE(book.best_bid().has_value());
	EXPECT_FALSE(book.best_ask().has_value());
}

TEST (OrderBook, AddLimitWithInvalidQuantity) {
	OrderBook book;

	auto id = book.add_limit(Side::bid, 123, 0);

	EXPECT_FALSE(id.has_value());

	EXPECT_FALSE(book.best_bid().has_value());
	EXPECT_FALSE(book.best_ask().has_value());
}


TEST (OrderBook, CancelSameOrderTwice) {
	OrderBook book;

	auto id = book.add_limit(Side::bid, 100, 24);

	ASSERT_TRUE(id.has_value());

	EXPECT_TRUE(book.cancel(id->orderId));
	EXPECT_FALSE(book.cancel(id->orderId));
}

TEST (OrderBook, AddBidCheckAsk) {
	OrderBook book;

	auto id = book.add_limit(Side::bid, 11, 1);

	ASSERT_TRUE(id.has_value());

	EXPECT_FALSE(book.best_ask().has_value());

}


TEST (OrderBook, AddAskCheckBid) {
	OrderBook book;

	auto id = book.add_limit(Side::ask, 11, 1);

	ASSERT_TRUE(id.has_value());

	EXPECT_FALSE(book.best_bid().has_value());
}


TEST (OrderBook, TwoOrdersTwoCancel) {
	OrderBook book;

	auto id1 = book.add_limit(Side::bid, 100, 10);
	auto id2 = book.add_limit(Side::bid, 100, 10);

	ASSERT_TRUE(id1.has_value());
	ASSERT_TRUE(id2.has_value());

	EXPECT_TRUE(book.cancel(id1->orderId));
	EXPECT_TRUE(book.cancel(id2->orderId));

	EXPECT_FALSE(book.best_ask().has_value());
	EXPECT_FALSE(book.best_bid().has_value());

}

TEST (OrderBook, CheckOrderCountAtLevelBidSide) {

	OrderBook book;

	auto id1 = book.add_limit(Side::bid, 100, 12);
	auto id2 = book.add_limit(Side::bid, 100, 135);
	auto id3 = book.add_limit(Side::bid, 100, 15234);

	ASSERT_TRUE(id1.has_value());
	ASSERT_TRUE(id2.has_value());
	ASSERT_TRUE(id3.has_value());

	auto count = book.order_count_at(Side::bid, 100);

	ASSERT_TRUE(count.has_value());

	EXPECT_EQ(*count, 3);
}


TEST (OrderBook, CheckOrderCountAtLevelPlusCancelBidSide) {

	OrderBook book;

	auto id1 = book.add_limit(Side::bid, 100, 12);
	auto id2 = book.add_limit(Side::bid, 100, 135);
	auto id3 = book.add_limit(Side::bid, 100, 15234);

	ASSERT_TRUE(id1.has_value());
	ASSERT_TRUE(id2.has_value());
	ASSERT_TRUE(id3.has_value());

	auto count = book.order_count_at(Side::bid, 100);

	ASSERT_TRUE(count.has_value());

	EXPECT_EQ(*count, 3);

	EXPECT_TRUE(book.cancel(id2->orderId));

	count = book.order_count_at(Side::bid, 100);

	ASSERT_TRUE(count.has_value());

	EXPECT_EQ(*count, 2);

}

TEST (OrderBook, CheckOrderCountAtLevelAskSide) {

	OrderBook book;

	auto id1 = book.add_limit(Side::ask, 100, 12);
	auto id2 = book.add_limit(Side::ask, 100, 135);
	auto id3 = book.add_limit(Side::ask, 100, 15234);

	ASSERT_TRUE(id1.has_value());
	ASSERT_TRUE(id2.has_value());
	ASSERT_TRUE(id3.has_value());

	auto count = book.order_count_at(Side::ask, 100);

	ASSERT_TRUE(count.has_value());

	EXPECT_EQ(*count, 3);
}


TEST (OrderBook, CheckOrderCountAtLevelPlusCancelAskSide) {

	OrderBook book;

	auto id1 = book.add_limit(Side::ask, 100, 12);
	auto id2 = book.add_limit(Side::ask, 100, 135);
	auto id3 = book.add_limit(Side::ask, 100, 15234);

	ASSERT_TRUE(id1.has_value());
	ASSERT_TRUE(id2.has_value());
	ASSERT_TRUE(id3.has_value());

	auto count = book.order_count_at(Side::ask, 100);

	ASSERT_TRUE(count.has_value());

	EXPECT_EQ(*count, 3);

	EXPECT_TRUE(book.cancel(id2->orderId));

	count = book.order_count_at(Side::ask, 100);

	ASSERT_TRUE(count.has_value());

	EXPECT_EQ(*count, 2);
}


TEST (OrderBook, CheckOrderCountAtUknownPriceBidSide) {
	OrderBook book;

	auto id = book.add_limit(Side::bid, 100, 12);

	ASSERT_TRUE (id.has_value());

	auto count = book.order_count_at(Side::bid, 99);

	EXPECT_FALSE(count.has_value());
}


TEST (OrderBook, CheckOrderCountAtUknownPriceAskSide) {
	OrderBook book;

	auto id = book.add_limit(Side::ask, 100, 12);

	ASSERT_TRUE (id.has_value());

	auto count = book.order_count_at(Side::ask, 99);

	EXPECT_FALSE(count.has_value());
}

TEST (OrderBook, CheckTotalQuantityBidSide) {

	OrderBook book;

	auto id1 = book.add_limit(Side::bid, 100, 20);
	auto id2 = book.add_limit(Side::bid, 100, 40);
	auto id3 = book.add_limit(Side::bid, 100, 60);

	ASSERT_TRUE(id1.has_value());
	ASSERT_TRUE(id2.has_value());
	ASSERT_TRUE(id3.has_value());

	auto totalQuantity = book.total_quantity_at(Side::bid, 100);

	ASSERT_TRUE(totalQuantity.has_value());

	EXPECT_EQ(*totalQuantity, 120);
}



TEST (OrderBook, CheckTotalQuantityAskSide) {

	OrderBook book;

	auto id1 = book.add_limit(Side::ask, 100, 20);
	auto id2 = book.add_limit(Side::ask, 100, 40);
	auto id3 = book.add_limit(Side::ask, 100, 60);

	ASSERT_TRUE(id1.has_value());
	ASSERT_TRUE(id2.has_value());
	ASSERT_TRUE(id3.has_value());

	auto totalQuantity = book.total_quantity_at(Side::ask, 100);

	ASSERT_TRUE(totalQuantity.has_value());

	EXPECT_EQ(*totalQuantity, 120);
}


TEST (OrderBook, CheckIfCanceldRightOrderBidSide) {
	
	OrderBook book;

	auto id1 = book.add_limit(Side::bid, 100, 25);
	auto id2 = book.add_limit(Side::bid, 100, 413);
	auto id3 = book.add_limit(Side::bid, 100, 655);

	ASSERT_TRUE(id1.has_value());
	ASSERT_TRUE(id2.has_value());
	ASSERT_TRUE(id3.has_value());

	auto totalQuantity = book.total_quantity_at(Side::bid, 100);

	ASSERT_TRUE(totalQuantity.has_value());

	EXPECT_EQ(*totalQuantity, 1093);

	EXPECT_TRUE(book.cancel(id2->orderId));

	EXPECT_EQ(book.total_quantity_at(Side::bid, 100), 680);
}



TEST (OrderBook, CheckIfCanceldRightOrderAskSide) {
	
	OrderBook book;

	auto id1 = book.add_limit(Side::ask, 100, 25);
	auto id2 = book.add_limit(Side::ask, 100, 413);
	auto id3 = book.add_limit(Side::ask, 100, 655);

	ASSERT_TRUE(id1.has_value());
	ASSERT_TRUE(id2.has_value());
	ASSERT_TRUE(id3.has_value());

	auto totalQuantity = book.total_quantity_at(Side::ask, 100);

	ASSERT_TRUE(totalQuantity.has_value());

	EXPECT_EQ(*totalQuantity, 1093);

	EXPECT_TRUE(book.cancel(id2->orderId));

	EXPECT_EQ(book.total_quantity_at(Side::ask, 100), 680);
}




TEST (OrderBook, BidTradeTestNoAskSideLeft) {
	OrderBook book;

	auto id1 = book.add_limit(Side::ask, 100, 25);
	auto id2 = book.add_limit(Side::ask, 100, 413);
	auto id3 = book.add_limit(Side::ask, 100, 655);

	ASSERT_TRUE(id1.has_value());
	ASSERT_TRUE(id2.has_value());
	ASSERT_TRUE(id3.has_value());

	auto id4 = book.add_limit(Side::bid, 100, 2000);		

	ASSERT_TRUE(id4.has_value());

	EXPECT_FALSE(book.total_quantity_at(Side::ask, 100).has_value());
	EXPECT_FALSE(book.best_ask().has_value());
	EXPECT_EQ(book.total_quantity_at(Side::bid, 100), 907);
	EXPECT_EQ(book.best_bid(), 100);
}


TEST (OrderBook, BidTradeTestNoPriceMatch) {

	OrderBook book;

	auto id1 = book.add_limit(Side::ask, 100, 25);
	auto id2 = book.add_limit(Side::ask, 100, 413);
	auto id3 = book.add_limit(Side::ask, 100, 655);


	ASSERT_TRUE(id1.has_value());
	ASSERT_TRUE(id2.has_value());
	ASSERT_TRUE(id3.has_value());

	auto id4 = book.add_limit(Side::bid, 90, 2000);

	ASSERT_TRUE(id4.has_value());

	EXPECT_EQ(book.best_ask(), 100);
	EXPECT_EQ(book.best_bid(), 90);
}


TEST (OrderBook, BidTradeTestExactMatch) {

	OrderBook book;

	auto id1 = book.add_limit(Side::ask, 100, 25);
	auto id2 = book.add_limit(Side::ask, 100, 413);
	auto id3 = book.add_limit(Side::ask, 100, 655);

	ASSERT_TRUE(id1.has_value());
	ASSERT_TRUE(id2.has_value());
	ASSERT_TRUE(id3.has_value());

	auto id4 = book.add_limit(Side::bid, 100, 25);
	auto id5 = book.add_limit(Side::bid, 100, 413);
	auto id6 = book.add_limit(Side::bid, 100, 655);

	ASSERT_TRUE(id4.has_value());
	ASSERT_TRUE(id5.has_value());
	ASSERT_TRUE(id6.has_value());

	EXPECT_FALSE(book.order_count_at(Side::ask, 100).has_value());
	EXPECT_FALSE(book.order_count_at(Side::bid, 100).has_value());
}


TEST (OrderBook, BidTradeTestPartialMatch) {

	OrderBook book;

	auto id1 = book.add_limit(Side::ask, 100, 25);
	auto id2 = book.add_limit(Side::ask, 102, 413);
	auto id3 = book.add_limit(Side::ask, 200, 655);

	ASSERT_TRUE(id1.has_value());
	ASSERT_TRUE(id2.has_value());
	ASSERT_TRUE(id3.has_value());

	auto id4 = book.add_limit(Side::bid, 103, 439);

	ASSERT_TRUE(id4.has_value());

	EXPECT_EQ(book.total_quantity_at(Side::ask, 200), 655);
	EXPECT_FALSE(book.order_count_at(Side::ask, 100).has_value());
	EXPECT_FALSE(book.order_count_at(Side::ask, 102).has_value());

	EXPECT_EQ(book.total_quantity_at(Side::bid, 103), 1);
}

TEST (OrderBook, AskTradeTestNoBidSideLeft) {

	OrderBook book;

	auto id1 = book.add_limit(Side::bid, 100, 25);
	auto id2 = book.add_limit(Side::bid, 100, 413);
	auto id3 = book.add_limit(Side::bid, 100, 655);

	ASSERT_TRUE(id1.has_value());
	ASSERT_TRUE(id2.has_value());
	ASSERT_TRUE(id3.has_value());

	auto id4 = book.add_limit(Side::ask, 100, 2000);		

	ASSERT_TRUE(id4.has_value());

	EXPECT_FALSE(book.total_quantity_at(Side::bid, 100).has_value());
	EXPECT_FALSE(book.best_bid().has_value());
	EXPECT_EQ(book.total_quantity_at(Side::ask, 100), 907);
	EXPECT_EQ(book.best_ask(), 100);
}


TEST (OrderBook, AskTradeTestNoPriceMatch) {

	OrderBook book;

	auto id1 = book.add_limit(Side::bid, 100, 25);
	auto id2 = book.add_limit(Side::bid, 100, 413);
	auto id3 = book.add_limit(Side::bid, 100, 655);


	ASSERT_TRUE(id1.has_value());
	ASSERT_TRUE(id2.has_value());
	ASSERT_TRUE(id3.has_value());

	auto id4 = book.add_limit(Side::ask, 110, 2000);

	ASSERT_TRUE(id4.has_value());

	EXPECT_EQ(book.best_ask(), 110);
	EXPECT_EQ(book.best_bid(), 100);
}


TEST (OrderBook, AskTradeTestExactMatch) {

	OrderBook book;

	auto id1 = book.add_limit(Side::bid, 100, 25);
	auto id2 = book.add_limit(Side::bid, 100, 413);
	auto id3 = book.add_limit(Side::bid, 100, 655);

	ASSERT_TRUE(id1.has_value());
	ASSERT_TRUE(id2.has_value());
	ASSERT_TRUE(id3.has_value());

	auto id4 = book.add_limit(Side::ask, 100, 25);
	auto id5 = book.add_limit(Side::ask, 100, 413);
	auto id6 = book.add_limit(Side::ask, 100, 655);

	ASSERT_TRUE(id4.has_value());
	ASSERT_TRUE(id5.has_value());
	ASSERT_TRUE(id6.has_value());

	EXPECT_FALSE(book.order_count_at(Side::bid, 100).has_value());
	EXPECT_FALSE(book.order_count_at(Side::ask, 100).has_value());
}


TEST (OrderBook, AskTradeTestPartialMatch) {

	OrderBook book;

	auto id1 = book.add_limit(Side::bid, 100, 25);
	auto id2 = book.add_limit(Side::bid, 102, 413);
	auto id3 = book.add_limit(Side::bid, 200, 655);

	ASSERT_TRUE(id1.has_value());
	ASSERT_TRUE(id2.has_value());
	ASSERT_TRUE(id3.has_value());

	auto id4 = book.add_limit(Side::ask, 103, 439);

	ASSERT_TRUE(id4.has_value());

	EXPECT_EQ(book.total_quantity_at(Side::bid, 200), 216);
	EXPECT_TRUE(book.order_count_at(Side::bid, 100).has_value());
	EXPECT_TRUE(book.order_count_at(Side::bid, 102).has_value());

	EXPECT_FALSE(book.best_ask().has_value());
}



TEST (OrderBook, limitLogTestBidSide) {

	OrderBook book;

	auto id1 = book.add_limit(Side::ask, 100, 25);
	auto id2 = book.add_limit(Side::ask, 102, 413);
	auto id3 = book.add_limit(Side::ask, 105, 655);

	
	ASSERT_TRUE(id1.has_value());
	ASSERT_TRUE(id2.has_value());
	ASSERT_TRUE(id3.has_value());

	auto id4 = book.add_limit(Side::bid, 106, 2000);

	ASSERT_TRUE(id4.has_value());

	Trade Expectedtrade1 {.bidSideOrder = id4->orderId, .askSideOrder = id1->orderId, .quantityTraded = 25, .tradedAtPrice = 100};
	Trade Expectedtrade2 {.bidSideOrder = id4->orderId, .askSideOrder = id2->orderId, .quantityTraded = 413, .tradedAtPrice = 102};
	Trade Expectedtrade3 {.bidSideOrder = id4->orderId, .askSideOrder = id3->orderId, .quantityTraded = 655, .tradedAtPrice = 105};


	ASSERT_FALSE(id4->trades.empty());
	ASSERT_EQ(id4->trades.size(), 3u);

	EXPECT_TRUE(id4->trades[0] == Expectedtrade1);
	EXPECT_TRUE(id4->trades[1] == Expectedtrade2);
	EXPECT_TRUE(id4->trades[2] == Expectedtrade3);

	EXPECT_EQ(book.total_quantity_at(Side::bid, 106), 907);
	EXPECT_EQ(id4->quantityLeftToTrade, 907);

	EXPECT_FALSE(book.best_ask().has_value());
}


TEST (OrderBook, limitLogTestBidSideAskSide) {

	OrderBook book;

	auto id1 = book.add_limit(Side::bid, 100, 25);
	auto id2 = book.add_limit(Side::bid, 102, 413);
	auto id3 = book.add_limit(Side::bid, 105, 655);

	
	ASSERT_TRUE(id1.has_value());
	ASSERT_TRUE(id2.has_value());
	ASSERT_TRUE(id3.has_value());

	auto id4 = book.add_limit(Side::ask, 99, 2000);

	ASSERT_TRUE(id4.has_value());

	Trade Expectedtrade1 {.bidSideOrder = id3->orderId, .askSideOrder = id4->orderId, .quantityTraded = 655, .tradedAtPrice = 105};
	Trade Expectedtrade2 {.bidSideOrder = id2->orderId, .askSideOrder = id4->orderId, .quantityTraded = 413, .tradedAtPrice = 102};
	Trade Expectedtrade3 {.bidSideOrder = id1->orderId, .askSideOrder = id4->orderId, .quantityTraded = 25, .tradedAtPrice = 100};


	ASSERT_FALSE(id4->trades.empty());
	ASSERT_EQ(id4->trades.size(), 3u);

	EXPECT_TRUE(id4->trades[0] == Expectedtrade1);
	EXPECT_TRUE(id4->trades[1] == Expectedtrade2);
	EXPECT_TRUE(id4->trades[2] == Expectedtrade3);

	EXPECT_EQ(book.total_quantity_at(Side::ask, 99), 907);
	EXPECT_EQ(id4->quantityLeftToTrade, 907);

	EXPECT_FALSE(book.best_bid().has_value());
}



TEST (OrderBook, TradeOrderTest) {

	OrderBook book;

	auto id1 = book.add_limit(Side::ask, 135, 12);
	auto id2 = book.add_limit(Side::ask, 135, 10);

	ASSERT_TRUE(id1.has_value());
	ASSERT_TRUE(id2.has_value());

	auto id3 = book.add_limit(Side::bid, 135, 8);

	ASSERT_TRUE(id3.has_value());

	Trade ExpectedTrade1 {.bidSideOrder = id3->orderId, .askSideOrder = id1->orderId, .quantityTraded = 8, .tradedAtPrice = 135};

	ASSERT_FALSE(id3->trades.empty());
	ASSERT_EQ(id3->trades.size(), 1u);

	EXPECT_TRUE(id3->trades[0] == ExpectedTrade1);

	EXPECT_EQ(book.order_count_at(Side::ask, 135), 2);
	EXPECT_EQ(book.total_quantity_at(Side::ask, 135), 14);

	auto id4 = book.add_limit(Side::bid, 135, 6);

	ASSERT_TRUE(id4.has_value());

	Trade ExpectedTrade2 {.bidSideOrder = id4->orderId, .askSideOrder = id1->orderId, .quantityTraded = 4, .tradedAtPrice = 135};
	Trade ExpectedTrade3 {.bidSideOrder = id4->orderId, .askSideOrder = id2->orderId, .quantityTraded = 2, .tradedAtPrice = 135};

	ASSERT_FALSE(id4->trades.empty());
	ASSERT_EQ(id4->trades.size(), 2u);


	EXPECT_TRUE(id4->trades[0] == ExpectedTrade2);
	EXPECT_TRUE(id4->trades[1] == ExpectedTrade3);

	EXPECT_EQ(book.total_quantity_at(Side::ask, 135), 8);

}



TEST (OrderBook, PartiallyFillsRestingOrder) {

	OrderBook book;

	auto id1 = book.add_limit(Side::ask, 101, 30);
	auto id2 = book.add_limit(Side::ask, 101, 20);

	ASSERT_TRUE(id1.has_value());
	ASSERT_TRUE(id2.has_value());

	auto id3 = book.add_limit(Side::bid, 105, 40);

	ASSERT_TRUE(id3.has_value());

	Trade ExpectedTrade1 {.bidSideOrder = id3->orderId, .askSideOrder = id1->orderId, .quantityTraded = 30, .tradedAtPrice = 101};
	Trade ExpectedTrade2 {.bidSideOrder = id3->orderId, .askSideOrder = id2->orderId, .quantityTraded = 10, .tradedAtPrice = 101};

	ASSERT_FALSE(id3->trades.empty());
	ASSERT_EQ(id3->trades.size(), 2u);

	EXPECT_TRUE(id3->trades[0] == ExpectedTrade1);
	EXPECT_TRUE(id3->trades[1] == ExpectedTrade2);

	EXPECT_EQ(book.best_ask(), 101);
	EXPECT_EQ(book.total_quantity_at(Side::ask, 101), 10);
	EXPECT_EQ(book.order_count_at(Side::ask, 101), 1);
	EXPECT_FALSE(book.best_bid().has_value());

}


TEST (OrderBook, PartiallyFillsRestingOrderAndCancel) {

	OrderBook book;

	auto id1 = book.add_limit(Side::ask, 101, 30);
	auto id2 = book.add_limit(Side::ask, 101, 20);

	ASSERT_TRUE(id1.has_value());
	ASSERT_TRUE(id2.has_value());

	auto id3 = book.add_limit(Side::bid, 105, 40);

	ASSERT_TRUE(id3.has_value());

	Trade ExpectedTrade1 {.bidSideOrder = id3->orderId, .askSideOrder = id1->orderId, .quantityTraded = 30, .tradedAtPrice = 101};
	Trade ExpectedTrade2 {.bidSideOrder = id3->orderId, .askSideOrder = id2->orderId, .quantityTraded = 10, .tradedAtPrice = 101};

	ASSERT_FALSE(id3->trades.empty());
	ASSERT_EQ(id3->trades.size(), 2u);

	EXPECT_TRUE(id3->trades[0] == ExpectedTrade1);
	EXPECT_TRUE(id3->trades[1] == ExpectedTrade2);

	EXPECT_EQ(book.best_ask(), 101);
	EXPECT_EQ(book.total_quantity_at(Side::ask, 101), 10);
	EXPECT_EQ(book.order_count_at(Side::ask, 101), 1);
	EXPECT_FALSE(book.best_bid().has_value());

	EXPECT_TRUE(book.cancel(id2->orderId));

	EXPECT_EQ(book.order_count_at(Side::ask, 101), std::nullopt);
	EXPECT_EQ(book.order_count_at(Side::bid, 105), std::nullopt);

	EXPECT_EQ(book.total_quantity_at(Side::ask, 101), std::nullopt);
	EXPECT_EQ(book.total_quantity_at(Side::bid, 105), std::nullopt);

	auto id4 = book.add_limit(Side::ask, 101, 50);

	ASSERT_TRUE(id4.has_value());

	EXPECT_EQ(book.total_quantity_at(Side::ask, 101), 50);


}