#include <benchmark/benchmark.h>
#include <order_book.hpp>

static void BM_addAndCancel(benchmark::State& state) {

	OrderBook book;

	for (auto _ : state) {
		auto res = book.add_limit(Side::bid, 100, 15);
		if (res){
			auto cancelRes = book.cancel(res->orderId);
			benchmark::DoNotOptimize(cancelRes);
		}
		benchmark::DoNotOptimize(res);
	}
}

BENCHMARK(BM_addAndCancel);

static void BM_matchAndConsumeFully(benchmark::State& state) {

	OrderBook book;

	
	for (auto _ : state) {
		auto res1 = book.add_limit(Side::ask, 100, 20);
		auto res2 = book.add_limit(Side::bid, 100, 20);
		benchmark::DoNotOptimize(res1);
		benchmark::DoNotOptimize(res2);
	}

	if (book.best_ask())
		state.SkipWithError("Book is not empty at side ASK");
	
	if (book.best_bid())
		state.SkipWithError("Book is not empty at side BID");
}

BENCHMARK(BM_matchAndConsumeFully);

static void populateOrderBook(OrderBook& book, int count)
{
    for (int i = 0; i < count; ++i)
    {
        Price bidPrice = 80 + (i % 20);
        Price askPrice = 120 + (i % 20);

        book.add_limit(Side::bid, bidPrice, 10);
        book.add_limit(Side::ask, askPrice, 10);
    }
}

static void BM_AddToPopulatedBook(benchmark::State& state)
{
    OrderBook book;

    populateOrderBook(book, 10000);

    Price price = 50;

    for (auto _ : state)
    {
        auto res = book.add_limit(Side::bid, price++, 10);

        benchmark::DoNotOptimize(res);
    }
}

BENCHMARK(BM_AddToPopulatedBook);

static void BM_MixedMarketActivity(benchmark::State& state)
{
    OrderBook book;

    populateOrderBook(book, 10000);

    Price price = 50;
    int counter = 0;

    for (auto _ : state)
    {
        if (counter++ % 2 == 0)
        {
            auto res = book.add_limit(Side::bid, 120, 10);
            benchmark::DoNotOptimize(res);
        }
        else
        {
            auto res = book.add_limit(Side::bid, price++, 10);
            benchmark::DoNotOptimize(res);
        }
    }
}

BENCHMARK(BM_MixedMarketActivity);


static void BM_AddCancelToPopulatedBook(benchmark::State& state)
{
    OrderBook book;

    int orderCount = state.range(0);

    populateOrderBook(book, orderCount);

    for (auto _ : state)
    {
        auto res = book.add_limit(Side::bid, 50, 10);

        benchmark::DoNotOptimize(res);

        if (res)
        {
            auto cancelRes = book.cancel(res->orderId);
            benchmark::DoNotOptimize(cancelRes);
        }
    }

    state.counters["BookOrders"] = orderCount * 2;
}

BENCHMARK(BM_AddCancelToPopulatedBook)
    ->Arg(1000)
    ->Arg(10000)
    ->Arg(100000)
    ->Arg(1000000);




static void BM_MatchAgainstPopulatedBook(benchmark::State& state)
{
    OrderBook book;

    int orderCount = state.range(0);

    populateOrderBook(book, orderCount);

    for (auto _ : state)
    {
        state.PauseTiming();

        book.add_limit(Side::ask, 120, 10);

        state.ResumeTiming();

        auto res = book.add_limit(Side::bid, 120, 10);

        benchmark::DoNotOptimize(res);
    }

    state.counters["BookOrders"] = orderCount * 2;
}

BENCHMARK(BM_MatchAgainstPopulatedBook)
    ->Arg(1000)
    ->Arg(10000)
    ->Arg(100000)
    ->Arg(1000000);