#include <allegro5/allegro.h>
#include <allegro5/allegro_image.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_ttf.h>
#include <allegro5/allegro_audio.h>
#include <allegro5/allegro_acodec.h>
#include <iostream>
#include <cstdlib>
#include <ctime>

const int SCREEN_W = 1280;
const int SCREEN_H = 720;
const int FPS = 60;
const int SHIP_SIZE = 80;

// --- STRUCTURES ---
struct Player {
    float x, y;
    float speed;
    int score;
    ALLEGRO_BITMAP* image;
    float angle;

    // Animation Variables (Fulfills Section 7 Requirement)
    ALLEGRO_BITMAP* frames[8];
    int curFrame;
    int frameCount;
    int frameDelay;
    int maxFrames;
    bool isAnimated;
};

struct Laser {
    float x, y;
    float speed;
    bool active;
    int owner;
};

struct Star {
    float x, y;
    float speed;
};

bool checkCollision(float x1, float y1, int w1, int h1, float x2, float y2, int w2, int h2) {
    return (x1 < x2 + w2 && x1 + w1 > x2 && y1 < y2 + h2 && y1 + h1 > y2);
}

// Draws the ship, handling both Static images and Animated Sprite Sheets
void drawShip(Player& p) {
    ALLEGRO_BITMAP* bmpToDraw = p.isAnimated ? p.frames[p.curFrame] : p.image;
    if (!bmpToDraw) return;

    float orig_w = al_get_bitmap_width(bmpToDraw);
    float orig_h = al_get_bitmap_height(bmpToDraw);
    float scale = SHIP_SIZE / orig_w;

    al_draw_scaled_rotated_bitmap(
        bmpToDraw,
        orig_w / 2.0f, orig_h / 2.0f,
        p.x + (SHIP_SIZE / 2.0f), p.y + (SHIP_SIZE / 2.0f),
        scale, scale,
        p.angle,
        0
    );
}

int main() {
    // 1. INITIALIZATION
    al_init();
    al_install_keyboard();
    al_install_mouse();
    al_init_image_addon();
    al_init_primitives_addon();
    al_init_font_addon();
    al_init_ttf_addon();
    al_install_audio();     // Section 5
    al_init_acodec_addon(); // Section 5
    al_reserve_samples(10);
    srand(time(NULL));

    ALLEGRO_DISPLAY* display = al_create_display(SCREEN_W, SCREEN_H);
    ALLEGRO_TIMER* timer = al_create_timer(1.0 / FPS);
    ALLEGRO_EVENT_QUEUE* queue = al_create_event_queue();

    al_register_event_source(queue, al_get_keyboard_event_source());
    al_register_event_source(queue, al_get_mouse_event_source());
    al_register_event_source(queue, al_get_display_event_source(display));
    al_register_event_source(queue, al_get_timer_event_source(timer));

    // 2. LOAD ASSETS
    ALLEGRO_BITMAP* ship2Img = al_load_bitmap("assets/ship2.png");
    ALLEGRO_BITMAP* sheet = al_load_bitmap("assets/ship_sheet.png"); // The sprite sheet you showed me!
    ALLEGRO_FONT* font = al_create_builtin_font();

    // Load Sounds
    ALLEGRO_SAMPLE* sfxLaser = al_load_sample("assets/laser.wav");
    ALLEGRO_SAMPLE* sfxExplosion = al_load_sample("assets/explosion.wav");

    // 3. SETUP PLAYERS
    // FIXED ROTATION: P1 gets -1.57 (Right), P2 gets +1.57 (Left)
    Player p1 = { 100, SCREEN_H / 2, 7.0f, 0, nullptr, -1.5708f, {nullptr}, 0, 0, 4, 8, false };
    Player p2 = { SCREEN_W - 180, SCREEN_H / 2, 0.0f, 0, ship2Img, 1.5708f, {nullptr}, 0, 0, 0, 0, false };

    // Slice the Sprite Sheet into 8 frames for Player 1 (Section 7)
    if (sheet) {
        p1.isAnimated = true;
        int frameW = al_get_bitmap_width(sheet) / 8;
        int frameH = al_get_bitmap_height(sheet);
        for (int i = 0; i < 8; i++) {
            p1.frames[i] = al_create_sub_bitmap(sheet, i * frameW, 0, frameW, frameH);
        }
    }
    else {
        // Fallback if sheet fails to load
        p1.image = al_load_bitmap("assets/ship1.png");
    }

    Laser lasers[20] = { 0 };
    Star stars[150];
    for (int i = 0; i < 150; i++) {
        stars[i] = { (float)(rand() % SCREEN_W), (float)(rand() % SCREEN_H), (float)((rand() % 4) + 1) };
    }

    bool keys[4] = { false, false, false, false }; // W, S, A, D
    bool running = true;
    bool redraw = true;
    al_start_timer(timer);

    // 4. MAIN GAME LOOP
    while (running) {
        ALLEGRO_EVENT ev;
        al_wait_for_event(queue, &ev);

        // --- INPUT HANDLING ---
        if (ev.type == ALLEGRO_EVENT_KEY_DOWN) {
            if (ev.keyboard.keycode == ALLEGRO_KEY_W) keys[0] = true;
            if (ev.keyboard.keycode == ALLEGRO_KEY_S) keys[1] = true;
            if (ev.keyboard.keycode == ALLEGRO_KEY_A) keys[2] = true;
            if (ev.keyboard.keycode == ALLEGRO_KEY_D) keys[3] = true;

            if (ev.keyboard.keycode == ALLEGRO_KEY_SPACE) {
                for (int i = 0; i < 20; i++) {
                    if (!lasers[i].active) {
                        lasers[i] = { p1.x + SHIP_SIZE, p1.y + (SHIP_SIZE / 2), 15.0f, true, 1 };
                        if (sfxLaser) al_play_sample(sfxLaser, 0.5, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, NULL);
                        break;
                    }
                }
            }
        }
        else if (ev.type == ALLEGRO_EVENT_KEY_UP) {
            if (ev.keyboard.keycode == ALLEGRO_KEY_W) keys[0] = false;
            if (ev.keyboard.keycode == ALLEGRO_KEY_S) keys[1] = false;
            if (ev.keyboard.keycode == ALLEGRO_KEY_A) keys[2] = false;
            if (ev.keyboard.keycode == ALLEGRO_KEY_D) keys[3] = false;
            if (ev.keyboard.keycode == ALLEGRO_KEY_ESCAPE) running = false;
        }

        // Player 2 (Mouse)
        if (ev.type == ALLEGRO_EVENT_MOUSE_AXES) {
            p2.x = ev.mouse.x - (SHIP_SIZE / 2);
            p2.y = ev.mouse.y - (SHIP_SIZE / 2);
        }
        if (ev.type == ALLEGRO_EVENT_MOUSE_BUTTON_DOWN) {
            if (ev.mouse.button == 1) { // Left Click
                for (int i = 0; i < 20; i++) {
                    if (!lasers[i].active) {
                        lasers[i] = { p2.x, p2.y + (SHIP_SIZE / 2), -15.0f, true, 2 };
                        if (sfxLaser) al_play_sample(sfxLaser, 0.5, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, NULL);
                        break;
                    }
                }
            }
        }
        if (ev.type == ALLEGRO_EVENT_DISPLAY_CLOSE) running = false;

        // --- GAME LOGIC ---
        if (ev.type == ALLEGRO_EVENT_TIMER) {
            // Player 1 Animation Ticker
            if (p1.isAnimated) {
                p1.frameCount++;
                if (p1.frameCount >= p1.frameDelay) {
                    p1.curFrame++;
                    if (p1.curFrame >= p1.maxFrames) p1.curFrame = 0;
                    p1.frameCount = 0;
                }
            }

            // Move Player 1
            if (keys[0] && p1.y > 0) p1.y -= p1.speed;
            if (keys[1] && p1.y < SCREEN_H - SHIP_SIZE) p1.y += p1.speed;
            if (keys[2] && p1.x > 0) p1.x -= p1.speed;
            if (keys[3] && p1.x < (SCREEN_W / 2) - SHIP_SIZE) p1.x += p1.speed;

            // Move Stars
            for (int i = 0; i < 150; i++) {
                stars[i].x -= stars[i].speed;
                if (stars[i].x < 0) {
                    stars[i].x = SCREEN_W;
                    stars[i].y = rand() % SCREEN_H;
                }
            }

            // Move Lasers & Check Collisions
            for (int i = 0; i < 20; i++) {
                if (lasers[i].active) {
                    lasers[i].x += lasers[i].speed;
                    if (lasers[i].x < 0 || lasers[i].x > SCREEN_W) lasers[i].active = false;

                    // Collision with P2
                    if (lasers[i].owner == 1 && checkCollision(lasers[i].x, lasers[i].y, 25, 6, p2.x, p2.y, SHIP_SIZE, SHIP_SIZE)) {
                        lasers[i].active = false;
                        p1.score++;
                        if (sfxExplosion) al_play_sample(sfxExplosion, 1.0, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, NULL);
                    }
                    // Collision with P1
                    if (lasers[i].owner == 2 && checkCollision(lasers[i].x, lasers[i].y, 25, 6, p1.x, p1.y, SHIP_SIZE, SHIP_SIZE)) {
                        lasers[i].active = false;
                        p2.score++;
                        if (sfxExplosion) al_play_sample(sfxExplosion, 1.0, 0.0, 1.0, ALLEGRO_PLAYMODE_ONCE, NULL);
                    }
                }
            }
            redraw = true;
        }

        // --- DRAWING ---
        if (redraw && al_is_event_queue_empty(queue)) {
            al_clear_to_color(al_map_rgb(5, 5, 15)); // Deep space black/blue

            // Draw Stars
            for (int i = 0; i < 150; i++) {
                int brightness = (stars[i].speed / 4.0f) * 255;
                al_draw_pixel(stars[i].x, stars[i].y, al_map_rgba(brightness, brightness, brightness, brightness));
            }

            // Draw Ships 
            drawShip(p1);
            drawShip(p2);

            // Draw Lasers
            for (int i = 0; i < 20; i++) {
                if (lasers[i].active) {
                    if (lasers[i].owner == 1) {
                        al_draw_filled_rectangle(lasers[i].x, lasers[i].y - 2, lasers[i].x + 25, lasers[i].y + 4, al_map_rgb(0, 255, 0));
                        al_draw_filled_rectangle(lasers[i].x + 2, lasers[i].y, lasers[i].x + 23, lasers[i].y + 2, al_map_rgb(255, 255, 255));
                    }
                    else {
                        al_draw_filled_rectangle(lasers[i].x, lasers[i].y - 2, lasers[i].x + 25, lasers[i].y + 4, al_map_rgb(255, 0, 0));
                        al_draw_filled_rectangle(lasers[i].x + 2, lasers[i].y, lasers[i].x + 23, lasers[i].y + 2, al_map_rgb(255, 255, 255));
                    }
                }
            }

            // Draw UI
            al_draw_textf(font, al_map_rgb(0, 255, 0), 50, 20, 0, "PLAYER 1 (WASD/SPACE): %d", p1.score);
            al_draw_textf(font, al_map_rgb(255, 0, 0), SCREEN_W - 300, 20, 0, "PLAYER 2 (MOUSE): %d", p2.score);
            al_draw_line(SCREEN_W / 2, 0, SCREEN_W / 2, SCREEN_H, al_map_rgba(255, 255, 255, 50), 2);

            al_flip_display();
            redraw = false;
        }
    }

    // 5. CLEANUP
    if (p1.isAnimated) { for (int i = 0; i < 8; i++) al_destroy_bitmap(p1.frames[i]); }
    if (p1.image) al_destroy_bitmap(p1.image);
    al_destroy_bitmap(ship2Img);
    al_destroy_bitmap(sheet);
    if (sfxLaser) al_destroy_sample(sfxLaser);
    if (sfxExplosion) al_destroy_sample(sfxExplosion);
    al_destroy_font(font);
    al_destroy_timer(timer);
    al_destroy_event_queue(queue);
    al_destroy_display(display);

    return 0;
}