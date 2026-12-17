#ifndef ORDER_BOOK_HPP
# define ORDER_BOOK_HPP

# include <iostream>
# include <list>
# include <map>
# include <functional>
# include <optional>
# include <cassert>
# include <iterator>
# include <vector>
# include <cstdint>
# include <algorithm>
# include <unordered_map>

using OrderId = std::int64_t;
using Price = std::int64_t;
using Quantity = std::int64_t;

enum class Side {
	bid, // buy
	ask, // sell
};

struct Order {
	OrderId		orderId;
	Price		price;
	Quantity	quantity;
	Side		side;

	bool operator==(const Order &obj) const {
		return (this->orderId == obj.orderId && this->price == obj.price
				&& this->quantity == obj.quantity && this->side == obj.side);
	}

};

struct OrdersList {
	std::list<Order>	orders;
	Quantity			totalQuantity{0};
};

struct CompareDescending {
	bool operator() (std::int64_t a, std::int64_t b) const {return a > b;}
};

struct Trade {

	OrderId		bidSideOrder;
	OrderId		askSideOrder;
	Quantity	quantityTraded;
	Price		tradedAtPrice;

	bool operator==(const Trade &obj) const {
		return (this->bidSideOrder == obj.bidSideOrder && this->askSideOrder == obj.askSideOrder
				&& this->quantityTraded == obj.quantityTraded && this->tradedAtPrice == obj.tradedAtPrice);
	}
};

struct addLimitLog {
	OrderId				orderId;
	Quantity			quantityLeftToTrade;
	std::vector<Trade>	trades; // Como não é preciso meter trades nos seus lugares "corretos". Usamos vector em vez de list.
};



struct PriceAndOrders {
	Price 		price;
	OrdersList	orders;
};

template<Side side>
class BookSide {
	public:
		PriceAndOrders*	createLevel(Price price) {
			auto foundPriceIT = findLevelInBookSide(price);

			if (foundPriceIT != book_side.end() && foundPriceIT->price == price)
				return &(*foundPriceIT);

			auto inserted = book_side.emplace(foundPriceIT, PriceAndOrders {price, {}});
			return &(*inserted);
		};

		PriceAndOrders*		getBestLevel() {			
			return (book_side.empty() ? nullptr : &book_side.back());
		};

		const PriceAndOrders* getBestLevel() const {
			return book_side.empty() ? nullptr : &book_side.back();
		}

		PriceAndOrders*		getLevelAt(Price price) {
			auto foundPriceIT = findLevelInBookSide(price);

			if (book_side.empty() || foundPriceIT == book_side.end() || foundPriceIT->price != price)
				return nullptr;

			return &(*foundPriceIT);
		}

		const PriceAndOrders*		getLevelAt(Price price) const {
			auto foundPriceIT = findLevelInBookSide(price);

			if (book_side.empty() || foundPriceIT == book_side.end() || foundPriceIT->price != price)
				return nullptr;

			return &(*foundPriceIT);
		}

		bool			removeBestLevel() {
			return (book_side.empty() ? false : (book_side.pop_back(), true));
		};

		bool			removeLevelAt(Price price) {
			auto foundPriceIT = findLevelInBookSide(price);

			if (foundPriceIT != book_side.end() && foundPriceIT->price == price) {
				book_side.erase(foundPriceIT);
				return true;
			}
			return false;
		};

		bool empty() const {
    		return book_side.empty();
		}

	private:
		std::vector<PriceAndOrders>		book_side;

		std::vector<PriceAndOrders>::iterator	findLevelInBookSide(Price price) {
			std::vector<PriceAndOrders>::iterator priceIt;
			if constexpr (side == Side::ask)
				priceIt = std::lower_bound(book_side.begin(), book_side.end(), price, [](const PriceAndOrders& levels, Price price){return levels.price > price;});
			else
				priceIt = std::lower_bound(book_side.begin(), book_side.end(), price, [](const PriceAndOrders& levels, Price price){return levels.price < price;});

			return priceIt;
		};

		std::vector<PriceAndOrders>::const_iterator	findLevelInBookSide(Price price) const {
			std::vector<PriceAndOrders>::const_iterator priceIt;
			if constexpr (side == Side::ask)
				priceIt = std::lower_bound(book_side.begin(), book_side.end(), price, [](const PriceAndOrders& levels, Price price){return levels.price > price;});
			else
				priceIt = std::lower_bound(book_side.begin(), book_side.end(), price, [](const PriceAndOrders& levels, Price price){return levels.price < price;});

			return priceIt;
		};
};

class OrderBook {
	public:
		bool	cancel(const OrderId id) {
			auto IDit { IDs.find(id) };
			if (IDit == IDs.end())
				return false;

			auto deleteFromSide = [IDit] (auto &bookSide) {
				auto atPriceLevel { bookSide.getLevelAt(IDit->second->price) }; 
				assert(atPriceLevel != nullptr); // Usamos assert aqui porque esta condição, lógicamente nunca será falsa. Se for, por algum motivo, o programa para e printa um erro.

				atPriceLevel->orders.totalQuantity -= IDit->second->quantity;
				atPriceLevel->orders.orders.erase(IDit->second);

				if (atPriceLevel->orders.orders.empty())
					bookSide.removeLevelAt(atPriceLevel->price); // erase key : value
			};

			(IDit->second->side == Side::bid) ? deleteFromSide(BidSide) : deleteFromSide(AskSide);
			IDs.erase(id);
			return true;
		}

		std::optional<addLimitLog>	add_limit(Side side, Price price, Quantity quantity) {

			if (price <= 0 || quantity <= 0 || (side != Side::bid && side != Side::ask))
				return std::nullopt;

			Order order {.orderId = ++nextId, .price = price, .quantity = quantity, .side = side};
			addLimitLog log;
			log.orderId = order.orderId;
					
			auto addLimitAt = [price, &order] (auto &bookSide) {
				
				auto *level = bookSide.createLevel(price);
				level->orders.totalQuantity += order.quantity;
				level->orders.orders.push_back(order);
				return std::prev(level->orders.orders.end());
			};

			if (side == Side::bid)
				tradeAgainst(log, order, side, AskSide); //Trade the bid order against the ask side of the book
			else
				tradeAgainst(log, order, side, BidSide);

			log.quantityLeftToTrade = order.quantity;

			if (log.quantityLeftToTrade > 0)
				IDs[order.orderId] = ((side == Side::bid) ? addLimitAt(BidSide) : addLimitAt(AskSide));

			if (best_ask().has_value() && best_bid().has_value())
				assert(best_bid() < best_ask());
			
			return log;
		}

		std::optional<Price> best_bid() const {

			auto best = BidSide.getBestLevel();
			if (!best)
				return std::nullopt;

			return best->price;
		}

		std::optional<Price> best_ask() const {

			auto best = AskSide.getBestLevel();
			if (!best)
				return std::nullopt;

			return best->price;
		}

		std::optional<std::size_t> order_count_at(Side side, Price price) const {

			auto countAtSide = [price] (const auto &bookSide) -> std::optional<std::size_t> {
				auto level {bookSide.getLevelAt(price)};
				if (!level)
					return std::nullopt;
				
				return level->orders.orders.size();
			};
			return ((side == Side::bid) ? countAtSide(BidSide) : countAtSide(AskSide));
		}

		std::optional<Quantity>	total_quantity_at(Side side, Price price) const {

			auto totalQuantityAtSide = [price] (const auto &bookSide) -> std::optional<Quantity> {

				auto level {bookSide.getLevelAt(price)};
				if (!level)
					return std::nullopt;

				return level->orders.totalQuantity;
			};
			return ((side == Side::bid) ? totalQuantityAtSide(BidSide) : totalQuantityAtSide(AskSide));
		}
	
	private:
		std::unordered_map<OrderId, std::list<Order>::iterator>	IDs;
		OrderId													nextId {0};
		BookSide<Side::bid>										BidSide;
		BookSide<Side::ask>										AskSide;

		template <typename SideT>
		void tradeAgainst(addLimitLog &log, Order &order, Side side, SideT &bookSide)
		{
			while (order.quantity > 0 && !bookSide.empty()) {
				auto bestPriceLevel = bookSide.getBestLevel();
				if (!bestPriceLevel)
					return ;

				bool compareBasedOnSide {(side == Side::bid) ? (bestPriceLevel->price <= order.price) : (bestPriceLevel->price >= order.price)};

				if (compareBasedOnSide) {
					Trade		trade;
					auto &bestOffer = bestPriceLevel->orders.orders.front();

					trade.quantityTraded = std::min(bestOffer.quantity, order.quantity);
					bestOffer.quantity -= trade.quantityTraded;

					bestPriceLevel->orders.totalQuantity -= trade.quantityTraded;
					order.quantity -= trade.quantityTraded;

					if (side == Side::bid) {
						trade.askSideOrder = bestOffer.orderId;
						trade.bidSideOrder = order.orderId;
					}
					else {
						trade.askSideOrder = order.orderId;
						trade.bidSideOrder = bestOffer.orderId;
					}
					trade.tradedAtPrice = bestOffer.price;
					log.trades.push_back(trade);

					if (bestOffer.quantity == 0) {
						remove_front_order(bookSide, bestOffer.orderId, bestPriceLevel);
					}
				}
				else {
					break ;
				}
			}
		}

		template<typename SideT>
		void	remove_front_order(SideT &bookSide, OrderId bestOfferId, PriceAndOrders *level) {
			
			auto &orderList = level->orders.orders;
			orderList.erase(orderList.begin());

			if (orderList.empty())
				bookSide.removeBestLevel();

			IDs.erase(bestOfferId);
		}
};

#endif