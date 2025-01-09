# device-poller

A C++ worker for reading instruments on a bus. Early scaffold.

You describe each instrument once - how its registers map, how to turn raw counts
into real units - and the poller reads on a schedule, tells you when a reading
actually changed, and tracks which instruments are answering. Teaching it a new
instrument is one small class.

```
cmake -GNinja -Bbuild && cd build && ninja
./device-poller -c ../poller.ini
```

Modern C++, ZeroMQ, nlohmann-json, spdlog, Catch2. CMake + Ninja.
