/*
Controls:
    Fire                      - Click FIRE.
    Next Preset               - Hold AUX until preset changes.
    Previous Preset           - Double click and hold AUX until preset changes.
    Play Force Effect         - Click AUX.
    Start/Stop Track          - Double click AUX.
*/

#ifdef CONFIG_TOP
#include "proffieboard_v2_config.h"
#define NUM_BLADES 1
#define NUM_BUTTONS 2
#define VOLUME 300
const unsigned int maxLedsPerStrip = 144;
#define CLASH_THRESHOLD_G 1.0
// #define ENABLE_AUDIO
// #define ENABLE_MOTION
// #define ENABLE_WS2811
// #define ENABLE_SD
#define MOUNT_SD_SETTING
#define BLASTER_DEFAULT_MODE MODE_KILL
//  #define ENABLE_BLASTER_AUTO
//  #define BLASTER_SHOTS_UNTIL_EMPTY 300
//  #define BLASTER_JAM_PERCENTAGE 0
#endif

#ifdef CONFIG_PROP
#include "../props/blasterJQ.h"
#endif

//  *******************
//  *******************
//  *******************
#ifdef CONFIG_PRESETS
Preset presets[] = {

   { "Simple_Blaster/FP1;Simple_Blaster/shared", "Simple_Blaster/tracks/FP1.wav",
StylePtr<Lockup<BlastFadeout<BlastFadeout<Black,RandomFlicker<Black,Magenta>,250,EFFECT_FIRE>,RandomFlicker<Black,Magenta>,1500,EFFECT_STUN>,AudioFlicker<Black,Magenta>>>(),
"FP1"}, 


//  *******************


   { "Simple_Blaster/FP2;Simple_Blaster/shared", "Simple_Blaster/tracks/FP2.wav",
StylePtr<Lockup<BlastFadeout<BlastFadeout<Black,RandomFlicker<Black,White>,250,EFFECT_FIRE>,RandomFlicker<Black,White>,1500,EFFECT_STUN>,AudioFlicker<Black,White>>>(),
"FP2"}, 


};
//  *******************
//  *******************
//  *******************
BladeConfig blades[] = {
{ 0,
//  Main Blade:
 	WS281XBladePtr<7, bladePin, Color8::GRB, PowerPINS<bladePowerPin2, bladePowerPin3> >(),
   CONFIGARRAY(presets) },
};
#endif

#ifdef CONFIG_BUTTONS
Button FireButton(BUTTON_FIRE, powerButtonPin, "fire");
Button ModeButton(BUTTON_MODE_SELECT, auxPin, "modeselect");
#endif

/*
#ifdef CONFIG_BUTTONS
PullDownButton FireButton(BUTTON_FIRE, powerButtonPin, "fire");
PullDownButton ModeButton(BUTTON_MODE_SELECT, auxPin, "modeselect");
#endif
*/
