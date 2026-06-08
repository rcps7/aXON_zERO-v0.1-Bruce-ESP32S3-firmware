#include "core/powerSave.h"
#include <Wire.h>
#include <globals.h>
#include <interface.h>

/***************************************************************************************
** Function name: _setup_gpio()
** Location: main.cpp
** Description:   Initial setup for the ESP32-S3 Flipper device
***************************************************************************************/
void _setup_gpio() {
    // ------------------------------------------------------------------------
    // Initialize all navigation buttons with internal pull-ups.
    // The 5-way nav module connects to GND when pressed (active LOW).
    // ------------------------------------------------------------------------
    pinMode(UP_BTN, INPUT_PULLUP);
    pinMode(DW_BTN, INPUT_PULLUP);
    pinMode(L_BTN, INPUT_PULLUP);
    pinMode(R_BTN, INPUT_PULLUP);
    pinMode(SEL_BTN, INPUT_PULLUP);
    pinMode(BK_BTN, INPUT_PULLUP); // WARNING: GPIO 0 is BOOT strap pin

    // ------------------------------------------------------------------------
    // Set all SPI chip-select pins HIGH immediately to prevent bus contention
    // between CC1101, TFT, and SD card during initialization.
    // ------------------------------------------------------------------------
    pinMode(CC1101_SS_PIN, OUTPUT);
    digitalWrite(CC1101_SS_PIN, HIGH);

    pinMode(TFT_CS, OUTPUT);
    digitalWrite(TFT_CS, HIGH);

    pinMode(SDCARD_CS, OUTPUT);
    digitalWrite(SDCARD_CS, HIGH);

    // ------------------------------------------------------------------------
    // Initialize TFT backlight
    // ------------------------------------------------------------------------
    pinMode(TFT_BL, OUTPUT);
    digitalWrite(TFT_BL, HIGH);

    // ------------------------------------------------------------------------
    // Start I2C bus for PN532 RFID module
    // ------------------------------------------------------------------------
    Wire.setPins(GROVE_SDA, GROVE_SCL);
    Wire.begin();

    // ------------------------------------------------------------------------
    // Set default Bruce pin/module configurations
    // ------------------------------------------------------------------------
    bruceConfigPins.rfModule = CC1101_SPI_MODULE;
    bruceConfigPins.rfidModule = PN532_I2C_MODULE;
    bruceConfigPins.irRx = 16; // KY-022 IR receiver
    bruceConfigPins.irTx = 14; // IR LED anode via 100R resistor
}

/***************************************************************************************
** Function name: getBattery()
** location: display.cpp
** Description:   Delivers the battery value from 1-100
**
** NOTE: No battery monitoring circuit is connected on this custom board.
**       Returns 100% as a placeholder. If you add a voltage divider to an
**       ADC pin later, update this function to read it.
***************************************************************************************/
int getBattery() {
    // TODO: implement ADC reading if you add a battery voltage divider
    // Example: int voltage = analogReadMilliVolts(BAT_ADC_PIN);
    return 100;
}

/*********************************************************************
**  Function: _setBrightness
**  location: settings.cpp
**  Set TFT backlight brightness (0-100)
**********************************************************************/
void _setBrightness(uint8_t brightval) {
    if (brightval == 0) {
        analogWrite(TFT_BL, 0);
    } else if (brightval > 99) {
        analogWrite(TFT_BL, 255);
    } else {
        int bl = MINBRIGHT + round(((255 - MINBRIGHT) * brightval / 100));
        analogWrite(TFT_BL, bl);
    }
}

/*********************************************************************
** Function: InputHandler
** Handles the variables:
**   PrevPress, NextPress, SelPress, AnyKeyPress, EscPress,
**   UpPress, DownPress, PrevPagePress, NextPagePress
**
** Button mapping (5-way navigation):
**   LEFT  (40) -> Prev
**   RIGHT (41) -> Next
**   UP    (38) -> Up / PrevPage
**   DOWN  (39) -> Down / NextPage
**   MID   (42) -> Select
**   SET   (0)  -> Esc / Back
**   LEFT+RIGHT -> Esc (alternative)
**********************************************************************/
void InputHandler(void) {
    static unsigned long tm = 0;
    if (millis() - tm < 200 && !LongPress) return;

    bool _u = digitalRead(UP_BTN);
    bool _d = digitalRead(DW_BTN);
    bool _l = digitalRead(L_BTN);
    bool _r = digitalRead(R_BTN);
    bool _s = digitalRead(SEL_BTN);
    bool _b = digitalRead(BK_BTN);

    // If any button is pressed, wake screen and set AnyKeyPress
    if (!_s || !_u || !_d || !_r || !_l || !_b) {
        tm = millis();
        if (!wakeUpScreen()) AnyKeyPress = true;
        else return;
    }

    // Individual button actions (active LOW -> !)
    if (!_l) { PrevPress = true; }
    if (!_r) { NextPress = true; }
    if (!_u) {
        UpPress = true;
        PrevPagePress = true;
    }
    if (!_d) {
        DownPress = true;
        NextPagePress = true;
    }
    if (!_s) { SelPress = true; }
    if (!_b) { EscPress = true; }

    // Left + Right together also acts as Esc
    if (!_l && !_r) {
        EscPress = true;
        NextPress = false;
        PrevPress = false;
    }
}

/*********************************************************************
** Function: powerOff
** location: mykeyboard.cpp
** Turns off the device by entering deep sleep.
** Wake up by pressing the SET (BACK) button.
**********************************************************************/
void powerOff() {
    esp_sleep_enable_ext0_wakeup((gpio_num_t)BK_BTN, BTN_ACT);
    esp_deep_sleep_start();
}

/*********************************************************************
** Function: goToDeepSleep
** location: mykeyboard.cpp
** Puts the device into DeepSleep
**********************************************************************/
void goToDeepSleep() { powerOff(); }

/*********************************************************************
** Function: checkReboot
** location: mykeyboard.cpp
** Btn logic to turn off the device.
** Hold BACK (SET) + MID (SELECT) for 3 seconds to power off.
**********************************************************************/
void checkReboot() {
    int countDown = 0;

    /* Long press power off: hold BK_BTN + SEL_BTN for 3 seconds */
    if (digitalRead(BK_BTN) == BTN_ACT && digitalRead(SEL_BTN) == BTN_ACT) {
        uint32_t time_count = millis();

        while (digitalRead(BK_BTN) == BTN_ACT && digitalRead(SEL_BTN) == BTN_ACT) {
            if (millis() - time_count > 500) {
                if (countDown == 0) {
                    int textWidth = tft.textWidth("PWR OFF IN 3/3", 1);
                    tft.fillRect(tftWidth / 2 - textWidth / 2, 7, textWidth, 18, bruceConfig.bgColor);
                }
                tft.setTextSize(1);
                tft.setTextColor(bruceConfig.priColor, bruceConfig.bgColor);
                countDown = (millis() - time_count) / 1000 + 1;

                if (countDown < 4) {
                    tft.drawCentreString("PWR OFF IN " + String(countDown) + "/3", tftWidth / 2, 12, 1);
                } else {
                    tft.fillScreen(bruceConfig.bgColor);
                    while (digitalRead(BK_BTN) == BTN_ACT || digitalRead(SEL_BTN) == BTN_ACT);
                    delay(200);
                    powerOff();
                }
                delay(10);
            }
        }

        // Clear text after releasing the buttons
        delay(30);
        if (millis() - time_count > 500) {
            tft.fillRect(60, 12, tftWidth - 60, tft.fontHeight(1), bruceConfig.bgColor);
            drawStatusBar();
        }
    }
}

/***************************************************************************************
** Function name: isCharging()
** Description:   Determines if the device is charging
**
** NOTE: No charging detection circuit is present on this custom board.
***************************************************************************************/
bool isCharging() { return false; }
