/*
    SmartAmp as module.wasm: the original's processor, wrapped by the kit's plugin.cpp. SMARTAMP_HEADLESS leaves out the editor, which
    is ui.wasm (editor.cpp).
*/

#include "PluginProcessor.h"
#include "sync.h"

#include <wclap_juce/plugin.h>

#include <clap/plugin-features.h>

namespace
{
/** Runs on the main thread, while the audio thread may be processing. */
struct Page final : wclap_juce::PageExtension
{
    void receive (juce::AudioProcessor& p, std::uint8_t type, const void* payload, std::size_t size) override
    {
        const auto* switches = static_cast<const std::uint8_t*> (payload);
        if (type != smart_amp_sync::kSwitches || size != 2 || switches[0] > 1 || switches[1] > 1)
            return;

        auto& processor = static_cast<WaveNetVaAudioProcessor&> (p);
        processor.amp_state = switches[0];
        processor.amp_lead = switches[1];
        if (processor.amp_lead != processor.playing_lead)
            processor.loadConfigAmp();
        pageEditedState = true;
    }
};
} // namespace

std::unique_ptr<wclap_juce::PageExtension> wclap_juce::createPageExtension() { return std::make_unique<Page>(); }

const wclap_juce::PluginInfo& wclap_juce::getPluginInfo()
{
    static const char* const features[] = { CLAP_PLUGIN_FEATURE_AUDIO_EFFECT, CLAP_PLUGIN_FEATURE_DISTORTION, CLAP_PLUGIN_FEATURE_STEREO,
                                            nullptr };

    static const PluginInfo info {
        "com.GuitarML.SmartAmp", // the original's bundle identifier
        "SmartAmp",
        "GuitarML",
        "https://github.com/GuitarML/SmartGuitarAmp",
        JucePlugin_VersionString,
        "Guitar amplifier with a clean and a lead channel, played by neural networks",
        features,
        "/ui/index.html",
        1085,
        540
    };

    return info;
}
