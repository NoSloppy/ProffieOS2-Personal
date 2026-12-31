//KR_TD_configBC_saberTest.h
    // To avoid playing Disarm animation at Detonation,
    // use EFFECT_RETRACTION instead of InOut in blade style.


#ifdef CONFIG_TOP
#include "proffieboard_config.h"  // Be sure to choose the correct Proffieboard Version in Arduino menu Tools>Board
#define NUM_BLADES 4
#define NUM_BUTTONS 2
#define VOLUME 100
const unsigned int maxLedsPerStrip = 144;
#define CLASH_THRESHOLD_G 2.0
#define MOUNT_SD_SETTING

/* Optional defines - add or remove comment slashes( // ) at the line beginning to activate/deactivate
------------------------------------------------------------------------------------------------------*/
#define DESTRUCT_TIMER_DURATION 6.0 // If destruct.wav is used, timer uses the wav file duration instead.
                                    // If this is not actively defined, the default is 6 seconds.
#define SPOKEN_BATTERY_LEVEL        // Use to have battery level spoken (uses Voicepack sound files). If not defined, High/Mid/Low LED meter only.
// #define ENABLE_GESTURES          // Enables Twist and Swing gestures for hybrid use along with buttons. For use on Gen 2 TDs.

#endif

#ifdef CONFIG_PROP
// #include "../props/detonator_KRgen1_buttons.h"  // Use for Gen 1 TDs
#include "../props/detonator_KRgen2_buttons.h"     // Use for Gen 2 TDs
#endif

#ifdef CONFIG_PRESETS
Preset presets[] = {


{ "Boushh;ProffieOS_V2_Voicepack_C-3PO/common", "",  // Place tracks in a tracks folder inside font or common folder

/* Side Strips */
  StylePtr<Layers<
    /* Idle */
    Pulsing<Cyan,Black,1400>,
    /* Armed */
    LockupL<Cylon<Blue,20,5,Red,20,20,1>,Black,Int<32768>,Int<32768>,Int<32768>>,
    /* Begin Arm */
    TransitionEffectL<TrConcat<TrInstant,Layers<Black,Strobe<Black,Red,15,30>>,TrDelay<319>>,EFFECT_LOCKUP_BEGIN>,
    /* Countdown Timer = EFFECT_DESTRUCT */
    TransitionEffectL<TrConcat<TrInstant,Blinking<Red,Black,200,500>,TrDelayX<WavLen<>>>,EFFECT_DESTRUCT>,
    /* Disarm = EFFECT_USER2 */
    TransitionEffectL<TrConcat<TrInstant,Red,TrSmoothFade<420>,Black,TrInstant,Red,TrDelay<100>,Black,TrDelay<100>,Red,TrFade<700>,Black,TrInstant>,EFFECT_USER2>,
    /* On / Off */
    InOutTrL<TrInstant,TrInstant>
  >>(),

/* 3 LEDs */
  StylePtr<Layers<
    /* Idle */
    TransitionLoop<Black,TrConcat<TrInstant,AlphaL<Rgb<255,170,80>,LinearSectionF<Int<5461>,Int<10922>>>,TrDelay<424>,AlphaL<Rgb<255,170,80>,LinearSectionF<Int<16384>,Int<10922>>>,TrDelay<423>,AlphaL<Rgb<255,170,80>,LinearSectionF<Int<27307>,Int<10922>>>,TrDelay<423>>>,
    /* Armed */
    LockupL<Pulsing<Rgb<255,170,80>,Black,755>,Black,Int<32768>,Int<32768>,Int<32768>>,
    /* Begin Arm */
    TransitionEffectL<TrConcat<TrInstant,Layers<Black,AlphaL<Strobe<Black,Rgb<255,170,80>,15,30>,LayerFunctions<LinearSectionF<Int<16384>,Int<10922>>,LinearSectionF<Int<5461>,Int<10922>>>>>,TrDelay<319>>,EFFECT_LOCKUP_BEGIN>,
    /* Countdown Timer = EFFECT_DESTRUCT */
    TransitionEffectL<TrConcat<TrInstant,Mix<Trigger<EFFECT_DESTRUCT,WavLen<>,Int<1>,Int<1>>,Pulsing<Rgb<255,170,80>,Black,1000>,Pulsing<Rgb<255,170,80>,Black,500>,Strobe<Black,Rgb<255,170,80>,15,30>>,TrDelayX<WavLen<>>>,EFFECT_DESTRUCT>,
    /* Disarm = EFFECT_USER2 */
    TransitionEffectL<TrConcat<TrInstant,Layers<Black,AlphaL<Rgb<255,170,80>,LinearSectionF<Int<27307>,Int<10922>>>>,TrDelay<100>,Black,TrDelay<40>,Layers<Black,AlphaL<Rgb<255,170,80>,LinearSectionF<Int<16384>,Int<10922>>>>,TrDelay<100>,Black,TrDelay<40>,Layers<Black,AlphaL<Rgb<255,170,80>,LinearSectionF<Int<5461>,Int<10922>>>>,TrDelay<100>,Black,TrDelay<40>,Layers<Black,AlphaL<Rgb<255,170,80>,LayerFunctions<LinearSectionF<Int<16384>,Int<10922>>,LinearSectionF<Int<5461>,Int<10922>>>>>,TrDelay<100>,Black,TrDelay<100>,Layers<Black,AlphaL<Rgb<255,170,80>,LayerFunctions<LinearSectionF<Int<16384>,Int<10922>>,LinearSectionF<Int<5461>,Int<10922>>>>>,TrFade<700>,Black,TrInstant>,EFFECT_USER2>,
    /* On / Off */
    InOutTrL<TrConcat<TrInstant,Layers<Black,AlphaL<Rgb<255,170,80>,LayerFunctions<LinearSectionF<Int<16384>,Int<10922>>,LinearSectionF<Int<5461>,Int<10922>>>>>,TrDelay<395>,TrFade<100>>,TrInstant>,
    /* Poweroff */
    TransitionEffectL<TrConcat<TrInstant,Layers<Black,AlphaL<Strobe<Black,Rgb<255,170,80>,15,30>,LayerFunctions<LinearSectionF<Int<16384>,Int<10922>>,LinearSectionF<Int<5461>,Int<10922>>>>>,TrDelay<300>,Black,TrDelay<150>,Layers<Black,AlphaL<Rgb<255,170,80>,LayerFunctions<LinearSectionF<Int<16384>,Int<10922>>,LinearSectionF<Int<5461>,Int<10922>>>>>,TrFade<700>,Black,TrInstant>,EFFECT_RETRACTION>,
    /* Explosion */
    TransitionEffectL<TrConcat<TrInstant,Black,TrDelay<60>,Rgb<255,170,80>,TrDelay<150>,Black,TrDelay<25>,Rgb<255,170,80>,TrBoing<250,2>,Black,TrDelay<50>,Rgb<255,170,80>,TrDelay<300>,TrSmoothFade<1000>,Strobe<Rgb<255,170,80>,Black,15,35>,TrSmoothFade<2000>,Black,TrInstant>,EFFECT_BOOM>,
    /* Battery Level */
    TransitionEffectL<TrConcat<TrExtend<1000,TrFade<250>>,Mix<BatteryLevel,Red,Green>,TrFade<1000>>,EFFECT_BATTERY_LEVEL>
  >>(),

/* Red Button */
  StylePtr<Layers<
    /* Idle */
    Red,
    /* Armed */
    LockupL<Blinking<Layers<Black,AlphaL<Red,LinearSectionF<Int<8192>,Int<16384>>>>,Layers<AlphaL<Black,LinearSectionF<Int<8192>,Int<16384>>>,AlphaL<Red,LinearSectionF<Int<24576>,Int<16384>>>>,755,500>,Black,Int<32768>,Int<32768>,Int<32768>>,
    /* Begin Arm */
    TransitionEffectL<TrConcat<TrInstant,Layers<Black,Strobe<Black,Red,15,30>>,TrDelay<319>>,EFFECT_LOCKUP_BEGIN>,
    /* Countdown Timer = EFFECT_DESTRUCT */
    TransitionEffectL<TrConcat<TrInstant,Blinking<Red,Black,200,500>,TrDelayX<WavLen<>>>,EFFECT_DESTRUCT>,
    /* Disarm = EFFECT_USER2 */
    TransitionEffectL<TrConcat<TrInstant,Red,TrSmoothFade<420>,Black,TrInstant,Red,TrDelay<100>,Black,TrDelay<100>,Red,TrFade<700>,Black,TrInstant>,EFFECT_USER2>,
    /* On / Off */
    InOutTrL<TrInstant,TrInstant>
  >>(),

/* Vibration */
  StylePtr<Layers<
    /* Idle */
    TransitionLoop<Black,TrConcat<TrInstant,Mix<Int<24576>,White,Black>,TrDelay<212>,Black,TrDelay<212>,Mix<Int<24576>,White,Black>,TrDelay<211>,Black,TrDelay<212>,Mix<Int<24576>,White,Black>,TrDelay<211>,Black,TrDelay<212>>>,
    /* Armed */
    LockupL<TransitionLoop<Black,TrConcat<TrInstant,Black,TrDelay<100>,Mix<Int<24576>,White,Black>,TrDelay<100>>>,Black,Int<32768>,Int<32768>,Int<32768>>,
    /* Begin Arm */
    TransitionEffectL<TrConcat<TrInstant,Mix<Int<16384>,White,Black>,TrFade<200>>,EFFECT_LOCKUP_BEGIN>,
    /* Countdown Timer = EFFECT_DESTRUCT */
    TransitionEffectL<TrConcat<TrInstant,Blinking<Mix<Int<16384>,White,Black>,Black,400,400>,TrDelayX<Percentage<WavLen<>,50>>,Blinking<Mix<Int<9000>,White,Black>,Black,250,400>,TrDelayX<Percentage<WavLen<>,25>>,Blinking<Mix<Int<3000>,White,Black>,Black,100,400>,TrDelayX<Percentage<WavLen<>,25>>>,EFFECT_DESTRUCT>,
    /* Disarm = EFFECT_USER2 */
    TransitionEffectL<TrConcat<TrInstant,Black,TrDelay<445>,Mix<Int<16384>,White,Black>,TrFade<400>>,EFFECT_USER2>,
    /* On / Off */
    InOutTrL<TrConcat<TrInstant,Mix<Int<16384>,White,Black>,TrFade<300>>,TrConcat<TrInstant,Black,TrDelay<50>,Mix<Int<16384>,White,Black>,TrDelay<100>,Black,TrDelay<50>,Mix<Int<16384>,White,Black>,TrFade<500>>>,
    /* Explosion */
    TransitionEffectL<TrConcat<TrInstant,Black,TrDelay<60>,White,TrDelay<150>,Black,TrDelay<25>,White,TrBoing<500,4>,Black,TrInstant,BlinkingX<White,Black,Scale<RandomBlinkF<Int<30000>>,Int<100>,Int<300>>,Int<300>>,TrSmoothFade<3500>,Black,TrInstant>,EFFECT_BOOM>
  >>(),
"boushh"},

{ "DroidPop;ProffieOS_V2_Voicepack_C-3PO/common", "",  // Place tracks in a tracks folder inside font or common folder

/* Side Strips */
  StylePtr<Layers<
    /* Idle */
    Pulsing<Green,Black,1400>,
    /* Armed */
    LockupL<Cylon<Blue,20,5,Red,20,20,1>,Black,Int<32768>,Int<32768>,Int<32768>>,
    /* Begin Arm */
    TransitionEffectL<TrConcat<TrInstant,Layers<Black,Strobe<Black,Red,15,30>>,TrDelay<319>>,EFFECT_LOCKUP_BEGIN>,
    /* Countdown Timer = EFFECT_DESTRUCT */
    TransitionEffectL<TrConcat<TrInstant,Blinking<Red,Black,200,500>,TrDelayX<WavLen<>>>,EFFECT_DESTRUCT>,
    /* Disarm = EFFECT_USER2 */
    TransitionEffectL<TrConcat<TrInstant,Red,TrSmoothFade<420>,Black,TrInstant,Red,TrDelay<100>,Black,TrDelay<100>,Red,TrFade<700>,Black,TrInstant>,EFFECT_USER2>,
    /* On / Off */
    InOutTrL<TrInstant,TrInstant>
  >>(),

/* 3 LEDs */
  StylePtr<Layers<
    /* Idle */
    TransitionLoop<Black,TrConcat<TrInstant,AlphaL<Cyan,LinearSectionF<Int<5461>,Int<10922>>>,TrDelay<424>,AlphaL<Cyan,LinearSectionF<Int<16384>,Int<10922>>>,TrDelay<423>,AlphaL<Cyan,LinearSectionF<Int<27307>,Int<10922>>>,TrDelay<423>>>,
    /* Armed */
    LockupL<TransitionLoop<Black,TrConcat<TrInstant,AlphaL<Cyan,LinearSectionF<Int<5461>,Int<10922>>>,TrDelay<100>,AlphaL<Cyan,LinearSectionF<Int<16384>,Int<10922>>>,TrDelay<100>,AlphaL<Cyan,LinearSectionF<Int<27307>,Int<10922>>>,TrDelay<100>>>,Black,Int<32768>,Int<32768>,Int<32768>>,
    /* Begin Arm */
    TransitionEffectL<TrConcat<TrInstant,Layers<Black,AlphaL<Strobe<Black,White,15,30>,LayerFunctions<LinearSectionF<Int<16384>,Int<10922>>,LinearSectionF<Int<5461>,Int<10922>>>>>,TrDelay<319>>,EFFECT_LOCKUP_BEGIN>,
    /* Countdown Timer = EFFECT_DESTRUCT */
    TransitionEffectL<TrConcat<TrInstant,Blinking<Layers<
      AlphaL<Cyan,LinearSectionF<Int<16384>,Int<10922>>>,
      AlphaL<Black,LayerFunctions<LinearSectionF<Int<27307>,Int<10922>>,LinearSectionF<Int<5461>,Int<10922>>>>>,AlphaL<Blue,LayerFunctions<LinearSectionF<Int<27307>,Int<10922>>,LinearSectionF<Int<16384>,Int<10922>>,LinearSectionF<Int<5461>,Int<10922>>>>,400,400>,TrDelayX<Percentage<WavLen<>,70>>,Black,TrFadeX<Percentage<WavLen<>,15>>,Strobe<DodgerBlue,Black,15,100>,TrDelayX<Percentage<WavLen<>,15>>>,EFFECT_DESTRUCT>,
    /* Disarm = EFFECT_USER2 */
    TransitionEffectL<TrConcat<TrInstant,Layers<Black,AlphaL<Red,LinearSectionF<Int<27307>,Int<10922>>>>,TrDelay<100>,Black,TrDelay<40>,Layers<Black,AlphaL<Yellow,LinearSectionF<Int<16384>,Int<10922>>>>,TrDelay<100>,Black,TrDelay<40>,Layers<Black,AlphaL<Green,LinearSectionF<Int<5461>,Int<10922>>>>,TrDelay<100>,Black,TrDelay<40>,Layers<Black,AlphaL<White,LayerFunctions<LinearSectionF<Int<16384>,Int<10922>>,LinearSectionF<Int<5461>,Int<10922>>>>>,TrDelay<100>,Black,TrDelay<100>,Layers<Black,AlphaL<White,LayerFunctions<LinearSectionF<Int<16384>,Int<10922>>,LinearSectionF<Int<5461>,Int<10922>>>>>,TrFade<700>,Black,TrInstant>,EFFECT_USER2>,
    /* On / Off */
    InOutTrL<TrConcat<TrInstant,Layers<Black,AlphaL<White,LayerFunctions<LinearSectionF<Int<16384>,Int<10922>>,LinearSectionF<Int<5461>,Int<10922>>>>>,TrDelay<395>,TrFade<100>>,TrInstant>,
    /* Poweroff */
    TransitionEffectL<TrConcat<TrInstant,Layers<Black,AlphaL<Strobe<Black,White,15,30>,LayerFunctions<LinearSectionF<Int<16384>,Int<10922>>,LinearSectionF<Int<5461>,Int<10922>>>>>,TrDelay<300>,Black,TrDelay<150>,Layers<Black,AlphaL<White,LayerFunctions<LinearSectionF<Int<16384>,Int<10922>>,LinearSectionF<Int<5461>,Int<10922>>>>>,TrFade<700>,Black,TrInstant>,EFFECT_RETRACTION>,
    /* Explosion */
    TransitionEffectL<TrConcat<TrInstant,Black,TrDelay<60>,White,TrDelay<150>,Black,TrDelay<25>,RandomBlink<10000,Cyan>,TrBoing<500,4>,Black,TrInstant,Mix<Sin<Int<200>>,RandomBlink<10000,ElectricViolet>,Strobe<RandomBlink<10000,Cyan>,Black,15,35>,Blue>,TrSmoothFade<2000>,Black,TrInstant>,EFFECT_BOOM>,
    /* Battery Level */
    TransitionEffectL<TrConcat<TrExtend<1000,TrFade<250>>,Mix<BatteryLevel,Red,Green>,TrFade<1000>>,EFFECT_BATTERY_LEVEL>
  >>(),

/* Red Button */
  StylePtr<Layers<
    /* Idle */
    Red,
    /* Armed */
    LockupL<Blinking<Layers<Black,AlphaL<Red,LinearSectionF<Int<8192>,Int<16384>>>>,Layers<AlphaL<Black,LinearSectionF<Int<8192>,Int<16384>>>,AlphaL<Red,LinearSectionF<Int<24576>,Int<16384>>>>,755,500>,Black,Int<32768>,Int<32768>,Int<32768>>,
    /* Begin Arm */
    TransitionEffectL<TrConcat<TrInstant,Layers<Black,Strobe<Black,Red,15,30>>,TrDelay<319>>,EFFECT_LOCKUP_BEGIN>,
    /* Countdown Timer = EFFECT_DESTRUCT */
    TransitionEffectL<TrConcat<TrInstant,Blinking<Red,Black,200,500>,TrDelayX<WavLen<>>>,EFFECT_DESTRUCT>,
    /* Disarm = EFFECT_USER2 */
    TransitionEffectL<TrConcat<TrInstant,Red,TrSmoothFade<420>,Black,TrInstant,Red,TrDelay<100>,Black,TrDelay<100>,Red,TrFade<700>,Black,TrInstant>,EFFECT_USER2>,
    /* On / Off */
    InOutTrL<TrInstant,TrInstant>
  >>(),

/* Vibration */
  StylePtr<Layers<
    /* Idle */
    TransitionLoop<Black,TrConcat<TrFade<450>,Mix<Int<20000>,White,Black>,TrFade<700>,Black,TrDelay<359>>>,
    /* Armed */
    LockupL<TransitionLoop<Black,TrConcat<TrInstant,Black,TrDelay<100>,Mix<Int<24576>,White,Black>,TrDelay<100>>>,Black,Int<32768>,Int<32768>,Int<32768>>,
    /* Begin Arm */
    TransitionEffectL<TrConcat<TrInstant,Mix<Int<16384>,White,Black>,TrFade<200>>,EFFECT_LOCKUP_BEGIN>,
    /* Countdown Timer = EFFECT_DESTRUCT */
    TransitionEffectL<TrConcat<TrInstant,Blinking<Mix<Int<16384>,White,Black>,Black,400,400>,TrDelayX<Percentage<WavLen<>,50>>,Blinking<Mix<Int<9000>,White,Black>,Black,250,400>,TrDelayX<Percentage<WavLen<>,25>>,Blinking<Mix<Int<3000>,White,Black>,Black,100,400>,TrDelayX<Percentage<WavLen<>,25>>>,EFFECT_DESTRUCT>,
    /* Disarm = EFFECT_USER2 */
    TransitionEffectL<TrConcat<TrInstant,Black,TrDelay<445>,Mix<Int<16384>,White,Black>,TrFade<400>>,EFFECT_USER2>,
    /* On / Off */
    InOutTrL<TrConcat<TrInstant,Mix<Int<16384>,White,Black>,TrFade<300>>,TrConcat<TrInstant,Black,TrDelay<50>,Mix<Int<16384>,White,Black>,TrDelay<100>,Black,TrDelay<50>,Mix<Int<16384>,White,Black>,TrFade<500>>>,
    /* Explosion */
    TransitionEffectL<TrConcat<TrInstant,Black,TrDelay<60>,White,TrDelay<150>,Black,TrDelay<25>,White,TrBoing<500,4>,Black,TrInstant,BlinkingX<White,Black,Scale<RandomBlinkF<Int<30000>>,Int<100>,Int<300>>,Int<300>>,TrSmoothFade<3500>,Black,TrInstant>,EFFECT_BOOM>
  >>(),
"droid\npopper"},

{ "BargainingChip;ProffieOS_V2_Voicepack_Rebel_Leia/common", "",  // Place tracks in a tracks folder inside font or common folder

/* Side Strips */
  StylePtr<Layers<
    /* Idle */
    Pulsing<Cyan,Black,1400>,
    /* Armed */
    LockupL<Cylon<Blue,20,5,Red,20,20,1>,Black,Int<32768>,Int<32768>,Int<32768>>,
    /* Begin Arm */
    TransitionEffectL<TrConcat<TrInstant,Layers<Black,Strobe<Black,Red,15,30>>,TrDelay<319>>,EFFECT_LOCKUP_BEGIN>,
    /* Countdown Timer = EFFECT_DESTRUCT */
    TransitionEffectL<TrConcat<TrInstant,Blinking<Red,Black,200,500>,TrDelayX<WavLen<>>>,EFFECT_DESTRUCT>,
    /* Disarm = EFFECT_USER2 */
    TransitionEffectL<TrConcat<TrInstant,Red,TrSmoothFade<420>,Black,TrInstant,Red,TrDelay<100>,Black,TrDelay<100>,Red,TrFade<700>,Black,TrInstant>,EFFECT_USER2>,
    /* On / Off */
    InOutTrL<TrInstant,TrInstant>
  >>(),

/* 3 LEDs */
  StylePtr<Layers<
    /* Idle */
    TransitionLoop<Black,TrConcat<TrInstant,AlphaL<Rgb<255,170,80>,LinearSectionF<Int<5461>,Int<10922>>>,TrDelay<424>,AlphaL<Rgb<255,170,80>,LinearSectionF<Int<16384>,Int<10922>>>,TrDelay<423>,AlphaL<Rgb<255,170,80>,LinearSectionF<Int<27307>,Int<10922>>>,TrDelay<423>>>,
    /* Armed */
    LockupL<Pulsing<Rgb<255,170,80>,Black,755>,Black,Int<32768>,Int<32768>,Int<32768>>,
    /* Begin Arm */
    TransitionEffectL<TrConcat<TrInstant,Layers<Black,AlphaL<Strobe<Black,Rgb<255,170,80>,15,30>,LayerFunctions<LinearSectionF<Int<16384>,Int<10922>>,LinearSectionF<Int<5461>,Int<10922>>>>>,TrDelay<319>>,EFFECT_LOCKUP_BEGIN>,
    /* Countdown Timer = EFFECT_DESTRUCT */
    TransitionEffectL<TrConcat<TrInstant,Mix<Trigger<EFFECT_DESTRUCT,WavLen<>,Int<1>,Int<1>>,Pulsing<Rgb<255,170,80>,Black,1000>,Pulsing<Rgb<255,170,80>,Black,500>,Strobe<Black,Rgb<255,170,80>,15,30>>,TrDelayX<WavLen<>>>,EFFECT_DESTRUCT>,
    /* Disarm = EFFECT_USER2 */
    TransitionEffectL<TrConcat<TrInstant,Layers<Black,AlphaL<Rgb<255,170,80>,LinearSectionF<Int<27307>,Int<10922>>>>,TrDelay<100>,Black,TrDelay<40>,Layers<Black,AlphaL<Rgb<255,170,80>,LinearSectionF<Int<16384>,Int<10922>>>>,TrDelay<100>,Black,TrDelay<40>,Layers<Black,AlphaL<Rgb<255,170,80>,LinearSectionF<Int<5461>,Int<10922>>>>,TrDelay<100>,Black,TrDelay<40>,Layers<Black,AlphaL<Rgb<255,170,80>,LayerFunctions<LinearSectionF<Int<16384>,Int<10922>>,LinearSectionF<Int<5461>,Int<10922>>>>>,TrDelay<100>,Black,TrDelay<100>,Layers<Black,AlphaL<Rgb<255,170,80>,LayerFunctions<LinearSectionF<Int<16384>,Int<10922>>,LinearSectionF<Int<5461>,Int<10922>>>>>,TrFade<700>,Black,TrInstant>,EFFECT_USER2>,
    /* On / Off */
    InOutTrL<TrConcat<TrInstant,Layers<Black,AlphaL<Rgb<255,170,80>,LayerFunctions<LinearSectionF<Int<16384>,Int<10922>>,LinearSectionF<Int<5461>,Int<10922>>>>>,TrDelay<395>,TrFade<100>>,TrInstant>,
    /* Poweroff */
    TransitionEffectL<TrConcat<TrInstant,Layers<Black,AlphaL<Strobe<Black,Rgb<255,170,80>,15,30>,LayerFunctions<LinearSectionF<Int<16384>,Int<10922>>,LinearSectionF<Int<5461>,Int<10922>>>>>,TrDelay<300>,Black,TrDelay<150>,Layers<Black,AlphaL<Rgb<255,170,80>,LayerFunctions<LinearSectionF<Int<16384>,Int<10922>>,LinearSectionF<Int<5461>,Int<10922>>>>>,TrFade<700>,Black,TrInstant>,EFFECT_RETRACTION>,
    /* Explosion */
    TransitionEffectL<TrConcat<TrInstant,Black,TrDelay<60>,Rgb<255,170,80>,TrDelay<150>,Black,TrDelay<25>,Rgb<255,170,80>,TrBoing<250,2>,Black,TrDelay<50>,Rgb<255,170,80>,TrDelay<300>,TrSmoothFade<1000>,Strobe<Rgb<255,170,80>,Black,15,35>,TrSmoothFade<2000>,Black,TrInstant>,EFFECT_BOOM>,
    /* Battery Level */
    TransitionEffectL<TrConcat<TrExtend<1000,TrFade<250>>,Mix<BatteryLevel,Red,Green>,TrFade<1000>>,EFFECT_BATTERY_LEVEL>
  >>(),

/* Red Button */
  StylePtr<Layers<
    /* Idle */
    Red,
    /* Armed */
    LockupL<Blinking<Layers<Black,AlphaL<Red,LinearSectionF<Int<8192>,Int<16384>>>>,Layers<AlphaL<Black,LinearSectionF<Int<8192>,Int<16384>>>,AlphaL<Red,LinearSectionF<Int<24576>,Int<16384>>>>,755,500>,Black,Int<32768>,Int<32768>,Int<32768>>,
    /* Begin Arm */
    TransitionEffectL<TrConcat<TrInstant,Layers<Black,Strobe<Black,Red,15,30>>,TrDelay<319>>,EFFECT_LOCKUP_BEGIN>,
    /* Countdown Timer = EFFECT_DESTRUCT */
    TransitionEffectL<TrConcat<TrInstant,Blinking<Red,Black,200,500>,TrDelayX<WavLen<>>>,EFFECT_DESTRUCT>,
    /* Disarm = EFFECT_USER2 */
    TransitionEffectL<TrConcat<TrInstant,Red,TrSmoothFade<420>,Black,TrInstant,Red,TrDelay<100>,Black,TrDelay<100>,Red,TrFade<700>,Black,TrInstant>,EFFECT_USER2>,
    /* On / Off */
    InOutTrL<TrInstant,TrInstant>
  >>(),

/* Vibration */
  StylePtr<Layers<
    /* Idle */
    TransitionLoop<Black,TrConcat<TrInstant,Mix<Int<24576>,White,Black>,TrDelay<212>,Black,TrDelay<212>,Mix<Int<24576>,White,Black>,TrDelay<211>,Black,TrDelay<212>,Mix<Int<24576>,White,Black>,TrDelay<211>,Black,TrDelay<212>>>,
    /* Armed */
    LockupL<TransitionLoop<Black,TrConcat<TrInstant,Black,TrDelay<100>,Mix<Int<24576>,White,Black>,TrDelay<100>>>,Black,Int<32768>,Int<32768>,Int<32768>>,
    /* Begin Arm */
    TransitionEffectL<TrConcat<TrInstant,Mix<Int<16384>,White,Black>,TrFade<200>>,EFFECT_LOCKUP_BEGIN>,
    /* Countdown Timer = EFFECT_DESTRUCT */
    TransitionEffectL<TrConcat<TrInstant,Blinking<Mix<Int<16384>,White,Black>,Black,400,400>,TrDelayX<Percentage<WavLen<>,50>>,Blinking<Mix<Int<9000>,White,Black>,Black,250,400>,TrDelayX<Percentage<WavLen<>,25>>,Blinking<Mix<Int<3000>,White,Black>,Black,100,400>,TrDelayX<Percentage<WavLen<>,25>>>,EFFECT_DESTRUCT>,
    /* Disarm = EFFECT_USER2 */
    TransitionEffectL<TrConcat<TrInstant,Black,TrDelay<445>,Mix<Int<16384>,White,Black>,TrFade<400>>,EFFECT_USER2>,
    /* On / Off */
    InOutTrL<TrConcat<TrInstant,Mix<Int<16384>,White,Black>,TrFade<300>>,TrConcat<TrInstant,Black,TrDelay<50>,Mix<Int<16384>,White,Black>,TrDelay<100>,Black,TrDelay<50>,Mix<Int<16384>,White,Black>,TrFade<500>>>,
    /* Explosion */
    TransitionEffectL<TrConcat<TrInstant,Black,TrDelay<60>,White,TrDelay<150>,Black,TrDelay<25>,White,TrBoing<500,4>,Black,TrInstant,BlinkingX<White,Black,Scale<RandomBlinkF<Int<30000>>,Int<100>,Int<300>>,Int<300>>,TrSmoothFade<3500>,Black,TrInstant>,EFFECT_BOOM>
  >>(),
"BargainingChip"},

// { "CHOOSE_FONT;CHOOSE_VOICEPACK", "",  // Place tracks in a tracks folder inside font or common folder

// /* Side Strips */
// StylePtr<Layers<
//   Pulsing<Cyan,Black,1400>,
//   LockupL<Cylon<Blue,20,5,Red,20,20,1>,Black,Int<32768>,Int<32768>,Int<32768>>,
//   TransitionEffectL<TrConcat<TrInstant,Layers<
//     Black,
//     Strobe<Black,Red,15,30>>,TrDelay<319>>,EFFECT_LOCKUP_BEGIN>,
//   /* Countdown Timer = EFFECT_DESTRUCT */
//   TransitionEffectL<TrConcat<TrInstant,Blinking<Red,Black,200,500>,TrDelayX<WavLen<>>>,EFFECT_DESTRUCT>,
//   /* Disarm = EFFECT_USER2 */
//   TransitionEffectL<TrConcat<TrInstant,Red,TrSmoothFade<420>,Black,TrInstant,Red,TrDelay<100>,Black,TrDelay<100>,Red,TrFade<700>,Black,TrInstant>,EFFECT_USER2>,
//   InOutTrL<TrInstant,TrInstant>>>(),

// /* 3 LEDs */
//   StylePtr<Layers<
//     TransitionLoop<Black,TrConcat<TrInstant,AlphaL<White,LinearSectionF<Int<5461>,Int<10922>>>,TrDelay<424>,AlphaL<White,LinearSectionF<Int<16384>,Int<10922>>>,TrDelay<423>,AlphaL<White,LinearSectionF<Int<27307>,Int<10922>>>,TrDelay<423>>>,
//     LockupL<Pulsing<White,Black,755>,Black,Int<32768>,Int<32768>,Int<32768>>,
//     TransitionEffectL<TrConcat<TrInstant,Layers<Black,AlphaL<Strobe<Black,White,15,30>,LayerFunctions<LinearSectionF<Int<16384>,Int<10922>>,LinearSectionF<Int<5461>,Int<10922>>>>>,TrDelay<319>>,EFFECT_LOCKUP_BEGIN>,
//     /* Countdown Timer = EFFECT_DESTRUCT */
//     TransitionEffectL<TrConcat<TrInstant,Mix<Trigger<EFFECT_DESTRUCT,WavLen<>,Int<1>,Int<1>>,Pulsing<White,Black,1000>,Pulsing<White,Black,500>,Strobe<Black,White,15,30>>,TrDelayX<WavLen<>>>,EFFECT_DESTRUCT>,
//     /* Disarm = EFFECT_USER2 */
//     TransitionEffectL<TrConcat<TrInstant,Layers<Black,AlphaL<White,LinearSectionF<Int<27307>,Int<10922>>>>,TrDelay<100>,Black,TrDelay<40>,Layers<Black,AlphaL<White,LinearSectionF<Int<16384>,Int<10922>>>>,TrDelay<100>,Black,TrDelay<40>,Layers<Black,AlphaL<White,LinearSectionF<Int<5461>,Int<10922>>>>,TrDelay<100>,Black,TrDelay<40>,Layers<Black,AlphaL<White,LayerFunctions<LinearSectionF<Int<16384>,Int<10922>>,LinearSectionF<Int<5461>,Int<10922>>>>>,TrDelay<100>,Black,TrDelay<100>,Layers<Black,AlphaL<White,LayerFunctions<LinearSectionF<Int<16384>,Int<10922>>,LinearSectionF<Int<5461>,Int<10922>>>>>,TrFade<700>,Black,TrInstant>,EFFECT_USER2>,
//     InOutTrL<TrConcat<TrInstant,Layers<Black,AlphaL<White,LayerFunctions<LinearSectionF<Int<16384>,Int<10922>>,LinearSectionF<Int<5461>,Int<10922>>>>>,TrDelay<395>,TrFade<100>>,TrInstant>,
//     /* Poweroff */
//     TransitionEffectL<TrConcat<TrInstant,Layers<Black,AlphaL<Strobe<Black,White,15,30>,LayerFunctions<LinearSectionF<Int<16384>,Int<10922>>,LinearSectionF<Int<5461>,Int<10922>>>>>,TrDelay<300>,Black,TrDelay<150>,Layers<Black,AlphaL<White,LayerFunctions<LinearSectionF<Int<16384>,Int<10922>>,LinearSectionF<Int<5461>,Int<10922>>>>>,TrFade<700>,Black,TrInstant>,EFFECT_RETRACTION>,
//     /* Explosion */
//     TransitionEffectL<TrConcat<TrInstant,Black,TrDelay<60>,White,TrDelay<150>,Black,TrDelay<25>,White,TrBoing<250,2>,Black,TrDelay<50>,White,TrDelay<300>,TrSmoothFade<1000>,Strobe<White,Black,15,35>,TrSmoothFade<2000>,Black,TrInstant>,EFFECT_BOOM>,
//     TransitionEffectL<TrConcat<TrInstant,Layers<Black,AlphaL<White,SmoothStep<Scale<BatteryLevel,Int<0>,Int<35000>>,Int<-1>>>>,TrDelay<2000>,TrSmoothFade<1000>>,EFFECT_BATTERY_LEVEL>
//   >>(),

// /* Red Button */
//   StylePtr<Layers<Red,LockupL<Blinking<Layers<Black,AlphaL<Red,LinearSectionF<Int<8192>,Int<16384>>>>,Layers<AlphaL<Black,LinearSectionF<Int<8192>,Int<16384>>>,AlphaL<Red,LinearSectionF<Int<24576>,Int<16384>>>>,755,500>,Black,Int<32768>,Int<32768>,Int<32768>>,
//     TransitionEffectL<TrConcat<TrInstant,Layers<Black,Strobe<Black,Red,15,30>>,TrDelay<319>>,EFFECT_LOCKUP_BEGIN>,
//     /* Countdown Timer = EFFECT_DESTRUCT */
//     TransitionEffectL<TrConcat<TrInstant,Blinking<Red,Black,200,500>,TrDelayX<WavLen<>>>,EFFECT_DESTRUCT>,
//     /* Disarm = EFFECT_USER2 */
//     TransitionEffectL<TrConcat<TrInstant,Red,TrSmoothFade<420>,Black,TrInstant,Red,TrDelay<100>,Black,TrDelay<100>,Red,TrFade<700>,Black,TrInstant>,EFFECT_USER2>,
//     InOutTrL<TrInstant,TrInstant>
//   >>(),

// /* Vibration */
//   StylePtr<Layers<
//     /* Idle */
//     TransitionLoop<Black,TrConcat<TrInstant,Mix<Int<24576>,White,Black>,TrDelay<212>,Black,TrDelay<212>,Mix<Int<24576>,White,Black>,TrDelay<211>,Black,TrDelay<212>,Mix<Int<24576>,White,Black>,TrDelay<211>,Black,TrDelay<212>>>,
//     /* Armed */
//     LockupL<TransitionLoop<Black,TrConcat<TrInstant,Black,TrDelay<100>,Mix<Int<24576>,White,Black>,TrDelay<100>>>,Black,Int<32768>,Int<32768>,Int<32768>>,
//     /* Begin Arm */
//     TransitionEffectL<TrConcat<TrInstant,Mix<Int<16384>,White,Black>,TrFade<200>>,EFFECT_LOCKUP_BEGIN>,
//     /* Countdown Timer = EFFECT_DESTRUCT */
//     TransitionEffectL<TrConcat<TrInstant,Blinking<Mix<Int<16384>,White,Black>,Black,400,400>,TrDelayX<Percentage<WavLen<>,50>>,Blinking<Mix<Int<9000>,White,Black>,Black,250,400>,TrDelayX<Percentage<WavLen<>,25>>,Blinking<Mix<Int<3000>,White,Black>,Black,100,400>,TrDelayX<Percentage<WavLen<>,25>>>,EFFECT_DESTRUCT>,
//     /* Disarm = EFFECT_USER2 */
//     TransitionEffectL<TrConcat<TrInstant,Black,TrDelay<445>,Mix<Int<16384>,White,Black>,TrFade<400>>,EFFECT_USER2>,
//     /* On / Off */
//     InOutTrL<TrConcat<TrInstant,Mix<Int<16384>,White,Black>,TrFade<300>>,TrConcat<TrInstant,Black,TrDelay<50>,Mix<Int<16384>,White,Black>,TrDelay<100>,Black,TrDelay<50>,Mix<Int<16384>,White,Black>,TrFade<500>>>,
//     /* Explosion */
//     TransitionEffectL<TrConcat<TrInstant,Black,TrDelay<60>,White,TrDelay<150>,Black,TrDelay<25>,White,TrBoing<500,4>,Black,TrInstant,BlinkingX<White,Black,Scale<RandomBlinkF<Int<30000>>,Int<100>,Int<300>>,Int<300>>,TrSmoothFade<3500>,Black,TrInstant>,EFFECT_BOOM>
//   >>(),
// "CHOOSE_FONT"},

};

struct VibrationMotor {
  static constexpr float MaxAmps = 0.06;
  static constexpr float MaxVolts = 3.0;
  static constexpr float P2Amps = 0.04;
  static constexpr float P2Volts = 2.0;
  static constexpr float R = 0;

  static const int Red = 255;
  static const int Green = 255;
  static const int Blue = 255;
};


BladeConfig blades[] = {
  { 0,
/* Side Strips */
  SubBladeWithList<64,65,66,67,68,69, 74,75,76,77,78,79>(WS281XBladePtr<144, bladePin, Color8::GRB, PowerPINS<bladePowerPin2, bladePowerPin3> >() ),
// //testbed
//   SubBladeWithList<7,8,9, 11,12,13>(WS281XBladePtr<144, bladePin, Color8::GRB, PowerPINS<bladePowerPin2, bladePowerPin3> >() ),
/* 3 LEDs */
  SubBladeWithList<19, 34, 49>(NULL),
// //testbed
//   SubBladeWithList<3, 4, 5>(NULL),
/* Red Button */
  SubBladeWithList<89, 104>(NULL),
// //testbed
//   SubBladeWithList<0, 1>(NULL),
  // SubBladeWithList<0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,  20,21,22,23,24,25,26,27,28,29,30,31,32,33,  35,36,37,38,39,40,41,42,43,44,45,46,47,48,  50,51,52,53,54,55,56,57,58,59,60,61,62,63,64,65,66,67,68,69,70,71,72,73,74,75,76,77,78,  80,81,82,83,84,85,86,87,88,89,90,91,92,93  >(NULL),
/* Vibration */
  // SimpleBladePtr<CreeXPE2WhiteTemplate<0>, NoLED, NoLED, NoLED, bladePowerPin6, -1, -1, -1>(),
  SimpleBladePtr<VibrationMotor, NoLED, NoLED, NoLED, bladePowerPin6, -1, -1, -1>(),
  CONFIGARRAY(presets)
  },

// Official
//   { 0,
// /* Side Strips */
//     WS281XBladePtr<5, bladePin, Color8::GRB, PowerPINS<bladePowerPin2> >(),
// /* 3 LEDs */
//     WS281XBladePtr<3, blade3Pin, Color8::GRB, PowerPINS<bladePowerPin1> >(),
// /* Red Button */
//     WS281XBladePtr<2, blade2Pin, Color8::GRB, PowerPINS<bladePowerPin6> >(),
// /* Vibration */
//     SimpleBladePtr<CreeXPE2WhiteTemplate<0>, NoLED, NoLED, NoLED, bladePowerPin5, -1, -1, -1>(),
//     CONFIGARRAY(presets)
//   },

};
#endif

#ifdef CONFIG_BUTTONS
InvertedLatchingButton PowerButton(BUTTON_POWER, powerButtonPin, "pow");
Button AuxButton(BUTTON_AUX, auxPin, "aux");
#endif
