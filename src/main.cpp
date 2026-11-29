#include <Arduino.h>
#include <U8g2lib.h>
#include "game_logic.hpp"

// Inicjalizacja ekranu SH1106 128x64 dla I2C
U8G2_SH1106_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0, /* reset=*/ U8X8_PIN_NONE);



constexpr uint8_t BTN_PIN_R = 5;
constexpr uint8_t BTN_PIN_L = 3;
constexpr uint8_t BTN_PIN_Rotate = 2;
constexpr uint8_t BTN_PIN_Fall = 4;



GameLogic game;
MainMenu main_menu;
MainControler main_controler(game, main_menu);

void setup() {
   Serial.begin(9600);
   u8g2.begin();

   u8g2.setDisplayRotation(U8G2_R3); // Obrót o 270 stopni

   randomSeed(2138);

   main_controler.MenuInitialize();


   pinMode(BTN_PIN_R, INPUT_PULLUP);
   pinMode(BTN_PIN_L, INPUT_PULLUP);
   pinMode(BTN_PIN_Rotate, INPUT_PULLUP);
   pinMode(BTN_PIN_Fall, INPUT_PULLUP);
   u8g2.sendBuffer();
}

int current_frame = 0;

void loop() {
   if (main_controler.display_state() == ScreenState::GameScreen) {
      static unsigned long lastPressL = 0;
      static unsigned long lastPressR = 0;
      static unsigned long lastPressRotate = 0;
      static unsigned long lastPressFall = 0;

      if (current_frame > change_time - 5 * game.get_level() + 2) {
         current_frame = 0;
      }


      //wartosc 250 milisekundy zanim przycisk odbierze kolejne wcisniecie
      if (digitalRead(BTN_PIN_R) == LOW && millis() - lastPressR > 150) {
         game.can_block_move_R();
         refresh_window(game);
         lastPressR = millis();
      }
      if (digitalRead(BTN_PIN_L) == LOW && millis() - lastPressL > 150) {
         game.can_block_move_L();
         refresh_window(game);
         lastPressL = millis();
      }

      if (digitalRead(BTN_PIN_Rotate) == LOW && millis() - lastPressRotate > 150) {
         game.can_block_rotate();
         refresh_window(game);
         lastPressRotate = millis();
      }
      if (digitalRead(BTN_PIN_Fall) == LOW && millis() - lastPressFall > 150) {
         game.can_block_fall_forced();
      }

      game.can_block_fall(current_frame, main_controler);
      current_frame = current_frame + 3;
   }

   if (main_controler.display_state() == ScreenState::MenuScreen) {
      static unsigned long lastPressButton = 0;

      main_menu.display_selected_button();

      if ((digitalRead(BTN_PIN_L) == LOW || digitalRead(BTN_PIN_R) == LOW) && millis() - lastPressButton > 250) {
         main_menu.change_button();
         lastPressButton = millis();
      }
      if (digitalRead(BTN_PIN_Rotate) == LOW) {
         main_menu.press_button(main_controler);
      }
   }
}