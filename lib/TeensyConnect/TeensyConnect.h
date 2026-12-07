#ifndef TEENSY_CONNECT_H
#define TEENSY_CONNECT_H

#include <Arduino.h>
#include <SD.h>
#include <MTP_Teensy.h>

class TeensyConnect {
public:
    TeensyConnect();
    bool init(uint8_t hwId);
    bool init(uint8_t hwId, const char* prefix);
    
    void loop();
    
    bool isReady() const;
    uint8_t getHwId() const;
    const char* getVolumeName() const;
    SDClass& getSD();
    void notifyFileChange();

private:
    uint8_t m_hwId;
    bool m_ready;
    char m_volumeName[32];
};

extern TeensyConnect MTP_Device;

#endif
