#include "../include/order_book.hpp"

int	main() {

	OrderBook book;

	auto id1 = book.add_limit(Side::bid, 100, 25);
	auto id2 = book.add_limit(Side::bid, 100, 413);
	auto id3 = book.add_limit(Side::bid, 100, 655);

	auto totalQuantity = book.total_quantity_at(Side::bid, 100);

	std::cout << "IN MAIN: TotalQuantity is: " << *totalQuantity << std::endl;

	book.cancel(id2->orderId);

	totalQuantity = book.total_quantity_at(Side::bid, 100);
	std::cout << "IN MAIN AFTER CANCEL: TotalQuantity is: " << *totalQuantity << std::endl;

	return 0;
};