#include "dfrobot_sen0337.h"
#include "esphome/core/log.h"

namespace esphome {
namespace dfrobot_sen0337 {

static const char *const TAG = "dfrobot_sen0337";

static const uint8_t HEADER[] = {0x57, 0x00, 0xFF, 0x00};

/*
 * 0 	Valid measurement of distance
 * 1 	Standard deviation is greater than 15mm
 * 2 	Signal strength is below 1Mcps
 * 4 	Phase is out of bounds
 * 5 	HW error or VCSEL error
 * 7 	Mismatch phase
 * 8 	Internal algorithm underflow fault
 * 14 	Invalid measurement of distance
*/
static const char *const STATUS_STRINGS[] = {
    "Valid measurement of distance",            // 0
    "Standard deviation is greater than 15mm",  // 1
    "Signal strength is below 1Mcps",           // 2
    "",                                         // 3 is unused
    "Phase is out of bounds",                   // 4
    "HW error or VCSEL error",                  // 5
    "",                                         // 6 is unused
    "Mismatch phase",                           // 7
    "Internal algorithm underflow fault",       // 8
    "",                                         // 9 is unused
    "",                                         // 10 is unused
    "",                                         // 11 is unused
    "",                                         // 12 is unused
    "",                                         // 13 is unused
    "Invalid measurement of distance",          // 14
};

void DFRobotSEN0337Component::setup() {
  ESP_LOGCONFIG(TAG, "Setting up DFRobot SEN0337...");
}

void DFRobotSEN0337Component::dump_config() {
  ESP_LOGCONFIG(TAG, "DFRobot SEN0337:");
  LOG_SENSOR("  ", "Distance", this->distance_sensor_);
  LOG_SENSOR("  ", "Signal Strength", this->signal_strength_sensor_);
  this->check_uart_settings(115200);
}

void DFRobotSEN0337Component::loop() {
  while (this->available()) {
    uint8_t byte;
    this->read_byte(&byte);

    if (!this->header_found_) {
      // Shift bytes looking for header match
      if (this->buffer_index_ < 4) {
        this->buffer_[this->buffer_index_] = byte;
        if (this->buffer_[this->buffer_index_] == HEADER[this->buffer_index_]) {
          this->buffer_index_++;
          if (this->buffer_index_ == 4) {
            this->header_found_ = true;
          }
        } else {
          // Reset: check if this byte could be start of header
          this->buffer_index_ = (byte == HEADER[0]) ? 1 : 0;
          if (byte == HEADER[0]) {
            this->buffer_[0] = byte;
          }
        }
      }
    } else {
      this->buffer_[this->buffer_index_++] = byte;
      if (this->buffer_index_ == FRAME_SIZE) {
        this->process_frame_();
        this->buffer_index_ = 0;
        this->header_found_ = false;
      }
    }
  }
}

void DFRobotSEN0337Component::process_frame_() {
  // Verify checksum: sum of bytes 0-14, masked to 8 bits
  uint8_t checksum = 0;
  for (uint8_t i = 0; i < FRAME_SIZE - 1; i++) {
    checksum += this->buffer_[i];
  }
  if (checksum != this->buffer_[FRAME_SIZE - 1]) {
    ESP_LOGW(TAG, "Checksum failed: expected 0x%02X, got 0x%02X", this->buffer_[FRAME_SIZE - 1], checksum);
    return;
  }

  uint8_t status = this->buffer_[11];
  uint16_t distance_mm = this->buffer_[8] | (this->buffer_[9] << 8);
  uint16_t signal_strength = this->buffer_[12] | (this->buffer_[13] << 8);

  if (status != 0) {
    const char *status_str = (status < sizeof(STATUS_STRINGS) / sizeof(STATUS_STRINGS[0])) ? STATUS_STRINGS[status] : "UNKNOWN STATUS";
    ESP_LOGD(TAG, "Distance status not valid: %u (%s)", status, status_str);
    return;
  }

  if (this->distance_sensor_ != nullptr) {
    float distance_m = distance_mm / 1000.0f;
    this->distance_sensor_->publish_state(distance_m);
  }

  if (this->signal_strength_sensor_ != nullptr) {
    this->signal_strength_sensor_->publish_state(signal_strength);
  }
}

}  // namespace dfrobot_sen0337
}  // namespace esphome
