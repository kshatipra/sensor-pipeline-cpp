#pragma once

#include <cstddef>
#include <deque>

// Smooths noisy values: returns the average of the last window_size values.
class MovingAverage
{
public:
    explicit MovingAverage(std::size_t window_size) : window_size_(window_size) {}

    double add(double value)
    {
        values_.push_back(value);
        if (values_.size() > window_size_) {
            values_.pop_front();
        }
        double sum = 0.0;
        for (double v : values_) {
            sum += v;
        }
        return sum / values_.size();
    }

private:
    std::size_t window_size_;
    std::deque<double> values_;
};
