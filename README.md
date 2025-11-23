# device-poller

A C++ worker for reading instruments on a bus. You describe each instrument once - how
its registers map, how to turn raw counts into real units - and the poller takes it
from there: it reads on a schedule, tells you when a reading actually changed, and
keeps track of which instruments are answering. Teaching it a new instrument is one
small class.

I wrote it after one too many one-off polling scripts where every new sensor meant
copy-pasting the read loop and re-discovering the same bugs. The point here is that the
read/decode/notify machinery is written once and every instrument reuses it.

## The idea

Each instrument type is a small class that knows two things: how to read one of its
values, and how to write one. Those classes are kept in a lookup keyed by instrument
type, so the engine can handle any of them without knowing the specifics.

On top of that, the engine:

- reads chosen values **on a timer** and only raises a notification when a value
  **actually moves** (you can turn a value's watching on or off)
- keeps an eye on whether each instrument is **still answering**, and reports the moment
  one drops or recovers
- emits everything, changed values and reachability, as **JSON events**

Register maps and unit conversions live inside each instrument class, so they stay next
to the thing they describe instead of leaking into the engine.

## Teaching it an instrument

```cpp
struct flow_meter : instrument {
    reading read(const point& p) override;              // pull one value
    void    write(const point& p, reading r) override;  // push one value
    // register offsets + scaling live right here
};

catalog.add("flow_meter", [] { return std::make_unique<flow_meter>(); });
```

- Instruments are found by a type key in a hash map.
- The engine (scheduling, change detection, reachability, publishing) is untouched.
- Everything device-specific is contained in the class.

## How it's put together

- Modern C++ (RAII, STL, value types), no C-in-C++.
- Events published over **ZeroMQ** (cppzmq) as **nlohmann-json**.
- Logging via **spdlog**, level from `LOG_LEVEL`.
- CLI + `.ini` settings (**Boost.program_options**, **inifile-cpp**).
- **Catch2** tests, removable via a CMake switch.
- **CMake + Ninja** build.

Aimed at small always-on hardware; it favours steady and predictable over squeezing cycles.

## Moving parts

```
   bus / instruments
        │
        ▼
   scheduler ──lookup──► instrument catalog (per-type classes)
        │                   (register maps, scaling)
        ├─ value moved?  ──► change event
        └─ still answering? ──► reachability event
                                   │
                                   ▼
                         JSON event publisher
```

- **Instrument catalog** - base class + per-type classes in a hash map; holds register
  maps and scaling.
- **Scheduler** - reads watched values on an interval, diffs against the last one, fires
  on change.
- **Reachability** - tracks whether each instrument is responding; reports drop/recover.
- **Publisher** - sends value-change and reachability events as JSON.
- **Settings** - `.ini` for bus/instrument options plus an on/off flag; off means exit.
- **Fake bus** - a stub instrument so the poller runs and is tested with no hardware.

## Layout

```
device-poller/
├── src/
│   ├── catalog/    instrument base + per-type classes + stub
│   ├── schedule/   timed reads + change detection
│   ├── reach/      responding / not-responding tracking
│   ├── emit/       JSON event publisher
│   ├── settings/   ini + cli
│   └── main.cpp
├── tests/          Catch2
├── stub/           fake instrument for local runs
├── CMakeLists.txt
└── .clang-format
```

## Running it

```
cmake -GNinja -Bbuild && cd build && ninja
./device-poller -c ../poller.ini
LOG_LEVEL=debug ./device-poller -c ../poller.ini
```

Skip tests:
```
cmake -GNinja -Bbuild -DBUILD_TESTS=OFF
```

## What I cared about

- **Write the loop once.** A new instrument is a class and a line, never a new read loop.
- **Only tell me what changed.** Change detection is precise, with debouncing where a
  signal is noisy.
- **Know what's answering.** Instrument responsiveness is tracked and reported, not assumed.
- **Real C++.** RAII, STL, value semantics, clang-format clean.
- **Runs without hardware.** A stub instrument plus Catch2 cover the core path.

## Notes

- Ships with a stub instrument so it runs standalone; real instruments are added as
  catalog classes.
- A reusable engine - the concrete instruments and the bus specifics are supplied per
  deployment.

MIT licensed.
