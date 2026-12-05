#include <iostream>
#include <list>
#include <map>
#include <cstdint>
#include <functional>
#include <optional>
#include <cassert>

enum class Side {
	bid, // buy
	ask, // sell
};

struct Order {
	std::int64_t		orderId;
	std::int64_t		price;
	int					quantity;
	Side				side;
};

struct PriceLevel {
	std::list<Order>	orders;
};

struct CompareDescending {
	bool operator() (std::int64_t a, std::int64_t b) const {return a > b;}
};


class OrderBook {
	std::unordered_map<int64_t, std::list<Order>::iterator>	IDs;
	std::map<std::int64_t, PriceLevel, CompareDescending>	BidSide;
	std::map<std::int64_t, PriceLevel>						AskSide;

	bool	cancel(const std::int64_t id) {

		auto IDit { IDs.find(id) };

		if (IDit == IDs.end())
			return false;

		auto deleteFromSide = [IDit] (auto &bookSide) {

			auto atPriceLevel { bookSide.find(IDit->second->price) }; 

			assert(atPriceLevel != bookSide.end()); // Usamos assert aqui porque esta condição, lógicamente nunca será falsa. Se for, por algum motivo, o programa para e printa um erro.

			// Só atPriceLevel porque atPriceLevel já é um iterador de bookSide.
			//contentor que precisammos     // iterador a apagar
			atPriceLevel->second.orders.erase(IDit->second);

			if (atPriceLevel->second.orders.empty())
				bookSide.erase(atPriceLevel); // erase key :
		};

		if (IDit->second->side == Side::bid)
			deleteFromSide(BidSide);
		else
			deleteFromSide(AskSide);
		
		IDs.erase(id);

		return true;
		
	};
};

int	main(){

	std::cout << "yo\n";
	return 0;
};

