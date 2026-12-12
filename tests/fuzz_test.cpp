#include "../include/order_book.hpp"
#include "../tests/reference_model_book.hpp"
#include <gtest/gtest.h>
#include <random>

void	run_fuzz(unsigned int seed, int numberOfOperations) {

	OrderBook book;
	ModelBook model_book;

	int loopCounter = numberOfOperations;

	std::mt19937 gen(seed);

	std::uniform_int_distribution<int> randomSide(1, 2);
    std::uniform_int_distribution<int> randomPrice(95, 105);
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

	for (int i{0}; i < loopCounter; ++i) {

		std::uniform_int_distribution<int> randomId(1, i + 1);
		OrderId		idToCancel = randomId(gen);
		Side		side {generateRandomSide()};
		Price		price {generateRandomPrice()};
		Quantity	quantity {generateRandomQuantity()};
		Order		order {.orderId = i+1, .price = price, .quantity = quantity, .side = side};
		std::vector<Trade>	modelTrades = model_book.tradeOnModel(order);
		auto 				realTrades = book.add_limit(side, price, quantity);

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
		ASSERT_TRUE(model_book.checkOrderBookState(book));
	}
	std::cout << "CancelTrueCounter: " << cancelTrueCounter << std::endl;
	std::cout << "CancelFalseCounter: " << cancelFalseCounter << std::endl;
};

TEST(Fuzz, MatchesReferenceModel) {
    for (unsigned int seed = 0; seed < 10; ++seed) {
        SCOPED_TRACE(seed); 
        ASSERT_NO_FATAL_FAILURE(run_fuzz(seed, 2000));
    }
}