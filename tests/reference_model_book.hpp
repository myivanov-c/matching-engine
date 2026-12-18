#ifndef REFERENCE_MODEL_BOOK_HPP
# define REFERENCE_MODEL_BOOK_HPP

#include "../include/order_book.hpp"
#include <random>

class	ModelBook {
	public:
		std::vector<Trade> tradeOnModel(Order &order) {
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
					OrderBookModel.erase(OrderBookModel.begin() + bestMatchingOrderIndex);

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

		bool	cancelFromBookModel(OrderId randomId) {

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

		template<typename BookSide>
		std::optional<Quantity>	model_total_quantity_at(BookSide side, Price price) {

			Quantity total_quantity{0};

			for (size_t i{0}; i < OrderBookModel.size(); ++i) {
				if (OrderBookModel[i].side == side && OrderBookModel[i].price == price)
					total_quantity += OrderBookModel[i].quantity;
			}

			if (total_quantity == 0)
				return std::nullopt;

			return total_quantity;
		}

		template<typename BookSide>
		std::optional<std::size_t>	model_order_count_at(BookSide side, Price price) {

			Quantity total_orders{0};

			for (size_t i{0}; i < OrderBookModel.size(); ++i) {
				if (OrderBookModel[i].side == side && OrderBookModel[i].price == price)
					++total_orders;
			}

			if (total_orders == 0)
				return std::nullopt;

			return total_orders;
		}

		std::optional<Price>	model_best_bid()
		{
			Price bestBid{0};

			for (size_t i{0}; i < OrderBookModel.size(); ++i) {
				
				if (OrderBookModel[i].side == Side::bid) {
					if (OrderBookModel[i].price > bestBid)
						bestBid = OrderBookModel[i].price;
				}
			}

			if (bestBid == 0)
				return std::nullopt;

			return bestBid;
		}

		std::optional<Price>	model_best_ask()
		{
			Price bestAsk = std::numeric_limits<Price>::max();
			bool foundBestPrice {false};

			for (size_t i{0}; i < OrderBookModel.size(); ++i) {
				
				if (OrderBookModel[i].side == Side::ask) {
					if (OrderBookModel[i].price < bestAsk) {
						bestAsk = OrderBookModel[i].price;
						foundBestPrice = true;
					}
				}
			}
			if (!foundBestPrice)
				return std::nullopt;

			return bestAsk;
		}

		int	countLevels(const OrderBook &book, int min, int max) {
			int counter{0};

			for (Side side : {Side::bid, Side::ask}) {
				for (Price price = min; price <= max; ++price) {
					if (book.order_count_at(side, price).has_value())
						++counter;
				}
			}
			return counter;
		}

		bool checkOrderBookState(const OrderBook &book,  int minimumPrice, int maximumPrice) {
			for (Side side : {Side::bid, Side::ask}) {
				for (Price price = minimumPrice; price <= maximumPrice; ++price) {
					if (book.order_count_at(side, price) != model_order_count_at(side, price)) {
						std::cout << "ERROR: order_count differ\n";
						std::cout << "Side: " << (side == Side::bid ? "BID" : "ASK") << '\n';
						std::cout << "Price: " << price << '\n';
						std::cout << "Real: " << book.order_count_at(side, price).value_or(0) << '\n';
						std::cout << "Model: " << model_order_count_at(side, price).value_or(0) << '\n';
						return false;
					}

					if (book.total_quantity_at(side, price) != model_total_quantity_at(side, price)) {
						std::cout << "ERROR: total_quantity differ\n";
						std::cout << "Side: " << (side == Side::bid ? "BID" : "ASK") << '\n';
						std::cout << "Price: " << price << '\n';
						std::cout << "Real: " << book.total_quantity_at(side, price).value_or(0) << '\n';
						std::cout << "Model: " << model_total_quantity_at(side, price).value_or(0) << '\n';
						return false;
					}
				}
			}
			if (book.best_bid() != model_best_bid()) {
				std::cout << "ERROR: best_bid differ\n";
				return false;
			}
			if (book.best_ask() != model_best_ask()) {
				std::cout << "ERROR: best_ask differ\n";
				return false;
			}
			return true;
		}
	private:
		std::vector<Order> OrderBookModel;
};

#endif