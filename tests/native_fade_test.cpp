#include "../components/dali/dali.h"
#include "../components/dali/native_fade.h"

#include <cassert>
#include <utility>
#include <vector>

uint8_t DaliPort::receiveBackwardFrame(unsigned long) { return 0; }

class RecordingPort : public DaliPort {
 public:
    std::vector<std::pair<uint8_t, uint8_t>> frames;

    void sendForwardFrame(uint8_t address, uint8_t data) override {
        frames.emplace_back(address, data);
    }

    uint8_t receiveBackwardFrame(unsigned long) override { return 0; }
};

int main() {
    using esphome::dali::nearest_native_fade_time;

    assert(nearest_native_fade_time(100).code == 1);
    assert(nearest_native_fade_time(1000).code == 2);
    assert(nearest_native_fade_time(3000).code == 5);
    assert(nearest_native_fade_time(120000).code == 15);
    assert(nearest_native_fade_time(120000).milliseconds == 90510);

    RecordingPort port;
    DaliLamp lamp(port);
    lamp.setFadeTime(2, nearest_native_fade_time(3000).code);
    lamp.setBrightness(2, 128);

    const std::vector<std::pair<uint8_t, uint8_t>> expected{
        {0xA3, 5}, {0x05, 0x2E}, {0x05, 0x2E}, {0x04, 128},
    };
    assert(port.frames == expected);

    port.frames.clear();
    lamp.setFadeTime(ADDR_GROUP + 2, 0);
    lamp.setBrightness(ADDR_GROUP + 2, 0);
    const std::vector<std::pair<uint8_t, uint8_t>> group_expected{
        {0xA3, 0}, {0x85, 0x2E}, {0x85, 0x2E}, {0x84, 0},
    };
    assert(port.frames == group_expected);
}
