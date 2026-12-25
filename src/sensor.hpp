#pragma once

#include <random>

// Every sensor can be read. The rest of the program does not care which kind it is.
class Sensor
{
public:
    virtual ~Sensor() = default;
    virtual double read() = 0;
};

// Pretends to be a temperature sensor that slowly gets warmer.
class FakeTemperatureSensor : public Sensor
{
public:
    double read() override
    {
        temperature_ += 0.1;
        return temperature_ + noise_(random_);
    }

private:
    double temperature_ = 20.0;
    std::mt19937 random_{42};
    std::normal_distribution<double> noise_{0.0, 1.0};
};
