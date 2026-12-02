//
// Created by konrad on 12.11.2026.
//

#include "../include/game_logic.hpp"


int PixelToBlockX(int const pos_x) {
    const int block_pos_x = pos_x/size_of_Block;
    return block_pos_x;
}

int PixelToBlockY(int const pos_y) {
    const int block_pos_y = pos_y/size_of_Block;
    return block_pos_y;
}

int Block_To_PixelX(int const pos_x, int const pointer) {
    if (pointer < 0 || pointer >= size_of_Block) {
        return -1;
    }
    const int local_x = pointer % size_of_Block_side;
    // wartosc po local_x odpowiada za umieszczenie planszy na ekranie,
    // '+' przesuwa w prawo, '-' w lewo
    return pos_x * size_of_Block_side + local_x;
}

int Block_To_PixelY(int const pos_y, int const pointer) {
    if (pointer < 0 || pointer >= size_of_Block) {
        return -1;
    }
    const int local_y = pointer / size_of_Block_side;
    return pos_y * size_of_Block_side + local_y;
    // wartosc po local_y odpowiada za umieszczenie planszy na ekranie,
    // '+' przesuwa w dol, '-' w gore
}

void GameState::set_Pixels_from_Block(const Block &block) {
    window_.set(block.x_, block.y_, true);
}


void GameLogic::new_figure() {
    state_.figure_ = state_.next_figure_;
    state_.figure_.alive_blocks();
    state_.next_figure_ = Figure(types[random(0,7)]);
    state_.next_figure_.kill_blocks();
}


void GameLogic::can_block_fall(int const time) {
    if (time == change_time) {
        bool check = true;
        for (const auto it : state_.figure_.blocks_) {
            if (it.y_ == 19 || state_.window_.check(it.x_, it.y_ + 1) == true ) {
                check = false;
                break;
            }
        }
        if (check) {
            for (auto &it : state_.figure_.blocks_) {
                it.fall();
            }
        }
        else {
            for (auto &it : state_.figure_.blocks_) {
                it.alive_ = false;
                state_.set_Pixels_from_Block(it);
            }
            clear_lane(state_);
            new_figure();
        }
    }
}


bool GameLogic::can_block_move_R() {
    bool check = true;
    for (const auto &block : state_.figure_.blocks_) {
        if (state_.window_.check(block.x_ + 1, block.y_) == true || block.x_ >= 9) {
            check = false;
            break;
        }
    }
    if (check) {
        state_.figure_.move_R();
    }
    return check;
}

bool GameLogic::can_block_move_L() {
    bool check = true;
    for (const auto & block : state_.figure_.blocks_) {
        if (state_.window_.check(block.x_ - 1, block.y_) == true || block.x_ <= 0) {
            check = false;
            break;
        }
    }
    if (check) {
        state_.figure_.move_L();
    }
    return check;
}


void GameLogic::can_block_rotate() {
    int shift = 0;
    for (const auto &block : state_.figure_.blocks_) {
        if (block.alive_ == true) {
            int dx = block.x_ - state_.figure_.blocks_[1].x_;
            int dy = block.y_ - state_.figure_.blocks_[1].y_;
            int const temp = dx;
            dx = -dy;
            dy = temp;
            if  (state_.figure_.blocks_[1].x_ + dx >= 9) {
                const int max = state_.figure_.blocks_[1].x_ + dx - 9;
                if (max > shift){shift = max;};
            }
            if  (state_.figure_.blocks_[1].x_ + dx <= 0) {
                const int min = 0 + state_.figure_.blocks_[1].x_ + dx;
                if (min < shift) {shift = min;}
            }
            if (state_.window_.check(state_.figure_.blocks_[1].x_ + dx, state_.figure_.blocks_[1].y_ + dy) == true) {
                shift = -3;
            }
            if (state_.figure_.blocks_[1].y_ + dy >= 19 || state_.figure_.blocks_[1].y_ + dy <= 0) {shift = -3;}
        }
    }
    switch (shift) {
        case 0: {
            state_.figure_.rotate();
            break;
        }
        case 1: {
            const bool check = can_block_move_L();
            if (check){state_.figure_.rotate();}
            break;
        }
        case 2: {
            const bool check_1 = can_block_move_L();
            if (check_1) {
                const bool check_2 = can_block_move_L();
                if (check_2){ state_.figure_.rotate();}
                else {state_.figure_.move_R();}
            }
                break;
        }
        case -1: {
            const bool check = can_block_move_R();
            if (check) {
                state_.figure_.rotate();
                break;
            }
        }
        case -2: {
            const bool check_1 = can_block_move_R();
            if (check_1) {
                const bool check_2 = can_block_move_R();
                if (check_2){ state_.figure_.rotate();}
                else {state_.figure_.move_L();}
            }
            break;
        }
        default : break;
    }
}



void draw_frame() {
    u8g2.setDrawColor(1);
    u8g2.drawBox(Game_Window_width * size_of_Block_side, 0, size_of_Block_side, Game_Window_height * size_of_Block_side);
    //rysowanie lini pionowej oddzielajacej plansze gry od nastepnej figury

    u8g2.setDrawColor(1);
    u8g2.drawBox(0, Game_Window_height * size_of_Block_side,Window_width,size_of_Block_side);

    // rysowanie lini dzielacej pionowo ekran OLED
}

void GameRender::display_next_figure(GameState &state) {
    for (const auto &it : state.next_figure_.blocks_) {
        const int pos_x = Block_To_PixelX(it.x_, 0) + 31;
        const int pos_y = Block_To_PixelY(it.y_, 0) + 32;
        // dodawanie do zmiennych pos_x, pos_y w celu ustawienia pozycji pokazywania sie nastepnych figur
        u8g2.setDrawColor(1);
        u8g2.drawBox(pos_x, pos_y, size_of_Block_side, size_of_Block_side);
        u8g2.setDrawColor(0);
        u8g2.drawBox(pos_x + 1, pos_y + 1, size_of_Block_side - 2, size_of_Block_side - 2);
    }
    //wysiwetlenie napisu NEXT
    u8g2.setFont(u8g2_font_5x7_tf);
    u8g2.setDrawColor(1);
    u8g2.setCursor(45, 24);
    u8g2.print("NEXT");
}


void GameRender::refresh_window(GameState &state) {
    u8g2.clearBuffer();
    draw_frame();
    for (int y = 0; y < Game_Window_height; y++) {
        for (int x = 0; x < Game_Window_width; x++) {
            if (state.window_.check(x, y) == true) {
                u8g2.setDrawColor(1);
                u8g2.drawBox(Block_To_PixelX(x, 0), Block_To_PixelY(y, 0), size_of_Block_side, size_of_Block_side);
                u8g2.setDrawColor(0);
                u8g2.drawBox(Block_To_PixelX(x, size_of_Block_side + 1), Block_To_PixelY(y, size_of_Block_side + 1),
                    size_of_Block_side - 2, size_of_Block_side - 2);
            }
        }
    }
    for (const auto block : state.figure_.blocks_) {
        if (block.alive_ == true) {
            u8g2.setDrawColor(1);
            u8g2.drawBox(Block_To_PixelX(block.x_, 0), Block_To_PixelY(block.y_, 0), size_of_Block_side, size_of_Block_side);
            u8g2.setDrawColor(0);
            u8g2.drawBox(Block_To_PixelX(block.x_, size_of_Block_side + 1), Block_To_PixelY(block.y_, size_of_Block_side + 1),
                size_of_Block_side - 2, size_of_Block_side - 2);
        }
    }
    display_next_figure(state);
    u8g2.sendBuffer();
}


void GameLogic::clear_lane(GameState &state) {
    for (int y = 0; y < Game_Window_height; y++) {
        int check = 0;
        for (int x = 0; x < Game_Window_width; x++) {
            if (state.window_.check(x, y) == true) {
                check++;
            }
        }
        if (check == Game_Window_width) {
            for (int y_idx = y; y_idx > 0; y_idx--) {
                for (int x = 0; x < Game_Window_width; x++) {
                    const bool upper_val = state.window_.check(x, y_idx - 1);
                    state.window_.set(x, y_idx, upper_val);
                }
            }
            for (int x = 0; x < Game_Window_width; x++) {
                state.window_.set(x, 0, false);
            }
        }
    }
}
