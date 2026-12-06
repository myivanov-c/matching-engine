#ifndef ORDER_BOOK_HPP
# define ORDER_BOOK_HPP

# include <iostream>
# include <list>
# include <map>
# include <cstdint>
# include <functional>
# include <optional>
# include <cassert>
# include <iterator>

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
};

struct OrdersList {
	std::list<Order>	orders;
	Quantity			totalQuantity{0};
};

struct CompareDescending {
	bool operator() (std::int64_t a, std::int64_t b) const {return a > b;}
};


class OrderBook {
	public:
		bool	cancel(const OrderId id) {

			auto IDit { IDs.find(id) };

			if (IDit == IDs.end())
				return false;

			auto deleteFromSide = [IDit] (auto &bookSide) {
				auto atPriceLevel { bookSide.find(IDit->second->price) }; 

				assert(atPriceLevel != bookSide.end()); // Usamos assert aqui porque esta condição, lógicamente nunca será falsa. Se for, por algum motivo, o programa para e printa um erro.

				atPriceLevel->second.totalQuantity -= IDit->second->quantity; 
				atPriceLevel->second.orders.erase(IDit->second);

				if (atPriceLevel->second.orders.empty())
					bookSide.erase(atPriceLevel); // erase key : value
			};

			if (IDit->second->side == Side::bid)
				deleteFromSide(BidSide);
			else
				deleteFromSide(AskSide);
			
			IDs.erase(id);
			return true;
		};

		std::optional<OrderId>	add_limit(Side side, Price price, Quantity quantity) {

			if (price <= 0 || quantity <= 0 || (side != Side::bid && side != Side::ask))
				return std::nullopt;

			Order order {.orderId = ++nextId, .price = price, .quantity = quantity, .side = side};
			
			auto addLimitAt = [price, &order] (auto &bookSide) {
				
				auto &level {bookSide[price]};
				level.totalQuantity += order.quantity; // Nova variável total quantity. 
				level.orders.push_back(order);
				auto it = std::prev(level.orders.end());
				return it;
			};

			if (side == Side::bid)
				IDs[order.orderId] = addLimitAt(BidSide);
			else
				IDs[order.orderId] = addLimitAt(AskSide);
			
			return order.orderId;
		}

		std::optional<Price> best_bid() const {

			if (BidSide.empty())
				return std::nullopt;

			return BidSide.begin()->first;
		}

		std::optional<Price> best_ask() const {

			if (AskSide.empty())
				return std::nullopt;

			return AskSide.begin()->first;
		}

		std::optional<std::size_t> order_count_at(Side side, Price price) const {

			auto countAtSide = [price] (auto &bookSide) -> std::optional<std::size_t> {

				auto it = bookSide.find(price);
				if (it == bookSide.end())
					return std::nullopt;

				return it->second.orders.size();
			};

			if (side == Side::bid)
				return countAtSide(BidSide);
			else
				return countAtSide(AskSide);
		}

		std::optional<Quantity>	total_quantity_at(Side side, Price price) const {

			auto totalQuantityAtSide = [price] (auto &bookSide) -> std::optional<Quantity> {

				auto it = bookSide.find(price);
				if (it == bookSide.end())
					return std::nullopt;

				return it->second.totalQuantity;
			};

			if (side == Side::bid)
				return totalQuantityAtSide(BidSide);
			else
				return totalQuantityAtSide(AskSide);

		}
	
	private:
		std::unordered_map<OrderId, std::list<Order>::iterator>	IDs;
		std::map<Price, OrdersList, CompareDescending>			BidSide;
		std::map<Price, OrdersList>								AskSide;
		std::int64_t											nextId {0};
};

#endif