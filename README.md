# Sensor pipeline

One thread reads a (simulated) temperature sensor 100 times per second. A second thread smooths the values and raises an alarm when it gets too hot. Between them is a queue that both can use safely.

```
sensor thread  -->  SafeQueue  -->  processing thread
```

```
Value  50: measured 25.09, smoothed 25.22
Value 100: measured 30.75, smoothed 29.35
...
ALARM: smoothed temperature is above 45.00
Value 300: measured 51.57, smoothed 49.28
Received 300 values
Dropped 0 values
```

## Why two threads?

If processing is slow for a moment, the sensor still has to be read on time. With the queue in between, the sensor thread never waits for the processing.

## The files

- `safe_queue.hpp` is the main part. A mutex lets only one thread in at a time. A condition variable lets the reader sleep until something arrives, instead of checking all the time. When the queue is full the oldest value is dropped, because for a sensor the newest one matters most.
- `sensor.hpp` has a `Sensor` base class and a fake temperature sensor. A real sensor would be another class with a `read()` function, and the rest stays the same.
- `moving_average.hpp` is the average of the last 10 values.

## Run it

```
cmake -S . -B build
cmake --build build
ctest --test-dir build
./build/sensor_pipeline
```

To see values being dropped, make the queue in `main.cpp` smaller and add a short sleep to `process_values`.
