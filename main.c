// This is my first raylib project made with the help of this video : https://www.youtube.com/watch?v=HQmhBtxuOog

#include <stdio.h>
#include <string.h>
#include <tgmath.h>

#include "raylib.h"

#define WIDTH 1100
#define HEIGHT 800

#define MASS_RADIUS 10
#define LINE_THICKNESS 5
#define L1 200
#define L2 180
#define G 1000
#define TRACE_LEN 120
#define TRACE_THICKNESS 4

int current_trace_length = 0;
Vector2 trace[TRACE_LEN];


float l1, l2, phi1, phi2, phi1_d, phi2_d, phi1_dd, phi2_dd, m1, m2;


Vector2 start_pos = (Vector2) {WIDTH/2, HEIGHT/3};

Vector2 get_end(Vector2 start, float l, float phi)
{
    return (Vector2){start.x + l * sinf(phi), start.y + l * cosf(phi)};
}




// Used to draw a single pendulum which is a line and a circle at the end
void draw_pendulum(float l, Vector2 start, float phi)
{
    DrawCircle(start.x, start.y, MASS_RADIUS/2, GRAY);
    Vector2 end = get_end(start, l, phi);
    DrawLineEx(start, end, LINE_THICKNESS, GRAY);
    DrawCircle(end.x, end.y, MASS_RADIUS, RED);
}



// Draws the lines and the spheres of the double pendulum as well as a trace from the previous positions of the second sphere
void draw_double_pendulum(Vector2 start, float phi1, float phi2, float l1, float l2)
{
    Vector2 end_l1 = get_end(start, l1, phi1);
    Vector2 end_l2 = get_end(end_l1, l2, phi2);

    draw_pendulum(l2, end_l1, phi2);

    draw_pendulum(l1, start, phi1);


    if (current_trace_length < TRACE_LEN) current_trace_length++;

    Vector2 trace_copy[TRACE_LEN];
    memcpy(trace_copy, trace, TRACE_LEN * sizeof(Vector2));

    for (int i = 1; i < current_trace_length; i++)
    {
        trace[i] = trace_copy[i-1];
    }

    trace[0] = end_l2;
    // visualize trace
    Color color = ORANGE;
    for (int i = 0; i < TRACE_LEN; ++i)
    {
        color.a = (unsigned char)((float)0xFF * (float)(1-i)/(float)current_trace_length);
        DrawRectangleV(trace[i], (Vector2){TRACE_THICKNESS, TRACE_THICKNESS}, color);
    }
}


// Used to calculate theta 1 and theta 2 and update the phi1 and phi2 angles for every frame of the simulation
void step(float dt)
{
    // theta 1
    phi1_dd = (-G * (2*m1+m2)*sinf(phi1) - m2*G*sinf(phi1-2*phi2)-2*sinf(phi1-phi2)*m2*
        (phi2_d*phi2_d*l2 + phi1_d*phi1_d*l1*cosf(phi1-phi2))) / (l1 * (2*m1+m2-m2*cosf(2*phi1-2*
            phi2)));

    // theta 2
    phi2_dd = 2*sinf(phi1-phi2)*(phi1_d*phi1_d*l1*(m1+m2) + G*(m1+m2)*cosf(phi1)+phi2_d*phi2_d
        *l1*m2*cosf(phi1-phi2)) / (l2 * (2*m1+m2 - m2 *cosf(2*phi1 - 2*phi2)));

    // angular velocity
    phi1_d += phi1_dd * dt;
    phi2_d += phi2_dd * dt;

    // angle:
    phi1 += phi1_d * dt;
    phi2 += phi2_d * dt;
}


// Initializes the values used for the simulation such as the length of the lines, the angles phi1 and phi2 and the masses of the spheres
void init_solver()
{
    l1 = L1;
    l2 = L2;
    phi1 = GetRandomValue(0, 360)*DEG2RAD;
    phi2 = GetRandomValue(0, 360)*DEG2RAD;
    phi1_d = 0;
    phi2_d = 0;
    m1 = 1;
    m2 = 1;
}


int main(int argc, char *argv[])
{
    InitWindow(WIDTH, HEIGHT, "Double Pendulum");

    SetTargetFPS(60);


    init_solver();
    while (!WindowShouldClose())
    {
        step(GetFrameTime());

        // Press R to reset the simulation
        if (IsKeyPressed(KEY_R))
        {
            memset(trace, 0, TRACE_LEN * sizeof(Vector2));
            init_solver();
        }

        BeginDrawing();
        ClearBackground(BLACK);

        draw_double_pendulum(start_pos, phi1, phi2, l1, l2);

        EndDrawing();
    }

    return 0;
}