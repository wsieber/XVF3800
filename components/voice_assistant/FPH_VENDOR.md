# Vendored voice_assistant (ESPHome 2026.10)

Copied from ESPHome 2026.10 on 2026-12-16. Local changes are marked `// FPH:`:

- `RING_BUFFER_SAMPLES` 512 ms -> 5 s, so a cached command fits.
- `set_prefill()`: one-shot hook run in START_MICROPHONE after `clear_buffers_()` and before
  `mic_source_->start()`. wake_verify uses it to put the command spoken during the wake check in
  front of the live microphone audio, so no wake greeting is needed.

Re-copy and re-apply these when the XVFs move to a newer ESPHome.
