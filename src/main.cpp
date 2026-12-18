#include "OpenKNX.h"
#include "Logic.h"
#include "FunctionBlocksModule.h"
#include "DfaModule.h"
#include "StatusLEDModule.h"

#if defined(KNX_IP_LAN) || defined(KNX_IP_WIFI)
    #include "NetworkModule.h"
#endif
#include "EcowittBridgeModule.h"
#include "EcowittIoTModule.h"


void setup()
{
    openknx.init();

    if (!knx.configured())
    {
#ifdef DEVICE_UP1_PM_HF
        OpenKNX::Led::Base *lUnconfiguredLed = openknx.leds.getLed(OpenKNX::Led::LED_TYPE_USER);
        openknx.ledFunctions.assignLed2Function(lUnconfiguredLed, OPENKNX_LEDFUNC_BASE_STATE );
        lUnconfiguredLed->brightness(10);
#endif
#ifdef DEVICE_AB_PRE_BASE
        OpenKNX::Led::Base *lUnconfiguredLed = openknx.leds.getLed(OpenKNX::Led::LED_TYPE_USER+1);
        openknx.ledFunctions.assignLed2Function(lUnconfiguredLed, OPENKNX_LEDFUNC_BASE_STATE );
#endif
#ifdef DEVICE_UP1_TAS_4X
        OpenKNX::Led::Base *lUnconfiguredLed = openknx.leds.getLed(OpenKNX::Led::LED_TYPE_USER);
        openknx.ledFunctions.assignLed2Function(lUnconfiguredLed, OPENKNX_LEDFUNC_BASE_STATE ); 
#endif
    }
    
#if defined(KNX_IP_LAN) || defined(KNX_IP_WIFI)
    openknx.addModule(2, openknxNetwork);
#else
    openknx.unsupportedEtsModule(ETS_ModuleId_NET);
#endif
    openknx.addModule(4, openknxStatusLEDModule);
    openknx.addModule(5, openknxDfaModule);
    openknx.addModule(6, openknxLogic);
    openknx.addModule(7, openknxFunctionBlocksModule);
    openknx.addModule(8, openknxEcowittBridgeModule);
    openknx.addModule(9, openknxEcowittIoTModule);

openknx.setup();
}

void loop()
{
    // test
    openknx.loop();
}