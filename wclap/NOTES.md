# SmartAmp

A WCLAP port of [SmartAmp](https://github.com/GuitarML/SmartGuitarAmp) by GuitarML (Apache-2.0, version 1.3). It is not an official build.

Build: `scripts/build-port.sh ../smart-amp` in `circuit-forge`, after `git submodule update --init modules/eigen`.

## What works

Tried by script in the kit's test page: all knobs, the power switch, the channel switch, states with the editor open and after
reopening, with the audio running and suspended.

The sound was compared with the unchanged original, built natively with its own JUCE: 51 renders with both channels, switched off, moving
knobs and switches, at 44.1 to 192 kHz with blocks of 1 to 1000 samples. These sources, also built natively, give the same samples.
`module.wasm` differs from it by -113 dB or less, which is rounding.

As in the original, the networks were trained at 44.1 kHz and are played at the host's rate without conversion, so the amplifier sounds
a little different at other rates.

## What was changed

- The equaliser follows its knobs with the editor closed, too, and a loaded state brings its channel. In the original only the editor did both.
- Switching the channel builds the new network while the old one plays. The original was silent for as long as that took.
- The networks allocate no memory on the audio thread.
- A parameter in a state that isn't a number gets its default.
- `Eq4Band` is written anew. The original's is based on 4BandEQ by Michael Gruhn, whose terms are no free licence. The same three
  filters and gains, and the same samples.
- `myLookAndFeel`, which draws the knobs, is written anew: it named another author and no licence.
- Input samples that are no numbers become 0, and the rest is limited to +40 dBFS. In the original one such sample silenced the plugin for good.
  A reset clears networks and equaliser.
- With `SMARTAMP_HEADLESS` there is no editor: `module.wasm` plays, `ui.wasm` holds a second processor that is only edited and shown.

Eigen's SSE code runs on WebAssembly's 128 bit SIMD through Emscripten's headers.

The pictures and the two networks are the author's own parts of the repository.
