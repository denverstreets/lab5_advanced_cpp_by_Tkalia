#include <iostream>
#include <string>
#include <chrono>
#include <thread>
#include <future>
#include <syncstream>
#include <iomanip>

using namespace std;

void execute(const string& name, int duration_seconds) {
    auto start_time = chrono::steady_clock::now();

    this_thread::sleep_for(chrono::seconds(duration_seconds));

    auto end_time = chrono::steady_clock::now();

    auto actual_duration = chrono::duration_cast<chrono::milliseconds>(end_time - start_time).count();

    osyncstream(cout)
        << "[" << this_thread::get_id() << "] "
        << (duration_seconds == 7 ? "SLOW" : "QUICK") << " task: " << name
        << " (Time: " << actual_duration / 1000.0 << "s)" << endl;
}

void slow(const string& name) {
    execute(name, 7);
}

void quick(const string& name) {
    execute(name, 1);
}

void branch_B() {
    quick("B1");
    quick("B2");
    slow("B3");
}

void work() {
    osyncstream(cout) << "Starting computation with 1 extra thread..." << endl;
    auto start_time = chrono::steady_clock::now();

    future<void> future_B = async(launch::async, branch_B);

    osyncstream(cout) << "Main thread [" << this_thread::get_id() << "] is executing Branch A..." << endl;
    slow("A1");
    quick("A2");
    quick("A3");

    osyncstream(cout) << "Main thread [" << this_thread::get_id() << "] finished Branch A. Waiting for Branch B..." << endl;
    future_B.wait();

    quick("C");

    auto end_time = chrono::steady_clock::now();
    double elapsed_time = chrono::duration_cast<chrono::milliseconds>(end_time - start_time).count() / 1000.0;

    osyncstream(cout) << "\n--- EXECUTION SUMMARY ---" << endl;
    osyncstream(cout) << "Execution time: " << elapsed_time << " seconds" << endl;
    osyncstream(cout) << "Work is done!" << endl;
}

int main() {
    cout << fixed << setprecision(3);

    work();

    return 0;
}
