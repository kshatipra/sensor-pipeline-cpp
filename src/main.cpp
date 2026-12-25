// One thread reads a sensor 100 times per second, another one processes the values.
#include <chrono>
#include <iomanip>
#include <iostream>
#include <memory>
#include <thread>

#include "moving_average.hpp"
#include "safe_queue.hpp"
#include "sensor.hpp"

void read_sensor(Sensor &sensor, SafeQueue<double> &queue, int count)
{
    auto next_time = std::chrono::steady_clock::now();
    for (int i = 0; i < count; ++i) {
        queue.push(sensor.read());
        // sleep_until keeps 100 Hz exactly; sleep_for would add the time of the work itself.
        next_time += std::chrono::milliseconds(10);
        std::this_thread::sleep_until(next_time);
    }
    queue.close();
}

void process_values(SafeQueue<double> &queue, double alarm_limit)
{
    MovingAverage average(10);
    int received = 0;
    bool alarm = false;
    while (const auto value = queue.pop()) {
        const double smooth = average.add(*value);
        ++received;
        if (received % 50 == 0) {
            std::cout << "Value " << std::setw(3) << received << ": measured " << *value
                      << ", smoothed " << smooth << "\n";
        }
        if (smooth > alarm_limit && !alarm) {
            alarm = true;
            std::cout << "ALARM: smoothed temperature is above " << alarm_limit << "\n";
        }
    }
    std::cout << "Received " << received << " values\n";
}

int main()
{
    std::cout << std::fixed << std::setprecision(2);
    const std::unique_ptr<Sensor> sensor = std::make_unique<FakeTemperatureSensor>();
    SafeQueue<double> queue(100);

    std::thread producer([&] { read_sensor(*sensor, queue, 300); });
    std::thread consumer([&] { process_values(queue, 45.0); });
    producer.join();
    consumer.join();

    std::cout << "Dropped " << queue.dropped() << " values\n";
}
