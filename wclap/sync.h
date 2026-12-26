// What the editor (ui.wasm) tells the plugin (module.wasm) beside parameters and states, as frames of the kit's protocol.
#pragma once

#include <wclap_juce/protocol.h>

namespace smart_amp_sync
{
enum Type : std::uint8_t
{
    kSwitches = juce::webclap::protocol::firstPluginType // page to module: 2 bytes, amp_state and amp_lead, each 0 or 1
};
} // namespace smart_amp_sync
