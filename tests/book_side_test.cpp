#include <gtest/gtest.h>
#include "order_book.hpp"

TEST(BookSide, BookSideClassGetBestLevelTestASK) {

	BookSide<Side::ask> AskSide;

	AskSide.createLevel(105);
	AskSide.createLevel(100);
	AskSide.createLevel(103);
	AskSide.createLevel(110);

	auto Best = AskSide.getBestLevel();
	ASSERT_NE(Best, nullptr);
	ASSERT_EQ(Best->price, 100);
};

TEST(BookSide, BookSideClassGetBestLevelTestBID) {

	BookSide<Side::bid> BidSide;

	BidSide.createLevel(105);
	BidSide.createLevel(100);
	BidSide.createLevel(103);
	BidSide.createLevel(110);

	auto Best = BidSide.getBestLevel();
	ASSERT_NE(Best, nullptr);
	ASSERT_EQ(Best->price, 110);
};


TEST(BookSide, BookSideClassRemoveBestLevelTestASK) {

	BookSide<Side::ask> AskSide;

	AskSide.createLevel(105);
	AskSide.createLevel(100);
	AskSide.createLevel(103);
	AskSide.createLevel(110);

	auto Best = AskSide.getBestLevel();
	ASSERT_NE(Best, nullptr);
	ASSERT_EQ(Best->price, 100);


	ASSERT_TRUE(AskSide.removeBestLevel());
	Best = AskSide.getBestLevel();
	ASSERT_NE(Best, nullptr);
	
	ASSERT_EQ(Best->price, 103);
};


TEST(BookSide, BookSideClassRemoveBestLevelTestBID) {

	BookSide<Side::bid> BidSide;

	BidSide.createLevel(105);
	BidSide.createLevel(100);
	BidSide.createLevel(103);
	BidSide.createLevel(110);

	auto Best = BidSide.getBestLevel();
	ASSERT_NE(Best, nullptr);
	ASSERT_EQ(Best->price, 110);



	ASSERT_TRUE(BidSide.removeBestLevel());
	Best = BidSide.getBestLevel();
	ASSERT_NE(Best, nullptr);
	
	ASSERT_EQ(Best->price, 105);
};

TEST(BookSide, BookSideClassRemoveAllLevelsASK) {

	BookSide<Side::ask> AskSide;

	AskSide.createLevel(105);
	AskSide.createLevel(100);
	AskSide.createLevel(103);
	AskSide.createLevel(110);

	auto Best = AskSide.getBestLevel();
	ASSERT_NE(Best, nullptr);
	ASSERT_EQ(Best->price, 100);


	ASSERT_TRUE(AskSide.removeBestLevel());

	Best = AskSide.getBestLevel();
	ASSERT_NE(Best, nullptr);
	ASSERT_EQ(Best->price, 103);


	ASSERT_TRUE(AskSide.removeBestLevel());

	Best = AskSide.getBestLevel();
	ASSERT_NE(Best, nullptr);
	ASSERT_EQ(Best->price, 105);


	ASSERT_TRUE(AskSide.removeBestLevel());

	Best = AskSide.getBestLevel();
	ASSERT_NE(Best, nullptr);
	ASSERT_EQ(Best->price, 110);


	ASSERT_TRUE(AskSide.removeBestLevel());
	ASSERT_EQ(AskSide.getBestLevel(), nullptr);
	ASSERT_FALSE(AskSide.removeBestLevel());
}


TEST(BookSide, BookSideClassRemoveAllLevelsBID) {

	BookSide<Side::bid> BidSide;

	BidSide.createLevel(105);
	BidSide.createLevel(100);
	BidSide.createLevel(103);
	BidSide.createLevel(110);

	auto Best = BidSide.getBestLevel();
	ASSERT_NE(Best, nullptr);
	ASSERT_EQ(Best->price, 110);


	ASSERT_TRUE(BidSide.removeBestLevel());

	Best = BidSide.getBestLevel();
	ASSERT_NE(Best, nullptr);
	ASSERT_EQ(Best->price, 105);


	ASSERT_TRUE(BidSide.removeBestLevel());

	Best = BidSide.getBestLevel();
	ASSERT_NE(Best, nullptr);
	ASSERT_EQ(Best->price, 103);


	ASSERT_TRUE(BidSide.removeBestLevel());

	Best = BidSide.getBestLevel();
	ASSERT_NE(Best, nullptr);
	ASSERT_EQ(Best->price, 100);

	ASSERT_TRUE(BidSide.removeBestLevel());
	ASSERT_EQ(BidSide.getBestLevel(), nullptr);
	ASSERT_FALSE(BidSide.removeBestLevel());
}




TEST (BookSide, BookSideClassRemoveLevelAtKnownLevelASK) {
	BookSide<Side::ask> AskSide;

	AskSide.createLevel(105);
 	AskSide.createLevel(100);
 	AskSide.createLevel(103);
 	AskSide.createLevel(110);

	EXPECT_EQ(AskSide.removeLevelAt(103), true);
}


TEST (BookSide, BookSideClassRemoveLevelAtKnownLevelBID) {
	BookSide<Side::bid> BidSide;

 	BidSide.createLevel(105);
 	BidSide.createLevel(100);
 	BidSide.createLevel(103);
 	BidSide.createLevel(110);

	EXPECT_EQ(BidSide.removeLevelAt(103), true);
}



TEST (BookSide, BookSideClassRemoveLevelAtUnknownLevelASK) {
	BookSide<Side::ask> AskSide;

	AskSide.createLevel(105);
	AskSide.createLevel(100);
	AskSide.createLevel(103);
	AskSide.createLevel(110);

	EXPECT_EQ(AskSide.removeLevelAt(193), false);
}


TEST (BookSide, BookSideClassRemoveLevelAtUnknownLevelBID) {
	BookSide<Side::bid> BidSide;

	BidSide.createLevel(105);
	BidSide.createLevel(100);
	BidSide.createLevel(103);
	BidSide.createLevel(110);

	EXPECT_EQ(BidSide.removeLevelAt(193), false);
}


TEST (BookSide, BookSideClassCreateSameLevelASK) {
	BookSide<Side::ask> AskSide;

	AskSide.createLevel(114);
	AskSide.createLevel(114);

	auto Best = AskSide.getBestLevel();
	ASSERT_NE(Best, nullptr);
	ASSERT_EQ(Best->price, 114);

	ASSERT_TRUE(AskSide.removeBestLevel());
	EXPECT_EQ(AskSide.getBestLevel(), nullptr);
}

TEST (BookSide, BookSideClassCreateSameLevelBID) {
	BookSide<Side::bid> BidSide;

	BidSide.createLevel(114);
	BidSide.createLevel(114);

	auto Best = BidSide.getBestLevel();
	ASSERT_NE(Best, nullptr);
	ASSERT_EQ(Best->price, 114);

	ASSERT_TRUE(BidSide.removeBestLevel());
	EXPECT_EQ(BidSide.getBestLevel(), nullptr);
}



TEST(BookSide, BookSideClassRemoveRandomAndCheckSideASK) {
	BookSide<Side::ask> AskSide;

	AskSide.createLevel(105);
 	AskSide.createLevel(100);
 	AskSide.createLevel(103);
 	AskSide.createLevel(110);

	EXPECT_EQ(AskSide.removeLevelAt(103), true);

	auto Best = AskSide.getBestLevel();
	ASSERT_NE(Best, nullptr);
	ASSERT_EQ(Best->price, 100);

	ASSERT_TRUE(AskSide.removeBestLevel());

	Best = AskSide.getBestLevel();
	ASSERT_NE(Best, nullptr);
	ASSERT_EQ(Best->price, 105);


	ASSERT_TRUE(AskSide.removeBestLevel());

	Best = AskSide.getBestLevel();
	ASSERT_NE(Best, nullptr);
	ASSERT_EQ(Best->price, 110);

	ASSERT_TRUE(AskSide.removeBestLevel());
	EXPECT_EQ(AskSide.getBestLevel(), nullptr);
}


TEST(BookSide, BookSideClassRemoveRandomAndCheckSideBID) {
	BookSide<Side::bid> BidSide;

	BidSide.createLevel(105);
 	BidSide.createLevel(100);
 	BidSide.createLevel(103);
 	BidSide.createLevel(110);

	EXPECT_EQ(BidSide.removeLevelAt(105), true);

	auto Best = BidSide.getBestLevel();
	ASSERT_NE(Best, nullptr);
	ASSERT_EQ(Best->price, 110);

	ASSERT_TRUE(BidSide.removeBestLevel());

	Best = BidSide.getBestLevel();
	ASSERT_NE(Best, nullptr);
	ASSERT_EQ(Best->price, 103);


	ASSERT_TRUE(BidSide.removeBestLevel());

	Best = BidSide.getBestLevel();
	ASSERT_NE(Best, nullptr);
	ASSERT_EQ(Best->price, 100);

	ASSERT_TRUE(BidSide.removeBestLevel());
	EXPECT_EQ(BidSide.getBestLevel(), nullptr);
}


TEST(BookSide, BookSideClassIteratorHealthCheckASK) {
	BookSide<Side::ask> AskSide;
	Order order {.orderId = 1, .price = 100, .quantity = 44, .side = Side::ask};

	auto PO = AskSide.createLevel(100);
	PO->orders.orders.push_back(order);

	auto listIT = PO->orders.orders.begin();

	AskSide.createLevel(90);
	AskSide.createLevel(110);
	AskSide.createLevel(95);
	AskSide.createLevel(115);
	AskSide.createLevel(93);

	ASSERT_TRUE(AskSide.removeLevelAt(95));

	ASSERT_EQ(listIT->orderId, 1);
	ASSERT_EQ(listIT->price, 100);
	ASSERT_EQ(listIT->quantity, 44);
	ASSERT_EQ(listIT->side, Side::ask);


	ASSERT_TRUE(AskSide.removeLevelAt(90));
	ASSERT_TRUE(AskSide.removeLevelAt(93));
	ASSERT_TRUE(AskSide.removeLevelAt(110));
	ASSERT_TRUE(AskSide.removeLevelAt(115));

	auto Best = AskSide.getBestLevel();
	ASSERT_NE(Best, nullptr);
	EXPECT_EQ(Best->price, 100);
}


TEST(BookSide, BookSideClassIteratorHealthCheckBID) {
	BookSide<Side::bid> BidSide;
	Order order {.orderId = 1, .price = 100, .quantity = 44, .side = Side::bid};

	auto PO = BidSide.createLevel(100);
	PO->orders.orders.push_back(order);

	auto listIT = PO->orders.orders.begin();

	BidSide.createLevel(90);
	BidSide.createLevel(110);
	BidSide.createLevel(95);
	BidSide.createLevel(115);
	BidSide.createLevel(93);

	ASSERT_TRUE(BidSide.removeLevelAt(95));

	ASSERT_EQ(listIT->orderId, 1);
	ASSERT_EQ(listIT->price, 100);
	ASSERT_EQ(listIT->quantity, 44);
	ASSERT_EQ(listIT->side, Side::bid);


	ASSERT_TRUE(BidSide.removeLevelAt(90));
	ASSERT_TRUE(BidSide.removeLevelAt(93));
	ASSERT_TRUE(BidSide.removeLevelAt(110));
	ASSERT_TRUE(BidSide.removeLevelAt(115));

	auto Best = BidSide.getBestLevel();
	ASSERT_NE(Best, nullptr);
	EXPECT_EQ(Best->price, 100);
}