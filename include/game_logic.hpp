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

constexpr char types[7] {'I', 'T', 'J', 'L', 'O', 's','z'};

class GameState {
public:
    int score_;
    Window window_;
    Figure figure_;
    Figure next_figure_;

    GameState() : score_(0), figure_(types[random(0,7)]), next_figure_(types[random(0,7)]) {
        next_figure_.kill_blocks();
    };


    void set_Pixels_from_Block(const Block &block);
};

int PixelToBlockX(int pos_x) ;
int PixelToBlockY(int pos_y) ;

int Block_To_PixelX(int pos_x, int pointer);
int Block_To_PixelY(int pos_y, int pointer) ;

class GameRender {
    public:
    GameRender(U8G2 &display) : u8g2(display) {}

    GameRender(const GameState & state);

    void refresh_window(GameState &state);
    void display_next_figure(GameState &state);

    private:
    U8G2& u8g2;
};

class GameLogic {
public:
    GameState &state_;

    GameLogic(GameState &state) : state_(state) {};

    void can_block_fall(int time);
    bool can_block_move_R();
    bool can_block_move_L();
    void can_block_rotate();
    void new_figure();
    void clear_lane(GameState &state);
};


void draw_frame();

#endif //APLIKACJA_TETRIS_GAME_LOGIC_HPP