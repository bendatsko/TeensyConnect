# TeensyConnect

MTP library for Teensy 4.1. Exposes SD card over USB.

## Usage

```cpp
#include <TeensyConnect.h>

#define HW_ID 0  // change per device

void setup() {
    MTP_Device.init(HW_ID);  // shows as TEENSY_0
}

void loop() {
    MTP_Device.loop();
}
```

### Custom prefix

```cpp
MTP_Device.init(3, "BENCH");  // shows as BENCH_3
```

### Multiple devices

Flash each Teensy with a different `HW_ID`:
- Device 0: `TEENSY_0`
- Device 1: `TEENSY_1`
- Device 2: `TEENSY_2`

## Installation

1. Copy `lib/TeensyConnect/` to your project
2. Copy `platformio.ini` build flags

## API

- `init(hwId)` - initialize as TEENSY_N
- `init(hwId, prefix)` - initialize as PREFIX_N
- `loop()` - poll MTP events
- `isReady()` - check if initialized
- `getHwId()` - get hardware ID
- `getVolumeName()` - get full volume name
- `getSD()` - direct SD access
- `notifyFileChange()` - refresh host view
