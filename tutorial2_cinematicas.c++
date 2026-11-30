#include "raylib.h"
#include <cmath>

// Función de Easing: EaseInOutCubic (suaviza arranque y frenado)
float EaseInOutCubic(float t) {
    return (t < 0.5f) ? 4.0f * t * t * t : 1.0f - powf(-2.0f * t + 2.0f, 3.0f) / 2.0f;
}

// Función de Easing: EaseOutElastic (rebote elástico)
float EaseOutSine(float t) {
    return sinf((t * PI) / 2.0f);
}

int main() {
    const int screenWidth = 1280;
    const int screenHeight = 720;
    InitWindow(screenWidth, screenHeight, "Tutorial 2: Cinematica 3D (Easing y fmod)");

    Camera3D camera = { 0 };
    camera.position = { 0.0f, 9.0f, 14.0f };
    camera.target = { 0.0f, 1.0f, 0.0f };
    camera.up = { 0.0f, 1.0f, 0.0f };
    camera.fovy = 45.0f;
    camera.projection = CAMERA_PERSPECTIVE;

    float tiempoTotal = 0.0f;
    const float duracionCiclo = 3.0f; // Cada ciclo dura 3 segundos

    SetTargetFPS(60);

    while (!WindowShouldClose()) {
        if (IsMouseButtonDown(MOUSE_BUTTON_RIGHT)) {
            UpdateCamera(&camera, CAMERA_FREE);
        }

        tiempoTotal += GetFrameTime();

        // Normalización del tiempo con fmodf: t_norm siempre está en [0.0, 1.0)
        float tNorm = fmodf(tiempoTotal, duracionCiclo) / duracionCiclo;

        // 1. CINEMÁTICA LINEAL (con EaseInOutCubic + reinicio cíclico por fmod)
        float tLineal = EaseInOutCubic(tNorm);
        Vector3 inicioLin = { -6.0f, 1.0f, -4.0f };
        Vector3 finLin    = {  6.0f, 1.0f, -4.0f };
        Vector3 posLineal = {
            inicioLin.x + (finLin.x - inicioLin.x) * tLineal,
            inicioLin.y,
            inicioLin.z
        };

        // 2. CINEMÁTICA OSCILATORIA (Movimiento Armónico Simple modulado con fmod y Easing)
        float faseOsc = fmodf(tiempoTotal, duracionCiclo) / duracionCiclo * 2.0f * PI;
        float amplitud = 2.5f * EaseOutSine(tNorm); // Amplitud modulada por easing
        Vector3 posOscilatoria = {
            0.0f,
            1.5f + sinf(faseOsc) * amplitud,
            0.0f
        };

        // 3. CINEMÁTICA ORBITAL (Coordenadas polares en plano XZ con EaseInOutCubic)
        float anguloOrbital = EaseInOutCubic(tNorm) * 2.0f * PI;
        float radio = 3.0f;
        Vector3 centroOrbita = { 0.0f, 1.0f, 4.5f };
        Vector3 posOrbital = {
            centroOrbita.x + cosf(anguloOrbital) * radio,
            centroOrbita.y,
            centroOrbita.z + sinf(anguloOrbital) * radio
        };

        BeginDrawing();
        ClearBackground(RAYWHITE);

        BeginMode3D(camera);
            DrawGrid(16, 1.0f);

            // 1. Trayectoria y móvil Lineal (Cubo Rojo)
            DrawLine3D(inicioLin, finLin, RED);
            DrawSphere(inicioLin, 0.15f, GRAY);
            DrawSphere(finLin, 0.15f, GRAY);
            DrawCube(posLineal, 1.0f, 1.0f, 1.0f, RED);

            // 2. Trayectoria y móvil Oscilatorio (Esfera Verde)
            DrawLine3D({0.0f, 0.0f, 0.0f}, {0.0f, 4.0f, 0.0f}, GREEN);
            DrawSphere(posOscilatoria, 0.7f, GREEN);

            // 3. Trayectoria y móvil Orbital (Cilindro/Cono Azul + Sol Central)
            DrawSphere(centroOrbita, 0.5f, ORANGE); // Centro de atracción
            DrawCircle3D(centroOrbita, radio, {1.0f, 0.0f, 0.0f}, 90.0f, BLUE);
            DrawCylinder(posOrbital, 0.0f, 0.6f, 1.2f, 12, BLUE);
        EndMode3D();

        // HUD Informativo
        DrawRectangle(10, 10, 490, 130, Fade(LIGHTGRAY, 0.85f));
        DrawText("TUTORIAL 2: CINEMATICA 3D (EASING + FMOD)", 20, 20, 18, BLACK);
        DrawText("Camara: Manten Clic Derecho + WASD para explorar", 20, 45, 14, DARKBLUE);
        DrawText(TextFormat("Ciclo fmod t_norm: %.2f | EaseInOutCubic: %.2f", tNorm, tLineal), 20, 70, 14, BLACK);
        DrawText(TextFormat("Lineal X: %.2f | Oscilatorio Y: %.2f | Orbital Ang: %.1f deg",
                 posLineal.x, posOscilatoria.y, anguloOrbital * RAD2DEG), 20, 95, 14, DARKGRAY);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}