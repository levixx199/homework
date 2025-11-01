#include <iostream>
#include <vector>
#include <cmath>
#include <chrono>
#include <algorithm>

using Num = long long;

// Naive algorithm (O(n))
std::vector<Num> naive_divisors(Num n) {
    std::vector<Num> divisors;
    for (Num i = 1; i <= n; ++i) {
        if (n % i == 0) {
            divisors.push_back(i);
        }
    }
    return divisors;
}

// Optimized algorithm (O(sqrt(n)))
std::vector<Num> optimized_divisors(Num n) {
    std::vector<Num> smallDivisors;
    std::vector<Num> largeDivisors;
    Num limit = static_cast<Num>(std::sqrt(n));

    for (Num i = 1; i <= limit; ++i) {
        if (n % i == 0) {
            smallDivisors.push_back(i);

            Num j = n / i;
            if (i != j) {
                largeDivisors.push_back(j);
            }
        }
    }

    std::reverse(largeDivisors.begin(), largeDivisors.end());
    smallDivisors.insert(smallDivisors.end(), largeDivisors.begin(), largeDivisors.end());

    return smallDivisors;
}


template <typename Func, typename... Args>
double measure_time(int runs, Func func, Num n) {
    double total_time = 0.0;

    // volatile to prevent compiler optimization of the function call
    volatile size_t result_size = 0;

    for (int i = 0; i < runs; ++i) {
        auto start = std::chrono::high_resolution_clock::now();

        std::vector<Num> divisors = func(n);

        auto end = std::chrono::high_resolution_clock::now();

        result_size = divisors.size();

        std::chrono::duration<double> duration = end - start;
        total_time += duration.count();
    }

    return total_time / runs;
}

int main() {

    // --- Naive Algorithm Measurements ---
    std::cout << "--- Naive Algorithm (O(n)) ---\n";
    std::vector<Num> naive_inputs = { 1000000, 10000000, 100000000, 1000000000 };
    int runs_naive = 10;

    std::cout << "n (value),Execution time (s) - average time\n";
    for (Num n : naive_inputs) {
        double avg_time = 0.0;

        
        
        if (n <= 100000000) {
            avg_time = measure_time(runs_naive, naive_divisors, n);
        }
        else if (n == 1000000000) {
             
            
            runs_naive = 1;
            std::cout << "NOTE: Running n=1e9 only once (1 run) to save time.\n";
            avg_time = measure_time(runs_naive, naive_divisors, n);
            runs_naive = 10; 
        }
        else {
            avg_time = -1.0;
        }

        std::cout.precision(10);
        std::cout << n << ", ";
        if (avg_time >= 0) {
            std::cout << std::fixed << avg_time << "\n";
        }
        else {
            std::cout << "TOO SLOW - SKIPPED\n";
        }
    }

    std::cout << "\n";

    std::cout << "--- Optimized Algorithm (O(sqrt(n))) ---\n";
    std::vector<Num> optimized_inputs = {
        100000000LL,       
        1000000000LL,      
        1000000000000LL,   
        100000000000000000LL, 
        1000000000000000000LL 
    };
    int runs_optimized = 10;

    std::cout << "n (value),Execution time (s)\n";
    for (Num n : optimized_inputs) {
        double avg_time = measure_time(runs_optimized, optimized_divisors, n);

        std::cout.precision(10);
        std::cout << n << ", " << std::fixed << avg_time << "\n";
    }

    return 0;
}