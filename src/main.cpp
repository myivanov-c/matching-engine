#include "../include/order_book.hpp"
#include <random>

int	main() {

	OrderBook book;
	int loopCounter = 10000000;

	std::random_device rd;
	std::mt19937 gen(rd());

	std::uniform_int_distribution<int> randomSide(1, 2);
    std::uniform_int_distribution<int> randomPrice(95, 105);
    std::uniform_int_distribution<int> randomQuantity(1, 20);
    std::uniform_int_distribution<int> randomCancel(1, 10);
	std::uniform_int_distribution<int> randomId(1, loopCounter);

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

	auto generateRandomID = [&] () {
		return randomId(gen);
	};

	
	for (int i = 0; i < loopCounter; ++i) {

		book.add_limit(generateRandomSide(), generateRandomPrice(), generateRandomQuantity());

		if (needCancel())
			book.cancel(generateRandomID());
	}

	return 0;
};