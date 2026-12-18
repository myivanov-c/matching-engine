#include "../include/order_book.hpp"
#include "../tests/reference_model_book.hpp"
#include <random>

int	main() {

	OrderBook book;
	ModelBook model_book;


	int loopCounter = 10000;
	int	minimumPrice = 95;
	int maximumPrice = 105;

	unsigned int seed {132};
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
	bool	allMatch{true};

	for (int i{0}; i < loopCounter; ++i) {

		std::uniform_int_distribution<int> randomId(1, i + 1);
		OrderId		idToCancel = randomId(gen);
		Side		side {generateRandomSide()};
		Price		price {generateRandomPrice()};
		Quantity	quantity {generateRandomQuantity()};
		Order		order {.orderId = i+1, .price = price, .quantity = quantity, .side = side};
		std::vector<Trade>	modelTrades = model_book.tradeOnModel(order);
		auto 				realTrades = book.add_limit(side, price, quantity);

		if (!model_book.compareAndPrintTrades(modelTrades, realTrades->trades)) {
			allMatch = false;
			break;
		}

		if (needCancel()) {
			bool realCancelResult = book.cancel(idToCancel);
			bool modelCancelResult = model_book.cancelFromBookModel(idToCancel);

			if (realCancelResult)
				++cancelTrueCounter;
			else
				++cancelFalseCounter;

			if (realCancelResult != modelCancelResult) {
				std::cout << "ERROR: cancel results differ\n";
				allMatch = false;
				break;
			}
		}

		if (!model_book.checkOrderBookState(book, minimumPrice, maximumPrice))
			break;
	}
	std::cout << "CancelTrueCounter: " << cancelTrueCounter << std::endl;
	std::cout << "CancelFalseCounter: " << cancelFalseCounter << std::endl;
	if (allMatch)
		std::cout << "ALL MATCH!\n";
	return 0;

};