
#include <iostream>
#include <omp.h>
#include <iomanip>
#include <string>

using namespace std;

double f(double x) {
    return 4.0 / (1.0 + x * x);
}

// First way: shared variable with a critical section
double integral_critical(int N, int p) {
    const double a = 0.0;
    const double b = 1.0;
    const double h = (b - a) / N;

    double sum = 0.0;

    omp_set_num_threads(p);

    #pragma omp parallel shared(sum)
    {
        double local_sum = 0.0;

        #pragma omp for
        for (int i = 1; i < N; i++) {
            double x = a + i * h;
            local_sum += f(x);
        }

        #pragma omp critical
        {
            sum += local_sum;
        }
    }

    return h * (0.5 * (f(a) + f(b)) + sum);
}

// Second way: reduction
double integral_reduction(int N, int p) {
    const double a = 0.0;
    const double b = 1.0;
    const double h = (b - a) / N;

    double sum = 0.0;

    omp_set_num_threads(p);

    #pragma omp parallel shared(sum)
    {
        #pragma omp for reduction(+:sum)
        for (int i = 1; i < N; i++) {
            double x = a + i * h;
            sum += f(x);
        }
    }

    return h * (0.5 * (f(a) + f(b)) + sum);
}

int main() {
    const int N = 1000000;

    double critical_time[5];
    double reduction_time[5];

    double critical_result[5];
    double reduction_result[5];

    for (int p = 1; p <= 4; p++) {

        integral_reduction(N, p); // Warm-up

        double begin = omp_get_wtime();
        critical_result[p] = integral_critical(N, p);
        critical_time[p] = omp_get_wtime() - begin;

        begin = omp_get_wtime();
        reduction_result[p] = integral_reduction(N, p);
        reduction_time[p] = omp_get_wtime() - begin;
    }


    cout << fixed;

    cout << "\nIntegral calculation (N = " << N << ")\n\n";

    cout << setw(3)  << "p"
        << setw(14) << "Critical I"
        << setw(10) << "Time(s)"
        << setw(9)  << "Speedup"
        << setw(14) << "Reduction I"
        << setw(10) << "Time(s)"
        << setw(9)  << "Speedup" << "\n";

    cout << string(69, '-') << "\n";

    for (int p = 1; p <= 4; p++) {
        cout << setw(3) << p
            << setw(14) << setprecision(9) << critical_result[p]
            << setw(10) << setprecision(6) << critical_time[p]
            << setw(9) << setprecision(3)
            << critical_time[1] / critical_time[p]
            << setw(14) << setprecision(9) << reduction_result[p]
            << setw(10) << setprecision(6) << reduction_time[p]
            << setw(9) << setprecision(3)
            << reduction_time[1] / reduction_time[p]
            << "\n";
    }

    return 0;
}
