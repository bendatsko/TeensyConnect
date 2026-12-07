#include "TeensyConnect.h"

TeensyConnect MTP_Device;

static TeensyConnect * g_instance = nullptr;

void yield() {
  if (g_instance && g_instance -> isReady()) {
    MTP.loop();
  }
}

TeensyConnect::TeensyConnect(): m_hwId(0), m_ready(false) {
  m_volumeName[0] = '\0';
}

bool TeensyConnect::init(uint8_t hwId) {
  return init(hwId, "TEENSY");
}

bool TeensyConnect::init(uint8_t hwId,
  const char * prefix) {
  m_hwId = hwId;
  snprintf(m_volumeName, sizeof(m_volumeName), "%s_%u", prefix, hwId);

  SerialUSB.begin(115200);
  delay(100);

  if (!SD.begin(BUILTIN_SDCARD)) {
    m_ready = false;
    return false;
  }

  MTP.begin();
  MTP.addFilesystem(SD, m_volumeName);

  for (uint16_t i = 0; i < 500; i++) {
    MTP.loop();
    delay(1);
  }

  m_ready = true;
  g_instance = this;
  return true;
}

void TeensyConnect::loop() {
  if (m_ready) {
    MTP.loop();
  }
}

bool TeensyConnect::isReady() const {
  return m_ready;
}
uint8_t TeensyConnect::getHwId() const {
  return m_hwId;
}
const char * TeensyConnect::getVolumeName() const {
  return m_volumeName;
}
SDClass & TeensyConnect::getSD() {
  return SD;
}

void TeensyConnect::notifyFileChange() {
  if (m_ready) {
    MTP.send_DeviceResetEvent();
  }
}