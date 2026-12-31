#ifdef CONFIG_TOP
#include "proffieboard_v3_config.h"
#define NUM_BLADES 4
#define NUM_BUTTONS 2
#define VOLUME 2200
const unsigned int maxLedsPerStrip = 144;
#define CLASH_THRESHOLD_G 2.0
#define ENABLE_AUDIO
#define ENABLE_MOTION
#define ENABLE_WS2811
#define DETONATOR_BUTTON_POWER_IS_LATCH
#define ENABLE_SD
#define MOTION_TIMEOUT 60 * 10 * 1000
#define IDLE_OFF_TIME 60 * 10 * 1000
#define DELAYED_OFF
#endif

#ifdef CONFIG_PROP
#include "../props/detonator_Oli_buttons.h"
#endif

#ifdef CONFIG_PRESETS
Preset presets[] = {

   

{ "timTDmod;common", "tracks/uranus.wav",
   StylePtr<InOutHelperTD<SimpleClash<ColorSequence<2000,
            Rgb<255,0,0>,Rgb<255,255,0>,Rgb<255,0,255>,
            Rgb<0,255,255>,Rgb<0,255,0>,Rgb<0,0,255>,
            Rgb<255,255,0>,Rgb<0,255,255> >,
         RandomFlicker<WHITE, BLACK>, 6000, EFFECT_BLAST>, 100, 100, 6000, BLACK>>(),
//Top RED LED
StylePtr<Layers<Pulsing<Mix<Int<8192>,Black,RgbArg<BASE_COLOR_ARG,Rgb<255,0,0>>>,RgbArg<BASE_COLOR_ARG,Rgb<255,0,0>>,2000>,InOutTrL<TrInstant,TrInstant,Black>>>(),
//Inner LED
StylePtr<Layers<Pulsing<Mix<Int<8192>,Black,RgbArg<BASE_COLOR_ARG,Rgb<255,0,0>>>,RgbArg<BASE_COLOR_ARG,Rgb<255,0,0>>,8000>,InOutTrL<TrInstant,TrInstant,Blinking<RgbArg<OFF_COLOR_ARG,Rgb<255,0,0>>,Black,500,500>>>>(),
//FUSE LEDs
StylePtr<Layers<StripesX<Sin<Int<12>,Int<4000>,Int<12000>>,Int<-1800>,RgbArg<BASE_COLOR_ARG,Rgb<255,0,0>>,Mix<Int<6000>,Black,RgbArg<BASE_COLOR_ARG,Rgb<255,0,0>>>,RgbArg<BASE_COLOR_ARG,Rgb<255,0,0>>,Mix<Int<16000>,Black,RgbArg<BASE_COLOR_ARG,Rgb<255,0,0>>>>,InOutTrL<TrInstant,TrInstant,Pulsing<Mix<Int<8192>,Black,RgbArg<OFF_COLOR_ARG,Rgb<255,0,0>>>,RgbArg<OFF_COLOR_ARG,Rgb<255,0,0>>,2000>>>>(),



""},





{ "quiettest;common", "tracks/uranus.wav",
   StylePtr<InOutHelperTD<SimpleClash<ColorSequence<2000,
            Rgb<255,0,0>,Rgb<255,255,0>,Rgb<255,0,255>,
            Rgb<0,255,255>,Rgb<0,255,0>,Rgb<0,0,255>,
            Rgb<255,255,0>,Rgb<0,255,255> >,
         RandomFlicker<WHITE, BLACK>, 6000, EFFECT_BLAST>, 100, 100, 6000, BLACK>>(),
//Top RED LED
StylePtr<Layers<Pulsing<Mix<Int<8192>,Black,RgbArg<BASE_COLOR_ARG,Rgb<255,0,0>>>,RgbArg<BASE_COLOR_ARG,Rgb<255,0,0>>,2000>,InOutTrL<TrInstant,TrInstant,Black>>>(),
//Inner LED
StylePtr<Layers<Pulsing<Mix<Int<8192>,Black,RgbArg<BASE_COLOR_ARG,Rgb<255,0,0>>>,RgbArg<BASE_COLOR_ARG,Rgb<255,0,0>>,8000>,InOutTrL<TrInstant,TrInstant,Blinking<RgbArg<OFF_COLOR_ARG,Rgb<255,0,0>>,Black,500,500>>>>(),
//FUSE LEDs
StylePtr<Layers<StripesX<Sin<Int<12>,Int<4000>,Int<12000>>,Int<-1800>,RgbArg<BASE_COLOR_ARG,Rgb<255,0,0>>,Mix<Int<6000>,Black,RgbArg<BASE_COLOR_ARG,Rgb<255,0,0>>>,RgbArg<BASE_COLOR_ARG,Rgb<255,0,0>>,Mix<Int<16000>,Black,RgbArg<BASE_COLOR_ARG,Rgb<255,0,0>>>>,InOutTrL<TrInstant,TrInstant,Pulsing<Mix<Int<8192>,Black,RgbArg<OFF_COLOR_ARG,Rgb<255,0,0>>>,RgbArg<OFF_COLOR_ARG,Rgb<255,0,0>>,2000>>>>(),



""},

{ "tmod;common", "tracks/uranus.wav",
 StylePtr<InOutHelperTD<
  SimpleClash<
    ColorSequence<2000,
      Rgb<255,0,0>,Rgb<255,255,0>,Rgb<255,0,255>,
      Rgb<0,255,255>,Rgb<0,255,0>,Rgb<0,0,255>,
      Rgb<255,255,0>,Rgb<0,255,255>
    >,
    RandomFlicker<WHITE, BLACK>, 120, EFFECT_CLASH
  >,
  100, 100, 6000, BLACK
>>(),
//Top RED LED
StylePtr<Layers<Pulsing<Mix<Int<8192>,Black,RgbArg<BASE_COLOR_ARG,Rgb<255,0,0>>>,RgbArg<BASE_COLOR_ARG,Rgb<255,0,0>>,2000>,InOutTrL<TrInstant,TrInstant,Black>>>(),
//Inner LED
StylePtr<Layers<Pulsing<Mix<Int<8192>,Black,RgbArg<BASE_COLOR_ARG,Rgb<255,0,0>>>,RgbArg<BASE_COLOR_ARG,Rgb<255,0,0>>,8000>,InOutTrL<TrInstant,TrInstant,Blinking<RgbArg<OFF_COLOR_ARG,Rgb<255,0,0>>,Black,500,500>>>>(),
//FUSE LEDs
StylePtr<Layers<StripesX<Sin<Int<12>,Int<4000>,Int<12000>>,Int<-1800>,RgbArg<BASE_COLOR_ARG,Rgb<255,0,0>>,Mix<Int<6000>,Black,RgbArg<BASE_COLOR_ARG,Rgb<255,0,0>>>,RgbArg<BASE_COLOR_ARG,Rgb<255,0,0>>,Mix<Int<16000>,Black,RgbArg<BASE_COLOR_ARG,Rgb<255,0,0>>>>,InOutTrL<TrInstant,TrInstant,Pulsing<Mix<Int<8192>,Black,RgbArg<OFF_COLOR_ARG,Rgb<255,0,0>>>,RgbArg<OFF_COLOR_ARG,Rgb<255,0,0>>,2000>>>>(),

""},


};
BladeConfig blades[] = {
{ 0,
//3 Front LEDs
  SimpleBladePtr<CH1LED,CH2LED,CH3LED,NoLED, bladePowerPin1, bladePowerPin2, bladePowerPin3, -1>(),
//Top RED LED
  SimpleBladePtr<CH1LED,NoLED,NoLED,NoLED, bladePowerPin4, -1, -1, -1>(),
//Inner LED
  SimpleBladePtr<CH1LED, NoLED, NoLED, NoLED, bladePowerPin5, -1, -1, -1>(),
//FUSE LEDs
  SimpleBladePtr<CH1LED, NoLED, NoLED, NoLED, bladePowerPin6, -1, -1, -1>(),
  CONFIGARRAY(presets) },
};

#endif

#ifdef CONFIG_BUTTONS
LatchingButton PowerButton(BUTTON_POWER, auxPin, "pow");
Button AuxButton(BUTTON_AUX, powerButtonPin, "aux");
#endif
