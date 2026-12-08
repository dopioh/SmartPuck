#include <math.h>
#include <stddef.h>
#include "raylib.h"
#include "render_brain.h"

#define WIN_W 800
#define WIN_H 600
#define NEURON_RADIUS 20
#define FONT_SIZE 13
#define TITLE_SIZE 20
#define FONT_PATH "/System/Library/Fonts/SFNS.ttf"
#define FONT_LOAD_SIZE 64

static Font font;

static const char* SENSOR_NAMES[NB_SENSORS] = {"danger haut", "danger bas", "danger gauche", "danger droite", "feed dy", "feed dx"};
static const char* MOVE_NAMES[NB_MOVE] = {"HAUT", "BAS", "GAUCHE", "DROITE"};

static Vector2 neuron_pos(int layer, int i, int n) {
    Vector2 pos;
    pos.x = (float)(layer + 1) * WIN_W / 4;
    pos.y = (float)(i + 1) * WIN_H / (n + 1);
    return pos;
}

static void draw_text(const char* text, float x, float y, float size, Color color) {
    DrawTextEx(font, text, (Vector2){x, y}, size, 0, color);
}

static float text_width(const char* text, float size) {
    return MeasureTextEx(font, text, size, 0).x;
}

static double clamp1(double v) {
    if (v > 1) return 1;
    if (v < -1) return -1;
    return v;
}

static Color value_to_color(double v) {
    v = clamp1(v);
    unsigned char alpha = (unsigned char)(fabs(v) * 255);
    if (v < 0) {
        return (Color){230, 41, 55, alpha};
    }
    return (Color){0, 170, 70, alpha};
}

static void draw_link(Vector2 from, Vector2 to, double weight) {
    float thickness = 1.0f + 3.0f * (float)fabs(clamp1(weight));
    DrawLineEx(from, to, thickness, value_to_color(weight));
}

static void draw_neuron(Vector2 pos, double value) {
    DrawCircleV(pos, NEURON_RADIUS, WHITE);
    DrawCircleV(pos, NEURON_RADIUS, value_to_color(value));
    DrawCircleLines((int)pos.x, (int)pos.y, NEURON_RADIUS, GRAY);

    const char* text = TextFormat("%.2f", value);
    draw_text(text, pos.x - text_width(text, FONT_SIZE) / 2, pos.y - FONT_SIZE / 2.0f, FONT_SIZE, BLACK);
}

void brain_window(void) {
    SetConfigFlags(FLAG_MSAA_4X_HINT | FLAG_WINDOW_HIGHDPI);
    InitWindow(WIN_W, WIN_H, "wake up smartpuck!");
    SetTargetFPS(60);

    font = LoadFontEx(FONT_PATH, FONT_LOAD_SIZE, NULL, 0);
    GenTextureMipmaps(&font.texture);
    SetTextureFilter(font.texture, TEXTURE_FILTER_TRILINEAR);
}

void draw_brain(const Brain* b, const BrainNeuronValues* bnv, const double* sensors) {
    BeginDrawing();
    ClearBackground(WHITE);
    draw_text("smartpuck's neural network", 10, 10, TITLE_SIZE, BLACK);

    for (int i = 0; i < NB_HIDDEN_NEURON; i++) {
        for (int j = 0; j < NB_SENSORS; j++) {
            draw_link(neuron_pos(0, j, NB_SENSORS), neuron_pos(1, i, NB_HIDDEN_NEURON), b->w_hidden[i][j]);
        }
    }
    for (int i = 0; i < NB_MOVE; i++) {
        for (int j = 0; j < NB_HIDDEN_NEURON; j++) {
            draw_link(neuron_pos(1, j, NB_HIDDEN_NEURON), neuron_pos(2, i, NB_MOVE), b->w_output[i][j]);
        }
    }

    for (int i = 0; i < NB_SENSORS; i++) {
        Vector2 pos = neuron_pos(0, i, NB_SENSORS);
        draw_neuron(pos, sensors[i]);
        draw_text(SENSOR_NAMES[i], pos.x - NEURON_RADIUS - 10 - text_width(SENSOR_NAMES[i], FONT_SIZE), pos.y - FONT_SIZE / 2.0f, FONT_SIZE, DARKGRAY);
    }

    for (int i = 0; i < NB_HIDDEN_NEURON; i++) {
        draw_neuron(neuron_pos(1, i, NB_HIDDEN_NEURON), bnv->hidden_neuron_value[i]);
    }

    int best = 0;
    for (int i = 1; i < NB_MOVE; i++) {
        if (bnv->output_neuron_value[i] > bnv->output_neuron_value[best]) {
            best = i;
        }
    }

    for (int i = 0; i < NB_MOVE; i++) {
        Vector2 pos = neuron_pos(2, i, NB_MOVE);
        draw_neuron(pos, bnv->output_neuron_value[i]);
        Color label_color = DARKGRAY;
        if (i == best) {
            DrawRing(pos, NEURON_RADIUS + 3, NEURON_RADIUS + 7, 0, 360, 32, GOLD);
            label_color = BLACK;
        }
        draw_text(MOVE_NAMES[i], pos.x + NEURON_RADIUS + 12, pos.y - FONT_SIZE / 2.0f, FONT_SIZE, label_color);
    }

    EndDrawing();
}

int brain_window_should_close(void) {
    return WindowShouldClose();
}

void brain_window_close(void) {
    UnloadFont(font);
    CloseWindow();
}
