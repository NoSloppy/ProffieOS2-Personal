// detonator_CWS_buttons.h Rev 1

/* Created by Brian Conner for Civilized Weaponry Services, based on detonator_Oli_buttons.h by OlivierFlying747-8
  https://fredrik.hubbe.net/lightsaber/proffieos.html
  Copyright (c) 2016-2025 Fredrik Hubinette
  Copyright (c) 2026 Brian Conner with contributions by:
  Fredrik Hubinette aka profezzorn and OlivierFlying747-8
  In case of problems, you can find us at: https://crucible.hubbe.net where somebody will be there to help.
  Distributed under the terms of the GNU General Public License v3.
  https://www.gnu.org/licenses/

Additions: Mute, Quote playback with non-overlapping, Track Player, dedicated countdown timer sound, and more.

You can arm/disarm it or arm and make it detonate via clash for immediate detonation or via timer for delayed detonation.

If you want to use "stealth timer", your sound font should be setup for Alt Sounds with two different armhum.wav & hum.wav
Option 1: You can engage stealth timer while alt000/hum.wav is playing, you will then hear alt001/hum.wav (for a very silent timer).
Option 2: You can engage stealth timer while alt000/armhum.wav is playing, you will then hear alt001/armhum.wav (for a "not so silent" timer).

Once a timer is active, it can't be turned off and will go boom. Once armed and/or a timer is active, clash will make it go boom.

** Note for your button wiring: This detonator prop file uses POW, AUX & AUX2 buttons (BTN1, BTN2, and BTN3 pads on Proffieboard).

This detonator prop was created to be compatible with ProffieOS v8.x


Sounds used:
------------
This prop version REQUIRES a ProffieOS Voicepack V2 for some of the sounds to work.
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
poweron.wav
poweroff.wav
bgnarm.wav
armhum.wav (Countdown Timer sound)
endarm.wav
boom.wav
hum.wav (for regular idle/ON mode but not yet armed)
alt000/swingh.wav and swingl.wav
alt001/swingh.wav and swingl.wav
* Note on alt folders - alt000 are the hum and smoothswing sounds when disarmed. alt001 for when armed.

Optional sounds:
----------------
font.wav
quote.wav

Optional defines for your CONFIG_TOP section:
---------------------------------------------
#define DETONATOR_TIMER_DURATION 6.0         // default is 6 seconds.

==========================================================================================================================================================
==========================================================================================================================================================
---------------------------------------
      Button Controls Summary
---------------------------------------
Sliding Latch Switch                         - Applies / Kills battery power.
                                    Thermal Detonator defaults to ON mode when power applied.
                                    This will play poweron.wav.

--------- Anytime ON or OFF ---------
3x Click POW               - Play Quote
4x Click POW               - Start / Stop Track
4x Click and Hold POW      - Next Track (Starts playing next track if none currently playing)

--------- When OFF ---------
AUX Buttons (inside):
1x Click AUX               - Next Preset      // plays font.wav
1x Click AUX2              - Previous Preset  // plays font.wav

Hold AUX                   - Enter Volume menu
                               In Volume menu controls:
                               1x Click AUX    - Vol UP
                               1x Click AUX2   - Vol DOWN
                               Long Click AUX  - QuickMax
                               Long Click AUX2 - QuickMin
                               Hold AUX        - Save and Exit
Hold AUX2                  - Spoken Battery Level in percentage

POW (Red) Button:
1x Click or Swing          - Turn ON

--------- When ON and Disarmed ---------
1x Click or Swing          - Arm

--------- When ON and Armed ---------
1x Click or Swing          - Start Detonation Timer
                                This plays destruct.wav. The delay to Detonation is the sound file's duration.
                                If no destruct.wav exists, delay to Detonation is the user defined DETONATION_TIMER_DURATION,
                                and armhum continues until BOOM.
                                If not defined, the default Coundown Timer duration is 6 seconds.
2x Click                   - Disarm

Clash                      - Instantly detonate. Interrupts timer, resets everything, turns the detonator OFF.
==========================================================================================================================================================

---------------------------------------
      Button Controls Detailed
---------------------------------------
Sliding Latch Switch       - Applies / Kills battery power.
                               Thermal Detonator defaults to ON mode when power applied.
                               This will play poweron.wav.

AUX Buttons (Only used when OFF):
Next Preset                - 1x Click AUX (plays font.wav).
Previous Preset            - 1x Click AUX2 (plays font.wav).
Enter/Exit Volume Menu     - Hold AUX
                              In Volume menu controls:
                              1x Click AUX    - Vol UP
                              1x Click AUX2   - Vol DOWN
                              Long Click AUX  - QuickMax
                              Long Click AUX2 - QuickMin
Spoken Battery Level %     - Hold AUX2

POW (Red) Button:
Turn ON                    - 1x Click or Swing while OFF.

POW (Red) Button: (When ON)
Play Quote                  - 3x Click at anytime (plays quote.wav).
Start/Stop track            - 4x Click at anytime.
Next Track                  - 4x Click and Hold at anytime.
                                  * Note - Next Track starts playing next track if none currently playing.

Arm                         - 1x Click or Swing while Disarmed (plays bgnarm.wav followed by armhum.wav)
Disarm                      - 2x Click when Armed (plays endarm.wav)
Start Detonation Timer      - 1x Click or Swing when Armed.
                                This plays destruct.wav. The delay to Detonation is the sound file's duration.
                                If no destruct.wav exists, delay to Detonation is the user defined DETONATION_TIMER_DURATION,
                                and armhum continues until BOOM.
                                If not defined, the default Coundown Timer duration is 6 seconds.

Instantly Detonate          - Clash while Armed. Interrupts any countdown, resets everything, turns the detonator OFF.
*/

#ifndef PROPS_DETONATOR_CWS_BUTTONS_H
#define PROPS_DETONATOR_CWS_BUTTONS_H

#ifndef DETONATION_TIMER_DURATION
#define DETONATION_TIMER_DURATION 6.0f
#endif

#include "prop_base.h"
#include "../sound/sound_library.h"

#define PROP_TYPE DetonatorCWSButtons

EFFECT(destruct);  // for optional Countdown Timer sound. If not in font, armhum plays straight through to Detonation.

class DetonatorCWSButtons : public PROP_INHERIT_PREFIX PropBase {
public:
  DetonatorCWSButtons() : PropBase() {}
  const char* name() override { return "DetonatorCWSButtons"; }

  enum NextAction {
    NEXT_ACTION_NOTHING,
    // NEXT_ACTION_ARM,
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
        // case NEXT_ACTION_ARM:
        //   armed_ = true;
        //   break;
        case NEXT_ACTION_BLOW:
          // Clear lockup first so OFF_BLAST doesn't play endarm.
          SaberBase::SetLockup(SaberBase::LOCKUP_NONE);
          SaberBase::DoEndLockup();
          // Can't just uses OFF_BLAST. Need to avoid EFFECT_BLAST from SaberBase::DoOff(),
          // otherwise boom doesn't get a chance to play as it tries 
          // to play a non-existant blaster.wav on the same player.
          Off(OFF_IDLE);
          SaberBase::DoEffect(EFFECT_BOOM, 0);
          PVLOG_NORMAL << "+++++ BOOM!! +++++\n";
          // Reset to disarmed alt sound set.
          ResetCurrentAlternative();
          armed_ = false;
          break;
      }
      next_action_ = NEXT_ACTION_NOTHING;
    }
  }

  void BeginArm() {
    SaberBase::SetLockup(SaberBase::LOCKUP_ARMED);
    SaberBase::DoBeginLockup();
    // float len = hybrid_font.GetCurrentEffectLength();  // bgnarm.wav
    // Switch to armed smoothswings and silent hum.wav in alt001 font folder.
    SaberBase::DoEffect(EFFECT_ALT_SOUND, 0.0, 1);
    // SetNextAction(NEXT_ACTION_ARM, len);
    armed_ = true;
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

  void Detonate(float boom_delay = DETONATION_TIMER_DURATION) {
    if (boom_delay > 0.0f) {
      if (SFX_destruct) {
        // End LOCKUP_ARMED but skip playing endarm
        SaberBase::SetLockup(SaberBase::LOCKUP_NONE);
        SaberBase::DoEndLockup();
        hybrid_font.PlayMonophonic(&SFX_destruct, &SFX_hum);
        boom_delay = hybrid_font.GetCurrentEffectLength();
      }
    }
    // EFFECT_DESTRUCT used in blade style for countdown timer blade effect.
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
    PollNextAction();
    sound_library_.Poll(wav_player);
    if (wav_player && !wav_player->isPlaying()) wav_player.Free();
  }

  // Pull in parent's SetPreset, but turn the detonator on.
  void SetPreset(int preset_num, bool announce) override {
    PropBase::SetPreset(preset_num, announce);
    if (just_booted && !SaberBase::IsOn()) {
      just_booted = false;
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

// SA22C_VOLUME_MENU
  void EnterExitVolumeMenu() {
    if (!mode_volume_) {
      mode_volume_ = true;
      sound_library_.SayEnterVolumeMenu();
      PVLOG_DEBUG << "* Enter Volume Menu\n";
    } else {
      mode_volume_ = false;
      sound_library_.SayVolumeMenuEnd();
      PVLOG_DEBUG << "* Exit Volume Menu\n";
    }
  }

  void QuickMaxVolume() {
    dynamic_mixer.set_volume(max_volume_);
    PVLOG_DEBUG << "** Maximum Volume\n";
    sound_library_.SayMaximumVolume();
  }

  void QuickMinVolume() {
    dynamic_mixer.set_volume(min_volume_);
    PVLOG_DEBUG << "** Minimum Volume\n";
    sound_library_.SayMinimumVolume();
  }

  void VolumeUp() {
    PVLOG_DEBUG << "* Volume Up\n";
    if (dynamic_mixer.get_volume() < VOLUME) {
      dynamic_mixer.set_volume(std::min<int>(VOLUME + VOLUME * 0.1, dynamic_mixer.get_volume() + VOLUME * 0.1));
      sound_library_.SayVolumeUp();
      PVLOG_DEBUG << "* Volume Up - Current Volume: " << dynamic_mixer.get_volume() << "\n";
      SaberBase::DoEffect(EFFECT_VOLUME_LEVEL, 0);
    } else {
      sound_library_.SayMaximumVolume();
      PVLOG_DEBUG << "* Maximum Volume\n";
      SaberBase::DoEffect(EFFECT_VOLUME_LEVEL, 0);
    }
  }

  void VolumeDown() {
    PVLOG_DEBUG << "* Volume Down\n";
    if (dynamic_mixer.get_volume() > (0.1 * VOLUME)) {
      dynamic_mixer.set_volume(std::max<int>(VOLUME * 0.1, dynamic_mixer.get_volume() - VOLUME * 0.1));
      sound_library_.SayVolumeDown();
      PVLOG_DEBUG << "* Volume Down - Current Volume: " << dynamic_mixer.get_volume() << "\n";
      SaberBase::DoEffect(EFFECT_VOLUME_LEVEL, 0);
    } else {
      sound_library_.SayMinimumVolume();
      PVLOG_DEBUG << "* Minimum Volume\n";
      SaberBase::DoEffect(EFFECT_VOLUME_LEVEL, 0);
    }
  }

  void BatteryLevel() {
    // Avoid weird battery readings when using USB
    if (battery_monitor.battery() < 0.5) {
      sound_library_.SayTheBatteryLevelIs();
      sound_library_.SayDisabled();
      return;
    }
    SaberBase::DoEffect(EFFECT_BATTERY_LEVEL, 0);
    sound_library_.SayTheBatteryLevelIs();
    // Battery Level in Percent
    sound_library_.SayNumber(battery_monitor.battery_percent(), SAY_WHOLE);
    sound_library_.SayPercent();
    PVLOG_DEBUG << "** Battery Percentage: " <<battery_monitor.battery_percent() << "%\n** Battery Voltage: " << battery_monitor.battery() << " Volts\n";
  }

  void DoQuote() {
    if (SFX_quote) {
      if (GetWavPlayerPlaying(&SFX_quote)) return;  // Simple prevention of quote overlap
      hybrid_font.PlayCommon(&SFX_quote);
    }
  }


/* Track Player guts */
 bool chdir(const StringPiece dir) override {
    if (track_player_) {
      track_player_->Stop();
      track_player_.Free();
    }

    bool ret = PropBase::chdir(dir);
    track_[0] = 0;
    return ret;
  }

  bool PlayTrack() {
    if (!track_[0]) {
      if (!RunCommandAndFindNextSortedLine<128>(
              "list_current_tracks", nullptr, nullptr, track_, false)) {
        return false;
      }
    }

    PVLOG_NORMAL << "** Playing track = " << track_ << "\n";

    MountSDCard();
    EnableAmplifier();

    track_player_ = GetFreeWavPlayer();
    if (track_player_) {
      track_player_->Play(track_);
      return true;
    }

    return false;
  }

  void PlayStopTrack() {
    if (track_player_ && track_player_->isPlaying()) {
      track_player_->Stop();
      track_player_.Free();
      PVLOG_NORMAL << "** Track stopped\n";
      return;
    }

    if (track_player_) {
      track_player_.Free();
    }

    PlayTrack();
  }

  void NextTrack() {
    // Hot switch: stop the current track first.
    if (track_player_ && track_player_->isPlaying()) {
      track_player_->Stop();
      track_player_.Free();
    }

    char next_track[128];
    next_track[0] = 0;

    if (!RunCommandAndFindNextSortedLine<128>(
            "list_current_tracks", nullptr, track_, next_track, false)) {
      if (!RunCommandAndFindNextSortedLine<128>(
              "list_current_tracks", nullptr, nullptr, next_track, false)) {
        return;
      }
    }

    strcpy(track_, next_track);

    PVLOG_NORMAL << "** NextTrack: " << track_ << "\n";

    PlayTrack();
  }

bool Parse(const char *cmd, const char* arg) override {
    if (PropBase::Parse(cmd, arg)) return true;

    if (!strcmp(cmd, "list_current_tracks")) {
      LOCK_SD(true);
      for (const char* dir = current_directory;
           dir;
           dir = next_current_directory(dir)) {
        PathHelper path(dir, "tracks");
        ListTracks(path);
      }
      LOCK_SD(false);
      return true;
    }
    return false;
  }
/* Track Player guts */


  bool Event2(enum BUTTON button, EVENT event, uint32_t modifiers) override {
    switch (EVENTID(button, event, modifiers)) {

/*--------------------------- Anytime ON or OFF ---------------------------*/

// Quote
      case EVENTID(BUTTON_POWER, EVENT_THIRD_SAVED_CLICK_SHORT, MODE_OFF):
      case EVENTID(BUTTON_POWER, EVENT_THIRD_SAVED_CLICK_SHORT, MODE_ON):
        DoQuote();
        return true;

// Start / Stop Current Track
      case EVENTID(BUTTON_POWER, EVENT_FOURTH_SAVED_CLICK_SHORT, MODE_OFF):
      case EVENTID(BUTTON_POWER, EVENT_FOURTH_SAVED_CLICK_SHORT, MODE_ON):
        PlayStopTrack();
        return true;

// Next Track (Starts playing next track if none currently playing)
      case EVENTID(BUTTON_POWER, EVENT_FOURTH_HELD_MEDIUM, MODE_OFF):
      case EVENTID(BUTTON_POWER, EVENT_FOURTH_HELD_MEDIUM, MODE_ON):
        NextTrack();
        return true;

/*--------------------------- When OFF ---------------------------*/

// Next Preset / Volume UP
      case EVENTID(BUTTON_AUX, EVENT_CLICK_SHORT, MODE_OFF):
        if (!mode_volume_) {
          next_preset();
        } else {
          VolumeUp();
        }
        return true;

// Previous Preset or Volume DOWN
      case EVENTID(BUTTON_AUX2, EVENT_FIRST_CLICK_SHORT, MODE_OFF):
        if (!mode_volume_) {
          previous_preset();
        } else {
          VolumeDown();
        }
        return true;

// Enter / Exit Volume Menu
      case EVENTID(BUTTON_AUX, EVENT_FIRST_HELD_MEDIUM, MODE_OFF):
        EnterExitVolumeMenu();
        return true;

// QuickMax Volume
      case EVENTID(BUTTON_AUX, EVENT_FIRST_CLICK_LONG, MODE_OFF):
        if (mode_volume_) QuickMaxVolume();
        return true;

// QuickMin Volume
      case EVENTID(BUTTON_AUX2, EVENT_FIRST_CLICK_LONG, MODE_OFF):
        if (mode_volume_) QuickMinVolume();
        return true;

// Spoken Battery Level in Percentage
      case EVENTID(BUTTON_AUX2, EVENT_FIRST_HELD_MEDIUM, MODE_OFF):
        if (!mode_volume_) BatteryLevel();
        return true;

// Turn ON
      case EVENTID(BUTTON_POWER, EVENT_FIRST_SAVED_CLICK_SHORT, MODE_OFF):
      case EVENTID(BUTTON_NONE, EVENT_SWING, MODE_OFF):
        if (!mode_volume_) DetonatorOn();
        return true;

/*--------------------------- When ON ---------------------------*/

// Power Off
      case EVENTID(BUTTON_POWER, EVENT_FIRST_HELD_MEDIUM, MODE_ON):
        DetonatorOff();
        return true;

// Arm / Start Timer
      case EVENTID(BUTTON_POWER, EVENT_FIRST_SAVED_CLICK_SHORT, MODE_ON):
      case EVENTID(BUTTON_NONE, EVENT_SWING, MODE_ON):
        if (!mode_volume_) {
          if (!armed_) {
            BeginArm();
          } else {
            if (CountdownActive()) { PVLOG_NORMAL << "**** TOO LATE!! RUN!!!\n"; return false; }
            PVLOG_NORMAL << "**** Start Countdown Timer\n";
            Detonate();
          }
        }
        return true;

// Disarm
      case EVENTID(BUTTON_POWER, EVENT_SECOND_SAVED_CLICK_SHORT, MODE_ON):
        if (CountdownActive()) { PVLOG_NORMAL << "**** TOO LATE!! RUN!!!\n"; return false; }
        if (armed_) Disarm();
        return true;

// Clash to Boom (only if Armed)
      case EVENTID(BUTTON_NONE, EVENT_CLASH, MODE_ON):
      case EVENTID(BUTTON_NONE, EVENT_STAB, MODE_ON):
        if (armed_) Detonate(0);
        return true;

    }  // switch (EVENTID)
    return false;
  }  // Event2

  RefPtr<BufferedWavPlayer> wav_player;
  RefPtr<BufferedWavPlayer> track_player_;
  char track_[128] = "";

private:
  NextAction next_action_   = NEXT_ACTION_NOTHING;
  uint32_t time_base_       = 0;
  uint32_t next_event_time_ = 0;
  bool armed_               = false;
  bool mode_volume_         = false;
  bool just_booted          = true;
  const int max_volume_     = VOLUME;
  const int min_volume_     = VOLUME * 0.1;

}; // class DetonatorCWSButtons

#endif // PROPS_DETONATOR_CWS_BUTTONS_H
