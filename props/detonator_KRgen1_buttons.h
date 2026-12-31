// detonator_KRgen1_buttons.h Rev 5

/* Created by Brian Conner for KR Sabers' Thermal Detonator 1st generation, based on detonator_Oli_buttons.h by OlivierFlying747-8
  https://fredrik.hubbe.net/lightsaber/proffieos.html
  Copyright (c) 2016-2025 Fredrik Hubinette
  Copyright (c) 2026 Brian Conner with contributions by:
  Fredrik Hubinette aka profezzorn and OlivierFlying747-8
  In case of problems, you can find us at: https://crucible.hubbe.net where somebody will be there to help.
  Distributed under the terms of the GNU General Public License v3.
  https://www.gnu.org/licenses/

You can arm then disarm the TD, or arm and make it detonate by Clash for immediate detonation or via Countdown Timer for delayed detonation.
Once the Countdown Timer is active, it can't be turned off and will Detonate either with a Clash, or when the timer expires.

** Note for your install: This detonator prop file uses 1 POWER button (BTN1 pad on Proffieboard) and ProffieOS v8.x and above.

Sounds used:
------------
This prop version REQUIRES a ProffieOS Voicepack V1 or V2 for some of the sounds to work.
Typically, that is a folder named "common" on the root level of the SD card.

Download your choice of language and variation here:
https://fredrik.hubbe.net/lightsaber/sound/
Also, a large variety of FREE in-universe character Voicepacks available here:
https://crucible.hubbe.net/t/additional-voicepacks/4227
If you'd care to make a donation for Brian Conner's time making these Voicepacks:
https://www.buymeacoffee.com/brianconner

Your sound font should contain the following files.
There can be more than one of each, and if so, it's a good idea to group them together
in a subfolder named after the base sound (like quote/quote01.wav, quote/quote02.wav, etc...).
font.wav
poweron.wav
poweroff.wav
bgnarm.wav
armhum.wav
endarm.wav
boom.wav
alt000/hum.wav (for regular idle/ON mode but not yet armed)
alt000/swingh.wav and swingl.wav
alt001/hum.wav (a SILENT hum.wav file for armed mode. Allows armhum to play unlayered.)
alt001/swingh.wav and swingl.wav
* Notes on alt folders - alt000 holds the sounds used when disarmed. alt001 for when armed.
                         These folders must contain the same quantity of each file per folder.

Optional sounds:
----------------
destruct.wav (Countdown Timer sound)

Optional defines for your CONFIG_TOP section:
---------------------------------------------
#define DESTRUCT_TIMER_DURATION 6.0         // default is 6 seconds.
#define SPOKEN_BATTERY_LEVEL                // Use to have battery level spoken (uses Voicepack sound files)
                                               If not defined, High/Mid/Low LED meter only from blade style (if EFFECT_BATTERY_LEVEL is used).

==========================================================================================================================================================
==========================================================================================================================================================
---------------------------------------
          Controls Summary
---------------------------------------
Sliding POWER Button:
Latch ON                - Turn ON (starts disarmed)
Latch OFF               - Turn OFF
                          If a countdown timer was started, it will continue until Detonation.

--------- When Disarmed ---------
Swing                   - arm

Twist                   - next preset     (NOT pointing down)
                          previous preset (pointing down)
Shake                   - spoken battery level in percentage

--------- When Armed ---------
Twist                   - start countdown timer

Swing                   - disarm
Clash                   - instantly detonate

---------------------------------------
          Controls Detailed
---------------------------------------
Sliding POWER Button:
  - Turn ON                     - Latch ON (starts disarmed)
  - Turn OFF                    - Latch OFF "He Agrees!"
                                  If a countdown timer was started, it will continue until Detonation.

  - Change Preset               - Twist when Disarmed (plays font.wav)
                                    Next Preset     (While NOT Pointing DOWN)
                                    Previous Preset (While Pointing DOWN)
  - Battery Level               - Shake while Disarmed (uses Voicepack/common sounds)
                                    Spoken Battery Level in percentage (#define SPOKEN_BATTERY_LEVEL)
  - Arm                         - Swing while Disarmed (plays bgnarm.wav followed by armhum.wav)
  - Disarm                      - Swing while Armed (plays endarm.wav)
  - Start Countdown Timer       - Twist when Armed.
                                    This plays destruct.wav. The delay to Detonation is the sound file's duration.
                                    If no destruct.wav exists, delay to Detonation is the user defined DESTRUCT_TIMER_DURATION.
                                    If not defined, the default Coundown Timer duration is 6 seconds.

Instantly Detonate              - Clash while Armed. Interrupts any countdown, resets everything, turns the detonator OFF.

Reset after Detonation          - To reset, toggle the POW button by closing and re-opening the Sliding Thumb Latch.
=================================================================================================================================
================================================================================================================================
*/

#ifndef PROPS_DETONATOR_KRGEN1_BUTTONS_H
#define PROPS_DETONATOR_KRGEN1_BUTTONS_H

#ifndef DESTRUCT_TIMER_DURATION
#define DESTRUCT_TIMER_DURATION 6.0f
#endif

#include "prop_base.h"
#include "../sound/sound_library.h"

#define PROP_TYPE DetonatorKrgen1Buttons

EFFECT(destruct);  // for optional Countdown Timer sound. If not in font, armhum plays straight through to Detonation.

class DetonatorKrgen1Buttons : public PROP_INHERIT_PREFIX PropBase {
public:
  DetonatorKrgen1Buttons() : PropBase() {}
  const char* name() override { return "DetonatorKrgen1Buttons"; }

  enum NextAction {
    NEXT_ACTION_NOTHING,
    NEXT_ACTION_BLOW,
  };

  void Setup() {
   sound_library_v2.init();
  }

  void SetNextAction(NextAction what, float when_sec) {
    time_base_ = millis();
    next_event_time_ = when_sec * 1000;
    next_action_ = what;
  }

  void PollNextAction() {
    if (millis() - time_base_ > next_event_time_) {
      switch (next_action_) {
        case NEXT_ACTION_NOTHING:
          break;
        case NEXT_ACTION_BLOW:
          // Clear lockup first so OFF_BLAST doesn't play endarm.
          SaberBase::SetLockup(SaberBase::LOCKUP_NONE);
          SaberBase::DoEndLockup();
          if (SFX_boom) {
            // Can't just use OFF_BLAST. Need to avoid EFFECT_BLAST from SaberBase::DoOff(),
            // otherwise boom doesn't get a chance to play as it tries 
            // to play a non-existant blaster.wav on the same player.
            Off(OFF_IDLE);
            SaberBase::DoEffect(EFFECT_BOOM, 0);
            PVLOG_NORMAL << "+++++ BOOM!! +++++\n";
          } else {
            Off(OFF_BLAST);  // uses blaster.wav instead of boom.
          }
          // Reset to idle smoothswings pair.
          ResetCurrentAlternative();
          armed_ = false;
          break;
      }
      next_action_ = NEXT_ACTION_NOTHING;
    }
  }

  void BeginArm() {
    SaberBase::SetLockup(SaberBase::LOCKUP_ARMED);
    armed_ = true;
    SaberBase::DoBeginLockup();
    // Switch to armed smoothswings and silent hum.wav in alt001 font folder.
    SaberBase::DoEffect(EFFECT_ALT_SOUND, 0.0, 1);
    PVLOG_NORMAL << "**** ARMED\n";
  }

  bool CountdownActive() const {
    return next_action_ == NEXT_ACTION_BLOW;
  }

  void Disarm() {
    armed_ = false;
    SaberBase::DoEffect(EFFECT_USER2, 0);
    SaberBase::DoEndLockup();
    SaberBase::SetLockup(SaberBase::LOCKUP_NONE);
    // Switch to disarmed smoothswings and normal hum.wav in alt000 font folder.
    SaberBase::DoEffect(EFFECT_ALT_SOUND, 0.0, 0);
    SetNextAction(NEXT_ACTION_NOTHING, 0);
    PVLOG_NORMAL << "**** DISARMED\n";
  }

  void Detonate(float boom_delay = DESTRUCT_TIMER_DURATION) {
    if (boom_delay > 0.0f) {
      if (SFX_destruct) {
        // End LOCKUP_ARMED first to skip playing endarm (NONE doesn't do end)
        SaberBase::SetLockup(SaberBase::LOCKUP_NONE);
        SaberBase::DoEndLockup();
        hybrid_font.PlayMonophonic(&SFX_destruct, &SFX_hum);
        boom_delay = hybrid_font.GetCurrentEffectLength();
      }
    }
    // Use WavLen<EFFECT_NONE> as the function to sync timing (TrDelayX<WavLen<EFFECT_NONE>>)
    SaberBase::DoEffect(EFFECT_DESTRUCT, 0);
    SetNextAction(NEXT_ACTION_BLOW, boom_delay);
  }

  void Loop() override {
    PropBase::Loop();
    if (track_player_ && !track_player_->isPlaying()) {
      PVLOG_NORMAL << "** Track ended\n";
      track_player_.Free();
    }
    DetectTwist();
    DetectSwing();
    DetectShake();
    PollNextAction();
    sound_library_.Poll(wav_player);
    if (wav_player && !wav_player->isPlaying()) wav_player.Free();
  }

  // Pull in parent's SetPreset, but turn the detonator on.
  void SetPreset(int preset_num, bool announce) override {
    PropBase::SetPreset(preset_num, announce);
    if (!SFX_poweron && !SaberBase::IsOn()) {
      On();
    }
  }

  void DetonatorOn() {
    armed_ = false;
    On();
  }

  void DetonatorOff() {
    // To avoid playing Disarm animation at Detonation,
    // use EFFECT_RETRACTION instead of InOut in blade style.
    if (CountdownActive()) { PVLOG_NORMAL << "**** TOO LATE!! RUN!!!\n"; return; }
    armed_ = false;
    // Reset to disarmed alt sound set.
    ResetCurrentAlternative();
    Off();
  }

  void FusorPreset() {
    if (fusor.angle1() < -M_PI / 6) {
      // Pointing DOWN
      previous_preset();
      PVLOG_NORMAL << "**** Previous preset\n";
    } else {
      // NOT Pointing DOWN
      next_preset();
      PVLOG_NORMAL << "**** Next preset\n";
    }
  }

  void SpokenBatteryLevel() {
    // Avoid weird battery readings when using USB
    if (battery_monitor.battery() < 0.5) {
      sound_library_.SayTheBatteryLevelIs();
      sound_library_.SayDisabled();
      return;
    }
    sound_library_.SayTheBatteryLevelIs();
    sound_library_.SayNumber(battery_monitor.battery_percent(), SAY_WHOLE);
    sound_library_.SayPercent();
    PVLOG_NORMAL << "Battery Percentage: " <<battery_monitor.battery_percent() << "%\n";
  }

  bool Event2(enum BUTTON button, EVENT event, uint32_t modifiers) override {
    switch (EVENTID(button, event, modifiers)) {

// TURN ON
      case EVENTID(BUTTON_POWER, EVENT_LATCH_ON, MODE_OFF):
        DetonatorOn();
        return true;

// TURN OFF
      case EVENTID(BUTTON_POWER, EVENT_LATCH_OFF, MODE_ON):
        DetonatorOff();
        return true;

// Change Preset / Start Countdown Timer
      case EVENTID(BUTTON_NONE, EVENT_TWIST, MODE_ON):
        if (CountdownActive()) { PVLOG_NORMAL << "**** TOO LATE!! RUN!!!\n"; return false; }
        if (armed_) {
          PVLOG_NORMAL << "**** Start Countdown Timer\n";
          Detonate();
        } else {
          FusorPreset();
        }
        return true;

// Arm / Disarm
      case EVENTID(BUTTON_NONE, EVENT_SWING, MODE_ON):
        if (CountdownActive()) { PVLOG_NORMAL << "**** TOO LATE!! RUN!!!\n"; return false; }
        if (!armed_) {
          BeginArm();
        } else {
          Disarm();
        }
        return true;

// Clash to Boom (only if Armed)
      case EVENTID(BUTTON_NONE, EVENT_CLASH, MODE_ON):
      case EVENTID(BUTTON_NONE, EVENT_STAB, MODE_ON):
        if (armed_) {
          Detonate(0);
        }
        return true;

// Battery Level
      case EVENTID(BUTTON_NONE, EVENT_SHAKE, MODE_ON):
        if (!armed_) {
#ifdef SPOKEN_BATTERY_LEVEL
          SpokenBatteryLevel();
#endif
          SaberBase::DoEffect(EFFECT_BATTERY_LEVEL, 0);
        }
        return true;

    }  // switch (EVENTID)
    return false;
  }  // Event2

  RefPtr<BufferedWavPlayer> wav_player;

private:
  NextAction next_action_       = NEXT_ACTION_NOTHING;
  uint32_t time_base_           = 0;            // from original detonator.h
  uint32_t next_event_time_     = 0;            // from original detonator.h
  bool armed_                   = false;        // once armed_, it can go boom with clash
  bool show_detonation_ = true;
}; // class DetonatorKrgen1Buttons

#endif // PROPS_DETONATOR_KRGEN1_BUTTONS_H