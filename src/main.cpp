#include <TeensyConnect.h>

#define HW_ID 0

void setup() {
    MTP_Device.init(HW_ID);
}

void loop() {
    MTP_Device.loop();
}
