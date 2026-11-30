#include "raylib.h"
#include "rlgl.h"
#include <cmath>

int main() {
    const int screenWidth = 1280;
    const int screenHeight = 720;
    InitWindow(screenWidth, screenHeight, "Tutorial 1: Transformaciones 3D en raylib");

    // Configuración de cámara 3D exploratoria
    Camera3D camera = { 0 };
    camera.position = { 8.0f, 6.0f, 10.0f };
    camera.target = { 0.0f, 1.0f, 0.0f };
    camera.up = { 0.0f, 1.0f, 0.0f };
    camera.fovy = 45.0f;
    camera.projection = CAMERA_PERSPECTIVE;

    int modo = 0; // 0: Todas, 1: Traslación, 2: Rotación, 3: Escalamiento
    float tiempo = 0.0f;
    
    SetTargetFPS(60);

    while (!WindowShouldClose()) {
        // Controles de cámara libre manteniendo clic derecho (WASD + Mouse)
        if (IsMouseButtonDown(MOUSE_BUTTON_RIGHT)) {
            UpdateCamera(&camera, CAMERA_FREE);
        }

        // Selección didáctica de vista
        if (IsKeyPressed(KEY_ZERO)) modo = 0;
        if (IsKeyPressed(KEY_ONE))  modo = 1;
        if (IsKeyPressed(KEY_TWO))  modo = 2;
        if (IsKeyPressed(KEY_THREE)) modo = 3;

        
        tiempo += GetFrameTime();

        // --- CÁLCULOS DE TRANSFORMACIÓN ---
        // 1. Traslación: desplazamiento en ejes X y Y
        Vector3 posBase = { -4.0f, 1.0f, 0.0f };
        Vector3 desplazamiento = { 0.0f, sinf(tiempo * 2.0f) * 1.5f, cosf(tiempo * 2.0f) * 1.5f };

        // 2. Rotación: ángulo en grados alrededor de un eje
        Vector3 posRot = { 0.0f, 1.5f, 0.0f };
        float anguloRot = tiempo * 90.0f; // 90 grados por segundo

        // 3. Escalamiento: factores no uniformes (sx, sy, sz)
        Vector3 posEsc = { 4.0f, 1.5f, 0.0f };
        float factor = 1.0f + 0.5f * sinf(tiempo * 2.5f);
        Vector3 escala = { factor, 2.0f - factor * 0.5f, factor };

        BeginDrawing();
        ClearBackground(RAYWHITE);

        BeginMode3D(camera);
            DrawGrid(14, 1.0f);
            // Ejes globales de referencia (X=Rojo, Y=Verde, Z=Azul)
            DrawLine3D({0,0,0}, {2,0,0}, RED);
            DrawLine3D({0,0,0}, {0,2,0}, GREEN);
            DrawLine3D({0,0,0}, {0,0,2}, BLUE);

            // 1. TRASLACIÓN (Cubo)
            if (modo == 0 || modo == 1) {
                DrawCubeWires(posBase, 1.5f, 1.5f, 1.5f, Fade(RED, 0.4f)); // Origen
                rlPushMatrix();
                    rlTranslatef(posBase.x + desplazamiento.x, posBase.y + desplazamiento.y, posBase.z + desplazamiento.z);
                    DrawCube({0, 0, 0}, 1.5f, 1.5f, 1.5f, RED);
                    DrawCubeWires({0, 0, 0}, 1.5f, 1.5f, 1.5f, MAROON);
                rlPopMatrix();
                DrawLine3D(posBase, {posBase.x + desplazamiento.x, posBase.y + desplazamiento.y, posBase.z + desplazamiento.z}, DARKGRAY);
            }

            // 2. ROTACIÓN (Cilindro)
            if (modo == 0 || modo == 2) {
                DrawCylinderWires(posRot, 0.8f, 0.8f, 2.0f, 12, Fade(GREEN, 0.4f));
                rlPushMatrix();
                    rlTranslatef(posRot.x, posRot.y, posRot.z);
                    rlRotatef(anguloRot, 1.0f, 1.0f, 0.0f); // Rotación en eje diagonal (1,1,0)
                    DrawCylinder({0, -1.0f, 0}, 0.8f, 0.8f, 2.0f, 16, GREEN);
                    DrawCylinderWires({0, -1.0f, 0}, 0.8f, 0.8f, 2.0f, 16, DARKGREEN);
                rlPopMatrix();
            }

            // 3. ESCALAMIENTO (Esfera)
            if (modo == 0 || modo == 3) {
                DrawSphereWires(posEsc, 1.0f, 12, 12, Fade(BLUE, 0.4f));
                rlPushMatrix();
                    rlTranslatef(posEsc.x, posEsc.y, posEsc.z);
                    rlScalef(escala.x, escala.y, escala.z);
                    DrawSphere({0, 0, 0}, 1.0f, BLUE);
                    DrawSphereWires({0, 0, 0}, 1.0f, 12, 12, DARKBLUE);
                rlPopMatrix();
            }
        EndMode3D();

        // Interfaz didáctica (HUD)
        DrawRectangle(10, 10, 470, 145, Fade(LIGHTGRAY, 0.85f));
        DrawText("TUTORIAL 1: TRANSFORMACIONES 3D", 20, 20, 18, BLACK);
        DrawText("Teclas: [0] Todas | [1] Traslacion | [2] Rotacion | [3] Escala", 20, 45, 14, DARKGRAY);
        DrawText("Camara: Manten Clic Derecho + WASD para explorar", 20, 65, 14, DARKBLUE);
        DrawText(TextFormat("Traslacion d=(%.2f, %.2f, %.2f)", desplazamiento.x, desplazamiento.y, desplazamiento.z), 20, 90, 14, MAROON);
        DrawText(TextFormat("Rotacion theta=%.1f deg (Eje 1,1,0)", fmodf(anguloRot, 360.0f)), 20, 110, 14, DARKGREEN);
        DrawText(TextFormat("Escala s=(%.2f, %.2f, %.2f)", escala.x, escala.y, escala.z), 20, 130, 14, DARKBLUE);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}