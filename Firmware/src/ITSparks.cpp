#include <FastLED.h>
#include "ITSparks.hpp"
#include "ITLedMap.hpp"

static const char* TAG = "ITSparks";

ITSparks::ITSparks(const fl::XYMap &xymap) :
    fl::Fx2d(xymap),
    LedFX{this},
    nbSparks_{10}, rate_{100}, lastGen_{0},
    randomLight_{20}, fadeRate_{20}, baseLight_{4},
    lastBeatDetected_{0}, beatDetectionAdd_{0},
    randomColor_{false}
{
}

void ITSparks::draw(fl::Fx::DrawContext context)
{
    unsigned long lastSample = ::millis();
    if((context.now - lastGen_) >= rate_){
        for(int i=0;i<nbSparks_;++i){
            fl::u16 index = random16(NB_STRIP_LEDS);
            if(randomColor_){
                context.leds[index].setHSV(random8(), 255, 255); //CRGB(random8(), random8(), random8());
            }else{
                context.leds[index] = CRGB::White;
            }
            context.leds[index].fadeLightBy(random8(randomLight_));
        }

        lastGen_ = context.now;
    }
    fl::u8 bg = baseLight_;
    CRGB notBeatBase = CRGB::Black;
    notBeatBase.addToRGB(bg);
    bool beatDetected = false;
    if((::millis() - lastBeatDetected_) < 100){
        beatDetected = true;
    }
    for(int i=0;i<NB_STRIP_LEDS;++i){
        if(context.leds[i] != notBeatBase){
            context.leds[i].fadeToBlackBy(fadeRate_);
        }
        if(context.leds[i] == CRGB::Black){
            context.leds[i] = notBeatBase;
        }
        if(beatDetected && (context.leds[i] == notBeatBase)){
            context.leds[i].addToRGB(beatDetectionAdd_);
        }
    }
}

fl::string ITSparks::fxName() const
{
    return "ITSparks";
}

void ITSparks::getCustomConfiguration(JsonObject& obj) const
{
    createSetting<fl::u16>(obj, "sparks", "Sparks count", nbSparks_, 0, 20);
    createSetting<fl::u16>(obj, "rate", "Generation rate [ms]", rate_, 0);
    createSetting<fl::u8>(obj, "rndLight", "Random fade", randomLight_, 0, 255);
    createSetting<fl::u8>(obj, "fadeRate", "Fade rate", fadeRate_, 0, 255);
    createSetting<fl::u8>(obj, "baseLight", "Base light", baseLight_, 0, 255);
    createSetting<fl::u8>(obj, "sndReactiveAdd", "Beat add", beatDetectionAdd_, 0, 255);
    createSetting<bool>(obj, "randomColor", "Random color?", randomColor_);
}

bool ITSparks::setCustomConfiguration(JsonObjectConst obj)
{
    setValueIfSet(obj, "sparks", nbSparks_);
    setValueIfSet(obj, "rate", rate_);
    setValueIfSet(obj, "rndLight", randomLight_);
    setValueIfSet(obj, "fadeRate", fadeRate_);
    setValueIfSet(obj, "baseLight", baseLight_);
    setValueIfSet(obj, "sndReactiveAdd", beatDetectionAdd_);
    setValueIfSet(obj, "randomColor", randomColor_);
    return true;
}

void ITSparks::audioReactive(const AudioReactiveData* reactive)
{
    if(reactive){
        lastBeatDetected_ = reactive->lastBeat;
    }
}