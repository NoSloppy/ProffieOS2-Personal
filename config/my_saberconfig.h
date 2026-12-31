#ifdef CONFIG_TOP
#include "proffieboard_v3_config.h"
#define NUM_BLADES 4
#define NUM_BUTTONS 4
#define VOLUME 1800
const unsigned int maxLedsPerStrip = 144;
#define CLASH_THRESHOLD_G 4
#define ENABLE_AUDIO
#define ENABLE_MOTION
#define ENABLE_WS2811
#define ENABLE_SD
#define SHARED_POWER_PINS
//#define ENABLE_SSD1306//OLED
#define NO_REPEAT_RANDOM
#define KILL_OLD_PLAYERS
#endif

#ifdef CONFIG_PROP
#include "../props/saber_BC_4buttons.h"
#endif

#ifdef CONFIG_PRESETS
Preset presets[] = {

{ "Phantom", "tracks/Duelofthefates.wav",
    StylePtr<Layers<
  InOutSparkTip<Red,250,800,Red>,
  ResponsiveLockupL<White,TrInstant,TrInstant,Int<26000>>,
  ResponsiveLightningBlockL<White>,
  ResponsiveMeltL<Mix<TwistAngle<>,Red,Yellow>>,
  ResponsiveDragL<White>,
  ResponsiveClashL<White,TrInstant,TrFade<200>,Int<26000>>,
  ResponsiveBlastL<White>,
  ResponsiveStabL<Orange>,
  InOutTrL<TrWipe<300>,TrWipeIn<500>>>>(),

    StylePtr<Layers<
  InOutSparkTip<Red,250,800,Red>,
  ResponsiveLockupL<White,TrInstant,TrInstant,Int<26000>>,
  ResponsiveLightningBlockL<White>,
  ResponsiveMeltL<Mix<TwistAngle<>,Red,Yellow>>,
  ResponsiveDragL<White>,
  ResponsiveClashL<White,TrInstant,TrFade<200>,Int<26000>>,
  ResponsiveBlastL<White>,
  ResponsiveStabL<Orange>,
  InOutTrL<TrWipe<300>,TrWipeIn<500>>>>(),
  
StylePtr<Layers<
RotateColorsX<Variation,Red>,
TransitionEffectL<TrConcat<TrInstant,White,TrFade<200>>,EFFECT_IGNITION>,
TransitionEffectL<TrConcat<TrInstant,White,TrFade<200>>,EFFECT_BLAST>,
LockupL<AudioFlicker<Pulsing<Black,RotateColorsX<Variation,Red>,500>,White>,AudioFlicker<Pulsing<Black,RotateColorsX<Variation,Red>,500>,White>,Int<32768>,Int<32768>,Int<32768>>,
TransitionEffectL<TrConcat<TrInstant,White,TrFade<40>>,EFFECT_CLASH>,
LockupTrL<Pulsing<BrownNoiseFlicker<RotateColorsX<Variation,Red>,Black,300>,Orange,1000>,TrFade<300>,TrFade<300>,SaberBase::LOCKUP_MELT>,
InOutTrL<TrFade<300>,TrFade<500>,Pulsing<RotateColorsX<Variation,Red>,RotateColorsX<Variation,Rgb<50,0,0>>,3000>>>>(),

StylePtr<Layers<
RotateColorsX<Variation,Red>,
TransitionEffectL<TrConcat<TrInstant,White,TrFade<200>>,EFFECT_IGNITION>,
TransitionEffectL<TrConcat<TrInstant,White,TrFade<200>>,EFFECT_BLAST>,
LockupL<AudioFlicker<Pulsing<Black,RotateColorsX<Variation,Red>,500>,White>,AudioFlicker<Pulsing<Black,RotateColorsX<Variation,Red>,500>,White>,Int<32768>,Int<32768>,Int<32768>>,
TransitionEffectL<TrConcat<TrInstant,White,TrFade<40>>,EFFECT_CLASH>,
LockupTrL<Pulsing<BrownNoiseFlicker<RotateColorsX<Variation,Red>,Black,300>,Orange,1000>,TrFade<300>,TrFade<300>,SaberBase::LOCKUP_MELT>,
InOutTrL<TrFade<300>,TrFade<500>,Pulsing<RotateColorsX<Variation,Red>,RotateColorsX<Variation,Rgb<50,0,0>>,3000>>>>(), "darth\nmaul"},  

{ "Clone Wars", "tracks/AhsokaVsMaul.wav",
    StylePtr<Layers<
  InOutSparkTip<Red,250,800,Red>,
  ResponsiveLockupL<White,TrInstant,TrInstant,Int<26000>>,
  ResponsiveLightningBlockL<White>,
  ResponsiveMeltL<Mix<TwistAngle<>,Red,Yellow>>,
  ResponsiveDragL<White>,
  ResponsiveClashL<White,TrInstant,TrFade<200>,Int<26000>>,
  ResponsiveBlastL<White>,
  ResponsiveStabL<Orange>,
  InOutTrL<TrWipe<300>,TrWipeIn<500>>>>(),

    StylePtr<Layers<
  InOutSparkTip<Red,250,800,Red>,
  ResponsiveLockupL<White,TrInstant,TrInstant,Int<26000>>,
  ResponsiveLightningBlockL<White>,
  ResponsiveMeltL<Mix<TwistAngle<>,Red,Yellow>>,
  ResponsiveDragL<White>,
  ResponsiveClashL<White,TrInstant,TrFade<200>,Int<26000>>,
  ResponsiveBlastL<White>,
  ResponsiveStabL<Orange>,
  InOutTrL<TrWipe<300>,TrWipeIn<500>>>>(),
  
StylePtr<Layers<
RotateColorsX<Variation,Red>,
TransitionEffectL<TrConcat<TrInstant,White,TrFade<200>>,EFFECT_IGNITION>,
TransitionEffectL<TrConcat<TrInstant,White,TrFade<200>>,EFFECT_BLAST>,
LockupL<AudioFlicker<Pulsing<Black,RotateColorsX<Variation,Red>,500>,White>,AudioFlicker<Pulsing<Black,RotateColorsX<Variation,Red>,500>,White>,Int<32768>,Int<32768>,Int<32768>>,
TransitionEffectL<TrConcat<TrInstant,White,TrFade<40>>,EFFECT_CLASH>,
LockupTrL<Pulsing<BrownNoiseFlicker<RotateColorsX<Variation,Red>,Black,300>,Orange,1000>,TrFade<300>,TrFade<300>,SaberBase::LOCKUP_MELT>,
InOutTrL<TrFade<300>,TrFade<500>,Pulsing<RotateColorsX<Variation,Red>,RotateColorsX<Variation,Rgb<50,0,0>>,3000>>>>(),

StylePtr<Layers<
RotateColorsX<Variation,Red>,
TransitionEffectL<TrConcat<TrInstant,White,TrFade<200>>,EFFECT_IGNITION>,
TransitionEffectL<TrConcat<TrInstant,White,TrFade<200>>,EFFECT_BLAST>,
LockupL<AudioFlicker<Pulsing<Black,RotateColorsX<Variation,Red>,500>,White>,AudioFlicker<Pulsing<Black,RotateColorsX<Variation,Red>,500>,White>,Int<32768>,Int<32768>,Int<32768>>,
TransitionEffectL<TrConcat<TrInstant,White,TrFade<40>>,EFFECT_CLASH>,
LockupTrL<Pulsing<BrownNoiseFlicker<RotateColorsX<Variation,Red>,Black,300>,Orange,1000>,TrFade<300>,TrFade<300>,SaberBase::LOCKUP_MELT>,
InOutTrL<TrFade<300>,TrFade<500>,Pulsing<RotateColorsX<Variation,Red>,RotateColorsX<Variation,Rgb<50,0,0>>,3000>>>>(), "clone\nwars"},  

{ "Shadow Lord", "tracks/ShadowLord.wav",
    StylePtr<Layers<
  InOutSparkTip<Red,250,800,Red>,
  ResponsiveLockupL<White,TrInstant,TrInstant,Int<26000>>,
  ResponsiveLightningBlockL<White>,
  ResponsiveMeltL<Mix<TwistAngle<>,Red,Yellow>>,
  ResponsiveDragL<White>,
  ResponsiveClashL<White,TrInstant,TrFade<200>,Int<26000>>,
  ResponsiveBlastL<White>,
  ResponsiveStabL<Orange>,
  InOutTrL<TrWipe<300>,TrWipeIn<500>>>>(),

    StylePtr<Layers<
  InOutSparkTip<Red,250,800,Red>,
  ResponsiveLockupL<White,TrInstant,TrInstant,Int<26000>>,
  ResponsiveLightningBlockL<White>,
  ResponsiveMeltL<Mix<TwistAngle<>,Red,Yellow>>,
  ResponsiveDragL<White>,
  ResponsiveClashL<White,TrInstant,TrFade<200>,Int<26000>>,
  ResponsiveBlastL<White>,
  ResponsiveStabL<Orange>,
  InOutTrL<TrWipe<300>,TrWipeIn<500>>>>(),
  
StylePtr<Layers<
RotateColorsX<Variation,Red>,
TransitionEffectL<TrConcat<TrInstant,White,TrFade<200>>,EFFECT_IGNITION>,
TransitionEffectL<TrConcat<TrInstant,White,TrFade<200>>,EFFECT_BLAST>,
LockupL<AudioFlicker<Pulsing<Black,RotateColorsX<Variation,Red>,500>,White>,AudioFlicker<Pulsing<Black,RotateColorsX<Variation,Red>,500>,White>,Int<32768>,Int<32768>,Int<32768>>,
TransitionEffectL<TrConcat<TrInstant,White,TrFade<40>>,EFFECT_CLASH>,
LockupTrL<Pulsing<BrownNoiseFlicker<RotateColorsX<Variation,Red>,Black,300>,Orange,1000>,TrFade<300>,TrFade<300>,SaberBase::LOCKUP_MELT>,
InOutTrL<TrFade<300>,TrFade<500>,Pulsing<RotateColorsX<Variation,Red>,RotateColorsX<Variation,Rgb<50,0,0>>,3000>>>>(),

StylePtr<Layers<
RotateColorsX<Variation,Red>,
TransitionEffectL<TrConcat<TrInstant,White,TrFade<200>>,EFFECT_IGNITION>,
TransitionEffectL<TrConcat<TrInstant,White,TrFade<200>>,EFFECT_BLAST>,
LockupL<AudioFlicker<Pulsing<Black,RotateColorsX<Variation,Red>,500>,White>,AudioFlicker<Pulsing<Black,RotateColorsX<Variation,Red>,500>,White>,Int<32768>,Int<32768>,Int<32768>>,
TransitionEffectL<TrConcat<TrInstant,White,TrFade<40>>,EFFECT_CLASH>,
LockupTrL<Pulsing<BrownNoiseFlicker<RotateColorsX<Variation,Red>,Black,300>,Orange,1000>,TrFade<300>,TrFade<300>,SaberBase::LOCKUP_MELT>,
InOutTrL<TrFade<300>,TrFade<500>,Pulsing<RotateColorsX<Variation,Red>,RotateColorsX<Variation,Rgb<50,0,0>>,3000>>>>(), "shadow\nlord"},  

};
BladeConfig blades[] = {
 { 0, WS281XBladePtr<144, bladePin, Color8::GRB, PowerPINS<bladePowerPin2, bladePowerPin3> >(),
    WS281XBladePtr<144, blade2Pin, Color8::GRB, PowerPINS<bladePowerPin4, bladePowerPin5> >(),
    WS281XBladePtr<1, blade4Pin, Color8::GRB, PowerPINS<bladePowerPin6> >(),
    WS281XBladePtr<1, blade3Pin, Color8::GRB, PowerPINS<bladePowerPin1> >(),

    CONFIGARRAY(presets) },};
#endif

#ifdef CONFIG_BUTTONS
  Button PowerButton(BUTTON_POWER, powerButtonPin, "pow");
  Button AuxButton(BUTTON_AUX, auxPin, "aux");
  Button Pow2Button(BC4_POW2_BUTTON, blade5Pin, "pow2");
  Button Aux2Button(BC4_AUX2_BUTTON, aux2Pin, "aux2");

#endif


