// Test for the filter warning that Non-NASA indoor units report in Cmd20.
// The frames are logged ones from AR09RXWXCWKNEU indoor units on an AJ080RCJ4EG.
#include "test_stuff.h"
#include "../components/samsung_ac/protocol_non_nasa.h"

using namespace std;
using namespace esphome::samsung_ac;

// Indoor unit 03 shows the filter sign
static const string CMD20_FILTER_WARNING = "3203c8204b505ff88110005e9834";
// Indoor unit 01 after "filter reset" on its remote
static const string CMD20_FILTER_CLEAN = "3201c8204c515fd08100005fa534";

static void feed(DebugTarget &target, const string &hex)
{
    auto bytes = hex_to_bytes(hex);
    assert(process_data(bytes, &target).type == DecodeResultType::Processed);
}

int main(int argc, char *argv[])
{
    DebugTarget target;

    // Published under the message number of the NASA filter warning (0x4027 = 16423)
    feed(target, CMD20_FILTER_WARNING);
    assert(target.last_custom_sensor_values.count("03/16423") == 1);
    assert(target.last_custom_sensor_values["03/16423"] == 1.0f);

    feed(target, CMD20_FILTER_CLEAN);
    assert(target.last_custom_sensor_values.count("01/16423") == 1);
    assert(target.last_custom_sensor_values["01/16423"] == 0.0f);
    // ... and the other unit keeps its state
    assert(target.last_custom_sensor_values["03/16423"] == 1.0f);

    cout << "all Non-NASA filter tests passed" << endl;
}
