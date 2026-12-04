# Voice Support with our wake words

Home Assistant 2026.12's Voice Support app checks only the wake words in its `wake.yaml`, and the
published image cannot build new ones. `custom-words.patch` adds Yo Frederick and Star Command
(entries in `wake.yaml` and `voice/ctc_wake.py`) to upstream
https://github.com/OHF-Voice/app-voice-support at 4143ddd.

On .246 the patched tree is `~/voice-support-src`, built with

    cd ~/voice-support-src/voice_support
    docker build --target standalone -t voice-support-local:custom-words .

and `~/compose.yml` runs `voice-support-local:custom-words` (the stock
`ghcr.io/ohf-voice/app-voice-support-standalone:latest` is kept there as a comment). After a
rebuild, reload the Voice Support integration in Home Assistant, or wait up to 5 minutes, before
testing a new word: until then the satellites wake the old way, with the beep.

The devices using it: `respeaker-xvf3800-nextgen.yaml` (.183) and `xvf3800-2-nextgen.yaml` (.169).
