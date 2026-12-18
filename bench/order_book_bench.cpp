#include <benchmark/benchmark.h>
#include <order_book.hpp>
#include <random>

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



static void	BM_addToPopulatedBookAndCancel(benchmark::State& state) {

	OrderBook book;

	unsigned int seed {42};
	std::mt19937 gen(seed);

	int levels = state.range(0);

	for (int i {0}; i < levels; ++i){
		book.add_limit(Side::ask, 100 + i * 7, 47);
	}
	auto initialBestAsk = book.best_ask();

	std::vector<Price> cicleFeeder;

	for (int i {0}; i < levels; ++i) {
		Price price = (100 + (i * 7) - 2);
		cicleFeeder.push_back(price);
	}

	std::shuffle(cicleFeeder.begin(), cicleFeeder.end(), gen);
	size_t idx {0};

	for (auto _ : state) {

		auto res = book.add_limit(Side::ask, cicleFeeder[idx++ % cicleFeeder.size()], 65);
		if (res) {
			auto cancelRes = book.cancel(res->orderId);
			benchmark::DoNotOptimize(cancelRes);
		}
		benchmark::DoNotOptimize(res);
	}

	auto finalBestAsk = book.best_ask();

	if (initialBestAsk != finalBestAsk)
		state.SkipWithError("Best asks don't match");
}

BENCHMARK(BM_addToPopulatedBookAndCancel)
->Arg(10)
->Arg(100)
->Arg(1000)
->Arg(10000)
->Arg(100000);




static void BM_addToPopulatedBookAndCancelRealistic(benchmark::State &state) {
    OrderBook book;

    unsigned int seed(31);
    std::mt19937 gen(seed);
    int levels = state.range(0);

    for (int i{0}; i < levels; ++i) {
        book.add_limit(Side::ask, 100 + i * 7, 47);
    }

    auto initialBestAsk = book.best_ask();

    std::vector<Price> cicleFeeder;

    const int nearBestLevels = std::min(levels, 10);

    for (int i{0}; i < nearBestLevels; ++i) {
        if (i != 0) {
            for (int j{6}; j > 0; --j) {
                Price price = (100 + (i * 7) - j);
                cicleFeeder.push_back(price);
            }
        }
        else {
            Price price = (100 + (i * 7) - 2);
            cicleFeeder.push_back(price);
        }
    }

    std::shuffle(cicleFeeder.begin(), cicleFeeder.end(), gen);

    size_t idx{0};

    for (auto _ : state) {
        auto res = book.add_limit(Side::ask,  cicleFeeder[idx++ % cicleFeeder.size()], 65);
        if (res) {
            auto cancelRes = book.cancel(res->orderId);
            benchmark::DoNotOptimize(cancelRes);
        }
        benchmark::DoNotOptimize(res);
    }

    auto finalBestAsk = book.best_ask();

    if (initialBestAsk != finalBestAsk)
        state.SkipWithError("Best asks don't match");
}

BENCHMARK(BM_addToPopulatedBookAndCancelRealistic)
-> Arg(10)
-> Arg(100)
-> Arg(1000)
-> Arg(10000)
-> Arg(100000);