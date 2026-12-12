#include "../include/order_book.hpp"
#include <random>
#include <print>


std::vector<Trade> tradeOnModel(std::vector<Order> &OrderBookModel , Order &order) {
	std::vector<Trade> tradesPerformed;
	Order latestOrder = order;

	if (OrderBookModel.size() < 1) {
		OrderBookModel.push_back(latestOrder);
		return tradesPerformed;
	}
	
	while (latestOrder.quantity > 0) {
		Side sideWanted = (latestOrder.side == Side::bid) ? Side::ask : Side::bid;

		size_t	bestMatchingOrderIndex;
		bool	firstMatchFound {false};

			// find the initialBestOrder in the vector
		for (size_t initialBestIndex{0}; initialBestIndex < OrderBookModel.size(); ++initialBestIndex) {
			if (OrderBookModel[initialBestIndex].side == sideWanted) {
				if (sideWanted == Side::bid && OrderBookModel[initialBestIndex].price >= latestOrder.price && OrderBookModel[initialBestIndex].quantity > 0) {
					bestMatchingOrderIndex = initialBestIndex;
					firstMatchFound = true;
					break ;
				}
				else if (sideWanted == Side::ask && OrderBookModel[initialBestIndex].price <= latestOrder.price && OrderBookModel[initialBestIndex].quantity > 0) {
					bestMatchingOrderIndex = initialBestIndex;
					firstMatchFound = true;
					break ;
				}
			}
		}

		if (!firstMatchFound) {
			OrderBookModel.push_back(latestOrder);
			return tradesPerformed;
		}
			//find the bestMatchingOrder in the whole vector
		for (size_t j{0}; j < OrderBookModel.size(); ++j) {
			if (OrderBookModel[j].side == sideWanted) {
				if (sideWanted == Side::bid) {
					if (OrderBookModel[j].price > OrderBookModel[bestMatchingOrderIndex].price && OrderBookModel[j].price >= latestOrder.price && OrderBookModel[j].quantity > 0)
						bestMatchingOrderIndex = j;
					}
				else {
					if (OrderBookModel[j].price < OrderBookModel[bestMatchingOrderIndex].price && OrderBookModel[j].price <= latestOrder.price && OrderBookModel[j].quantity > 0)
						bestMatchingOrderIndex = j;
				}
			}
		}
			
		Trade trade;
		Order &bestMatchingOrder {OrderBookModel[bestMatchingOrderIndex]};

		trade.quantityTraded = std::min(latestOrder.quantity, bestMatchingOrder.quantity);
		latestOrder.quantity -= trade.quantityTraded;
		bestMatchingOrder.quantity -= trade.quantityTraded;

		if (latestOrder.side == Side::bid) {
			trade.bidSideOrder = latestOrder.orderId;
			trade.askSideOrder = bestMatchingOrder.orderId;
		}
		else {
			trade.askSideOrder = latestOrder.orderId;
			trade.bidSideOrder = bestMatchingOrder.orderId;
		}

		trade.tradedAtPrice = bestMatchingOrder.price;
		tradesPerformed.push_back(trade);

		if (bestMatchingOrder.quantity <= 0)
			OrderBookModel.erase(find(OrderBookModel.begin(), OrderBookModel.end(), bestMatchingOrder));

		if (latestOrder.quantity <= 0)
			break;
	}
	if (latestOrder.quantity <= 0)
		return tradesPerformed;

	OrderBookModel.push_back(latestOrder);
	return tradesPerformed;
}

bool	compareAndPrintTrades(const std::vector<Trade> &modelTrades, const std::vector<Trade> &realTrades) {

	if (modelTrades.size() != realTrades.size())
	{
		std::cout << "ERROR\n";
		std::cout << "Size of modelTrades: " << modelTrades.size() << std::endl;
		for (size_t i{0}; i < modelTrades.size(); ++i) 
		{
			std::cout << "modelTrade[" << i <<  "\n";
			std::cout << "BidSideOrderId: " << modelTrades[i].bidSideOrder << "\n";
			std::cout << "AskSideOrderId: " << modelTrades[i].askSideOrder  << "\n";
			std::cout << "QuantityTraded: " << modelTrades[i].quantityTraded << "\n";
			std::cout << "TradedAtPrice: " << modelTrades[i].tradedAtPrice << "\n";
		}
		std::cout << "Size of realTrades: " << realTrades.size() << std::endl;
		return false;
	}

	for (size_t i {0}; i < modelTrades.size(); ++i)
	{
		if (!(modelTrades[i] == realTrades[i])) {
					std::cout << "NOT EQUAL\n";
			std::cout << "modelTrade[" << i << "]          |            realTrade[" << i << "]\n";
			std::cout << "BidSideOrderId: " << modelTrades[i].bidSideOrder << "       |            BidSideOrderId: " << realTrades[i].bidSideOrder << "\n";
			std::cout << "AskSideOrderId: " << modelTrades[i].askSideOrder << "       |            AskSideOrderId: " << realTrades[i].askSideOrder << "\n";
			std::cout << "QuantityTraded: " << modelTrades[i].quantityTraded << "       |            QuantityTraded: " << realTrades[i].quantityTraded << "\n";
			std::cout << "TradedAtPrice: " << modelTrades[i].tradedAtPrice << "       |            TradedAtPrice: " << realTrades[i].tradedAtPrice << "\n";
			return false;
		}
	}
	return true;

};

bool	cancelFromBookModel(std::vector<Order> &OrderBookModel, OrderId randomId) {

	bool	found {false};

	size_t orderIndex{0};

	if (OrderBookModel.size() < 1)
		return false;

	for (; orderIndex < OrderBookModel.size(); ++orderIndex) {
		if (OrderBookModel[orderIndex].orderId == randomId) { 
			found = true;
			break;
		}
	}
	if (!found)
		return false;

	OrderBookModel.erase(OrderBookModel.begin() + orderIndex);
	return true;
}

int	main() {

	OrderBook book;
	int loopCounter = 10000;

	unsigned int seed {42};
	std::mt19937 gen(seed);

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

	std::vector<Order> OrderBookModel;

	int	cancelTrueCounter{0};
	int	cancelFalseCounter{0};

	for (int i{0}; i < loopCounter; ++i) {

		Side		side {generateRandomSide()};
		Price		price {generateRandomPrice()};
		Quantity	quantity {generateRandomQuantity()};
		OrderId		randomId {generateRandomID()};

		Order order {.orderId = i+1, .price = price, .quantity = quantity, .side = side};

		std::vector<Trade>	modelTrades = tradeOnModel(OrderBookModel, order);
		auto 				realTrades = book.add_limit(side, price, quantity);

		if (!compareAndPrintTrades(modelTrades, realTrades->trades))
			break;

		if (needCancel()) {
			bool realCancelResult = book.cancel(randomId);
			bool modelCancelResult = cancelFromBookModel(OrderBookModel, randomId);

			if (realCancelResult)
				++cancelTrueCounter;
			else
				--cancelFalseCounter;

			if (realCancelResult != modelCancelResult)
			{
				std::cout << "ERROR: cancel results differ\n";
				break;
			}
		}
	}
	std::cout << "CancelTrueCounter: " << cancelTrueCounter << std::endl;
	std::cout << "CancelFalseCounter: " << cancelFalseCounter << std::endl;
	std::cout << "ALL MATCH\n";

	return 0;

};