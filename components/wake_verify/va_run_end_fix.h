#pragma once

// Workaround for an ESPHome 2026.10 voice_assistant race (call from on_end).
//
// On STT_VAD_END the component goes STOP_MICROPHONE -> (desired) AWAITING_RESPONSE. If RUN_END arrives
// while the microphone is still stopping (seen ~10 ms apart when a continued-conversation listen hears
// nothing), RUN_END only handles START_PIPELINE / STARTING_PIPELINE / STREAMING_MICROPHONE /
// AWAITING_RESPONSE, so the state machine lands in AWAITING_RESPONSE after the run is already over and
// stays there: is_running() never clears, on_end's wait_until hangs and the LEDs stay lit.
// request_stop() does not leave AWAITING_RESPONSE either, so only a reboot recovered it.
//
// This finishes what RUN_END should have done. It touches nothing when the state is normal (e.g.
// STREAMING_RESPONSE while TTS plays).

#ifdef USE_VOICE_ASSISTANT
#include "esphome/components/voice_assistant/voice_assistant.h"
#include "esphome/core/log.h"

namespace esphome::wake_verify {

// VoiceAssistant is final, so reach its protected state through explicit template instantiation, where
// access checks do not apply to the template arguments.
namespace va_fix_detail {
using voice_assistant::State;
using voice_assistant::VoiceAssistant;
struct StateTag {
  using type = State VoiceAssistant::*;
  friend type get(StateTag);
};
struct DesiredTag {
  using type = State VoiceAssistant::*;
  friend type get(DesiredTag);
};
template<typename Tag, typename Tag::type M> struct Rob {
  friend typename Tag::type get(Tag) { return M; }
};
template struct Rob<StateTag, &VoiceAssistant::state_>;
template struct Rob<DesiredTag, &VoiceAssistant::desired_state_>;
}  // namespace va_fix_detail

struct VaRunEndFix {
  // Returns true when it had to repair the state.
  static bool apply(voice_assistant::VoiceAssistant *va) {
    using voice_assistant::State;
    auto state = get(va_fix_detail::StateTag{});
    auto desired = get(va_fix_detail::DesiredTag{});
    State s = va->*state;
    State d = va->*desired;
    if ((s == State::STOP_MICROPHONE || s == State::STOPPING_MICROPHONE) && d == State::AWAITING_RESPONSE) {
      ESP_LOGW("va_run_end_fix", "Run ended while the mic was stopping; going idle instead of AWAITING_RESPONSE");
      va->*desired = State::IDLE;
      return true;
    }
    if (s == State::AWAITING_RESPONSE) {
      ESP_LOGW("va_run_end_fix", "Run ended but still AWAITING_RESPONSE; forcing idle");
      va->*state = State::IDLE;
      va->*desired = State::IDLE;
      return true;
    }
    return false;
  }
};

}  // namespace esphome::wake_verify
#endif
