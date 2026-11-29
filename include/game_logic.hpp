//
// Created by konrad on 12.11.2026.
//

#ifndef APLIKACJA_TETRIS_GAME_LOGIC_HPP
#define APLIKACJA_TETRIS_GAME_LOGIC_HPP


#include "block.hpp"
#include "grid.hpp"

#include <Arduino.h>
#include <U8g2lib.h>

extern U8G2_SH1106_128X64_NONAME_F_HW_I2C u8g2;


class MainControler;

class GameLogic {
public:
    long int score_;
    int cleared_lanes_;
    Window window_;
    char types[7] {'I', 'T', 'J', 'L', 'O', 's','z'};
    Figure figure_;
    Figure next_figure_;

    GameLogic() : score_(0), cleared_lanes_(0),figure_(types[random(0,7)]), next_figure_(types[random(0,7)]) {
        next_figure_.kill_blocks();
    };

    void new_Game();

    static int PixelToBlockX(int pos_x) ;
    static int PixelToBlockY(int pos_y) ;

    static int Block_To_PixelX(int pos_x, int pointer);
    static int Block_To_PixelY(int pos_y, int pointer) ;

    void set_Pixels_from_Block(const Block &block);

    int get_level() const;
    void can_block_fall(int time, MainControler& main_controler);
    void can_block_fall_forced();
    bool can_block_move_R();
    bool can_block_move_L();

    void can_block_rotate();

    void display_next_figure();
    void display_lvl() const;
    void display_score() const;

    void new_figure();
    void can_new_figure(MainControler& main_controler);
};

void refresh_window(GameLogic &game);
void clear_lane(GameLogic &game, int row_y);

void draw_frame();

enum class ScreenState{
    MenuScreen,
    GameScreen
};


class MainMenu {
    int selection = 0;
public:
    void MainFrame();
    void play_button();

    void change_button() {selection++;};
    void display_selected_button();
    void press_button(MainControler& controler);
};

class MainControler {
    GameLogic &game_;
    MainMenu &main_menu_;
    ScreenState state_ = ScreenState::MenuScreen;

    public:
    MainControler(GameLogic &game, MainMenu &main_menu) : game_(game), main_menu_(main_menu) {};
    void GameInitialize();
    void MenuInitialize();
    ScreenState display_state() const {if (state_ == ScreenState::MenuScreen) {return ScreenState::MenuScreen;} else {return ScreenState::GameScreen;};}
};


#endif //APLIKACJA_TETRIS_GAME_LOGIC_HPP