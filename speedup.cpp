#include <array>
#include <chrono>
#include <cstddef>
#include <print>
#include <ratio>
#include <thread>
#include <utility>

constexpr int iterations {1'000'000'000};
constexpr int runs {10};
constexpr int threads {4};

void sequential_loop(int num)
{
    for (int i {}; i < num; ++i)
        ;
}

void parallel_loop(int num)
{
    std::array<std::thread, threads-1> workers {};
    num /= threads;

    for (std::size_t i {}; i < workers.size(); ++i)
        workers[i] = std::thread {sequential_loop, num};
    sequential_loop(num);
    for (std::size_t i {}; i < workers.size(); ++i)
        workers[i].join();
}

template <typename Callable, typename... Args>
double benchmark(Callable function, Args&&... args)
{
    std::chrono::duration<double, std::milli> total_time {};
    function(std::forward<Args>(args)...); // Warm-up
    for (int i {}; i < runs; ++i)
    {
        const auto start {std::chrono::steady_clock::now()};
        function(std::forward<Args>(args)...);
        total_time += std::chrono::steady_clock::now() - start;
    }
    return (total_time/runs).count();
}

double calculate_speedup(double sequential, double parallel)
{
    // speedup = sequential_execution_time / parallel_execution_time
    return sequential / parallel;
}

double calculate_efficiency(double speedup, int threads_utilized)
{
    // efficiency = (speedup / threads_utilized) * 100
    return (speedup/threads_utilized) * 100.0;
}

int main()
{
    std::println("Sequential implementation:");
    const auto sequential {benchmark(sequential_loop, iterations)};
    std::println("Average execution time: {}  ms", sequential);

    std::println("Parallel implementation:");
    const auto parallel {benchmark(parallel_loop, iterations)};
    std::println("Average execution time: {}  ms", parallel);

    const double speedup {calculate_speedup(sequential, parallel)};
    std::println("Speedup: {:.2f}x", speedup);

    const double efficiency {calculate_efficiency(speedup, threads)};
    std::println("Efficiency: {:.2f}%", efficiency);
}
