#include "../include/order_book.hpp"
#include "../tests/reference_model_book.hpp"
#include <gtest/gtest.h>
#include <random>

void	run_fuzz(unsigned int seed, int numberOfOperations, int minimumPrice, int maximumPrice, int MinLevelRequired) {

	OrderBook book;
	ModelBook model_book;

	int loopCounter = numberOfOperations;

	std::mt19937 gen(seed);

	std::uniform_int_distribution<int> randomSide(1, 2);
    std::uniform_int_distribution<int> randomPrice(minimumPrice, maximumPrice);
    std::uniform_int_distribution<int> randomQuantity(1, 20);
    std::uniform_int_distribution<int> randomCancel(1, 10);

	auto generateRandomSide = [&] () -> Side {
		return ((randomSide(gen) == 1) ? Side::bid : Side::ask);
	};

	auto generateRandomPrice = [&] () {
		return randomPrice(gen);
	}; 

	auto generateRandomQuantity = [&] () {
		return randomQuantity(gen);
	};

	auto	needCancel = [&] () {
		return randomCancel(gen) == 8;
	};

	int	cancelTrueCounter{0};
	int	cancelFalseCounter{0};
	int	maxLevels{0};
	int	levels{0};

	for (int i{0}; i < loopCounter; ++i) {

		std::uniform_int_distribution<int> randomId(1, i + 1);
		OrderId		idToCancel = randomId(gen);
		Side		side {generateRandomSide()};
		Price		price {generateRandomPrice()};
		Quantity	quantity {generateRandomQuantity()};
		Order		order {.orderId = i+1, .price = price, .quantity = quantity, .side = side};
		std::vector<Trade>	modelTrades = model_book.tradeOnModel(order);
		auto 				realTrades = book.add_limit(side, price, quantity);
		ASSERT_TRUE(realTrades.has_value());

		ASSERT_TRUE(model_book.compareAndPrintTrades(modelTrades, realTrades->trades));

		if (needCancel()) {
			bool realCancelResult = book.cancel(idToCancel);
			bool modelCancelResult = model_book.cancelFromBookModel(idToCancel);

			if (realCancelResult)
				++cancelTrueCounter;
			else
				++cancelFalseCounter;
			
			ASSERT_EQ(realCancelResult, modelCancelResult) << "cancel diverge, id=" << idToCancel;
		}
		if (i % 50 == 0) {
			ASSERT_TRUE(model_book.checkOrderBookState(book, minimumPrice, maximumPrice));
			levels = model_book.countLevels(book, minimumPrice, maximumPrice);
			if (levels > maxLevels)
				maxLevels = levels;
		}
	}
	levels = model_book.countLevels(book, minimumPrice, maximumPrice);
	if (levels > maxLevels)
		maxLevels = levels;
	std::cout << "MAX LEVELS: " << maxLevels << std::endl;
	std::cout << "CancelTrue: " << cancelTrueCounter << std::endl;
	std::cout << "CancelFalse: " << cancelFalseCounter << std::endl;

	ASSERT_GT(maxLevels, MinLevelRequired);
};

TEST(Fuzz, MatchesReferenceModel) {
    for (unsigned int seed = 0; seed < 10; ++seed) {
        SCOPED_TRACE(seed); 
        ASSERT_NO_FATAL_FAILURE(run_fuzz(seed, 2000, 95, 105, 8));
    }
}

TEST(Fuzz, MatchesReferenceModelBigger) {
    for (unsigned int seed = 0; seed < 10; ++seed) {
        SCOPED_TRACE(seed); 
        ASSERT_NO_FATAL_FAILURE(run_fuzz(seed, 4000, 205, 810, 150));
    }
}