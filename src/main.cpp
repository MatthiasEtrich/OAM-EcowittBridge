#include "OpenKNX.h"
#include "Logic.h"
// #include "FunctionBlocksModule.h"
// #include "DfaModule.h"
// #include "StatusLEDModule.h"

#if defined(KNX_IP_LAN) || defined(KNX_IP_WIFI)
    #include "NetworkModule.h"
#endif
#include "EcowittBridgeModule.h"
#include "EcowittIoTModule.h"

constexpr uint32_t LED_FUNC_WEATHER = 50;
constexpr uint32_t LED_FUNC_IOT     = 51;
constexpr uint32_t LED_FUNC_NET     = 52;
constexpr uint32_t LED_FUNC_PROG    = 53;

OpenKNX::Led::FunctionGroup* ledWeather = nullptr;
OpenKNX::Led::FunctionGroup* ledIoT     = nullptr;
OpenKNX::Led::FunctionGroup* ledNet     = nullptr;
OpenKNX::Led::FunctionGroup* ledProg    = nullptr;

void setupUserButtons()
{
#if defined(FUNC3_BUTTON_PIN) || defined(OPENKNX_FUNC3_BUTTON_PIN)
    openknx.func3Button.onLongClick([]() {
        openknxEcowittBridgeModule.clearAllPasskeys();
        if (ledWeather)
            ledWeather->off();
    });
#endif    
}

void setupUserLeds()
{
    ledWeather = openknx.ledFunctions.get(LED_FUNC_WEATHER);
    ledIoT     = openknx.ledFunctions.get(LED_FUNC_IOT);
    ledNet     = openknx.ledFunctions.get(LED_FUNC_NET);
    ledProg    = openknx.ledFunctions.get(LED_FUNC_PROG);

    openknx.ledFunctions.assignLed2Function(openknx.leds.getLed(OpenKNX::Led::LED_TYPE_INFO3), LED_FUNC_WEATHER);
    openknx.ledFunctions.assignLed2Function(openknx.leds.getLed(OpenKNX::Led::LED_TYPE_INFO2), LED_FUNC_IOT);
    openknx.ledFunctions.assignLed2Function(openknx.leds.getLed(OpenKNX::Led::LED_TYPE_INFO1), LED_FUNC_NET);
    openknx.ledFunctions.assignLed2Function(openknx.leds.getLed(OpenKNX::Led::LED_TYPE_PROG), LED_FUNC_PROG);
}

void updateUserLeds()
{
    static uint32_t lastUpdateMs = 0;
    if (millis() - lastUpdateMs < 500)
        return;
    lastUpdateMs = millis();

    // --- LED 1: Wetter-Gateways ---
    if (ledWeather)
    {
        uint8_t wState = knx.configured() ? openknxEcowittBridgeModule.getWeatherLedState() : 0;
        switch (wState)
        {
            case 1:  ledWeather->color(OpenKNX::Led::Color::Green);  break;
            case 2:  ledWeather->color(OpenKNX::Led::Color::Yellow); break;
            case 3:  ledWeather->color(OpenKNX::Led::Color::Red);    break;
            case 4:
                ledWeather->color(OpenKNX::Led::Color::Green);
                ledWeather->blinking(250);
                break;
            default: ledWeather->off();                              break;
        }
    }

    // --- LED 2: IoT-Gateways ---
    if (ledIoT)
    {
        uint8_t iState = knx.configured() ? openknxEcowittIoTModule.getIoTLedState() : 0;
        switch (iState)
        {
            case 1:  ledIoT->color(OpenKNX::Led::Color::Green);  ledNet->on(); break;
            case 2:  ledIoT->color(OpenKNX::Led::Color::Orange); ledNet->on(); break;
            case 3:  ledIoT->color(OpenKNX::Led::Color::Red);    ledNet->on(); break;
            default: ledIoT->off();                                            break;
        }
    }

    // --- LED 3: Netzwerk-Verbindung ---
    if (ledNet)
    {
#if defined(KNX_IP_LAN) || defined(KNX_IP_WIFI)
        if (openknxNetwork.established()) {
            ledNet->color(OpenKNX::Led::Color::Green); ledNet->on();
        }
        else
        {
            ledNet->color(OpenKNX::Led::Color::Red); ledNet->off(); ledNet->blinking(500);
        }
#endif
    }
     // --- LED 4: nerviges Blinken der ProgLED abschalten ---   
    if (ledProg && !knx.configured()) {
        ledProg->off();
    }
}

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
//    openknx.addModule(4, openknxStatusLEDModule);
//    openknx.addModule(5, openknxDfaModule);
    openknx.addModule(6, openknxLogic);
//    openknx.addModule(7, openknxFunctionBlocksModule);
    openknx.addModule(8, openknxEcowittBridgeModule);
    openknx.addModule(9, openknxEcowittIoTModule);

    setupUserLeds();
    setupUserButtons();    
    openknx.setup();
}

void loop()
{
    // test
    openknx.loop();
    updateUserLeds();
}