#include <GL/glut.h>
#include <cstdlib>
#include <cstdio>
#include <cmath>
#include <ctime>
#include <cstring>
#include <string>
#include <vector>

#define STB_IMAGE_IMPLEMENTATION
#include "libs/stb_image.h"
#define MINIAUDIO_IMPLEMENTATION
#include "libs/miniaudio.h"

#include "include/globais.h"
#include "include/texturas.h"
#include "include/drawKrampus.cpp"
#include "include/ambiente.h"
#include "include/audio.h"
#include "include/mapas.h"
#include "include/interface.h"

// sorteia o mapa, as chaves e o comeco da patrulha do krampus
void resetGame() {
    currentMap = rand() % 3;
    memcpy(maze, maps[currentMap], sizeof(maze));
    rebuildMazeList();

    px = 6.0f; pz = 54.0f;
    yaw = -90.0f; pitch = 0.0f;
    stamina = 100.0f; exhausted = false;

    initRandomKeys();

    // krampus nasce longe do jogador e em direcao aleatoria
    curveT   = aleatorio(0.0f, 4.0f);
    curveDir = (rand() % 2 == 0) ? 1.0f : -1.0f;
    Pt2D p = pontoNaCurva(curveT);
    kx = p.x; kz = p.z;
    gameResult = 0;
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();

    if (useFog && !debugLight) glEnable(GL_FOG);
    else                       glDisable(GL_FOG);

    glEnable(GL_LIGHTING);
    glEnable(GL_COLOR_MATERIAL);

    // luz ambiente quase zero no escuro, alta no debug (tecla l)
    GLfloat amb[] = {
        debugLight ? 0.85f : 0.04f,
        debugLight ? 0.85f : 0.04f,
        debugLight ? 0.85f : 0.06f, 1.0f
    };
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, amb);

    // lanterna antes do lookat pra ficar presa na camera apontando pra frente
    if (flashlightOn) {
        glEnable(GL_LIGHT0);
        GLfloat pos[]  = { 0.0f, 0.0f,  0.0f, 1.0f };
        GLfloat dir[]  = { 0.0f, 0.0f, -1.0f };
        GLfloat diff[] = { 1.0f, 0.95f, 0.85f, 1.0f };
        glLightfv(GL_LIGHT0, GL_POSITION, pos);
        glLightfv(GL_LIGHT0, GL_SPOT_DIRECTION, dir);
        glLightfv(GL_LIGHT0, GL_DIFFUSE, diff);
        glLightf(GL_LIGHT0, GL_SPOT_CUTOFF, 20.0f);
        glLightf(GL_LIGHT0, GL_SPOT_EXPONENT, 5.0f);
        glLightf(GL_LIGHT0, GL_CONSTANT_ATTENUATION, 0.5f);
        glLightf(GL_LIGHT0, GL_LINEAR_ATTENUATION, 0.04f);
        glLightf(GL_LIGHT0, GL_QUADRATIC_ATTENUATION, 0.01f);
    } else {
        glDisable(GL_LIGHT0);
    }

    // direcao da camera a partir de yaw e pitch
    float radYaw   = yaw   * PI / 180.0f;
    float radPitch = pitch * PI / 180.0f;
    float dirX = cos(radPitch) * cos(radYaw);
    float dirY = sin(radPitch);
    float dirZ = cos(radPitch) * sin(radYaw);

    gluLookAt(px, 1.7f, pz,
              px + dirX, 1.7f + dirY, pz + dirZ,
              0.0f, 1.0f, 0.0f);

    glEnable(GL_TEXTURE_2D);
    glCallList(mazeList);
    glDisable(GL_TEXTURE_2D);

    drawKrampus(kx, kz, kyaw, kWalkPhase);
    drawCurve();
    drawKeys();
    drawExitDoor();
    desenharNeve();
    desenharCeu();

    if (inMenu) drawMenu();
    else        drawHUD();

    glutSwapBuffers();
}

void reshape(int w, int h) {
    if (h == 0) h = 1;
    winW = w; winH = h;
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(60.0, (double)w / h, 0.1, 100.0);
    glMatrixMode(GL_MODELVIEW);
}

void keyDown(unsigned char k, int x, int y) {
    keys[k] = true;

    if (k == 'f' || k == 'F') {
        flashlightOn = !flashlightOn;
        tocarEfeito("sons/Click.wav");
    }
    if (k == 'l' || k == 'L') debugLight = !debugLight;
    if (k == 'g' || k == 'G') useFog     = !useFog;
    if (k == 'c' || k == 'C') showCurve  = !showCurve;

    if (k == 27) { // esc pausa ou fecha se ja tiver no menu
        if (!inMenu) {
            inMenu = true;
            glutSetCursor(GLUT_CURSOR_INHERIT);
        } else {
            exit(0);
        }
    }

    if (k == 13 && inMenu) { // enter comeca/reinicia
        if (gameResult != 0) resetGame();
        inMenu = false;
        glutSetCursor(GLUT_CURSOR_NONE);
        glutWarpPointer(winW / 2, winH / 2);
    }
}

void keyUp(unsigned char k, int x, int y) {
    keys[k] = false;
}

// loop de logica a ~60 fps
void timer(int value) {
    atualizarNeve();

    bool moving  = false;
    bool running = false;

    if (!inMenu) {
        // anda so no plano do chao usando o yaw
        float rad  = yaw * PI / 180.0f;
        float dirX = cos(rad);
        float dirZ = sin(rad);
        float dx = 0.0f, dz = 0.0f;

        if (keys['w'] || keys['W']) { dx += dirX; dz += dirZ; }
        if (keys['s'] || keys['S']) { dx -= dirX; dz -= dirZ; }
        if (keys['d'] || keys['D']) { dx -= dirZ; dz += dirX; }
        if (keys['a'] || keys['A']) { dx += dirZ; dz -= dirX; }

        moving = (dx != 0.0f || dz != 0.0f);
        float speed = 0.12f;

        // segura espaco pra correr gastando estamina
        if (keys[' '] && moving && !exhausted && stamina > 0.0f) {
            running = true;
            speed = 0.22f;
            stamina -= 0.55f;
            if (stamina <= 0.0f) {
                stamina = 0.0f;
                exhausted = true;
            }
        } else {
            stamina += 0.35f;
            if (stamina >= 100.0f) stamina = 100.0f;
            if (stamina >= 25.0f)  exhausted = false;
        }

        // ia do krampus: se enxergar a menos de 22u persegue, senao patrulha na catmull-rom
        float distPlayer  = hypot(px - kx, pz - kz);
        bool vendoJogador = (distPlayer < 22.0f) && temLinhaDeVisao(kx, kz, px, pz);

        if (vendoJogador) {
            float kSpeed = 0.155f; // mais rapido que andar (0.12), mais lento que correr (0.22)
            float kdx = ((px - kx) / distPlayer) * kSpeed;
            float kdz = ((pz - kz) / distPlayer) * kSpeed;
            kyaw = -atan2(px - kx, pz - kz) * 180.0f / PI;
            if (canWalk(kx + kdx, kz)) kx += kdx;
            if (canWalk(kx, kz + kdz)) kz += kdz;
            kWalkPhase += 0.28f;
        } else {
            Pt2D alvo = pontoNaCurva(curveT);
            float dAlvo = hypot(alvo.x - kx, alvo.z - kz);
            if (dAlvo > 0.6f) { // volta andando pra curva sem teleportar
                float kdx = ((alvo.x - kx) / dAlvo) * 0.11f;
                float kdz = ((alvo.z - kz) / dAlvo) * 0.11f;
                kyaw = -atan2(alvo.x - kx, alvo.z - kz) * 180.0f / PI;
                if (canWalk(kx + kdx, kz)) kx += kdx;
                if (canWalk(kx, kz + kdz)) kz += kdz;
            } else {
                curveT += 0.010f * curveDir;
                if (curveT >= NUM_PTS) curveT -= NUM_PTS;
                if (curveT < 0.0f)     curveT += NUM_PTS;
                Pt2D pos  = pontoNaCurva(curveT);
                Pt2D next = pontoNaCurva(curveT + 0.02f * curveDir);
                kx = pos.x; kz = pos.z;
                kyaw = -atan2(next.x - pos.x, next.z - pos.z) * 180.0f / PI;
            }
            kWalkPhase += 0.18f;
        }

        // f se o krampus encostar
        if (hypot(px - kx, pz - kz) < 1.3f) {
            if (temJumpscare) {
                ma_sound_seek_to_pcm_frame(&somJumpscare, 0);
                ma_sound_start(&somJumpscare);
            }
            gameResult = 2;
            inMenu = true;
            glutSetCursor(GLUT_CURSOR_INHERIT);
        }

        // coleta das chaves
        keyAngle += 2.5f;
        for (int i = 0; i < 3; i++) {
            if (!keyItems[i].collected && hypot(px - keyItems[i].x, pz - keyItems[i].z) < 1.5f) {
                tocarEfeito("sons/chave.wav");
                keyItems[i].collected = true;
                keysCollected++;
            }
        }

        // porta de saida gg
        if (keysCollected >= 3 && hypot(px - exitX, pz - exitZ) < 1.8f) {
            if (temVitoria) {
                ma_sound_seek_to_pcm_frame(&somVitoria, 0);
                ma_sound_start(&somVitoria);
            }
            gameResult = 1;
            inMenu = true;
            glutSetCursor(GLUT_CURSOR_INHERIT);
        }

        // normaliza pra diagonal nao ficar mais rapida e testa x/z separado pra deslizar na parede
        float len = sqrt(dx * dx + dz * dz);
        if (len > 0.0f) {
            dx = (dx / len) * speed;
            dz = (dz / len) * speed;
            if (canWalk(px + dx, pz)) px += dx;
            if (canWalk(px, pz + dz)) pz += dz;
        }
    }

    atualizarAudio(moving, running);

    glutPostRedisplay();
    glutTimerFunc(16, timer, 0);
}

void mouseMove(int x, int y) {
    if (inMenu) return;

    int cx = winW / 2, cy = winH / 2;
    if (x == cx && y == cy) return; // evita loop quando recentraliza o cursor

    float sens = 0.05f;
    yaw   += (x - cx) * sens;
    pitch -= (y - cy) * sens;

    // limita o pitch pra camera nao virar de ponta cabeca
    if (pitch >  89.0f) pitch =  89.0f;
    if (pitch < -89.0f) pitch = -89.0f;

    glutWarpPointer(cx, cy);
}

void mouseClick(int button, int state, int x, int y) {
    if (inMenu && button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
        if (gameResult != 0) resetGame();
        inMenu = false;
        glutSetCursor(GLUT_CURSOR_NONE);
        glutWarpPointer(winW / 2, winH / 2);
    }
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(800, 600);
    glutCreateWindow("Noite do Krampus"); // trocar pro nome oficial depois se quiser

    texKrampusFur  = makeProceduralTex(34, 28, 26, 18, 15, 14, 11);
    texKrampusCoat = makeProceduralTex(125, 22, 24, 35, 10, 10, 22);
    texKrampusHorn = makeProceduralTex(110, 92, 70, 25, 20, 16, 33);

    glEnable(GL_TEXTURE_2D);
    texFloor = loadTexture("texturas/Floortexture_snow.png");
    texWall  = loadTexture("texturas/Walltexture.jpg");
    texSky   = loadTexture("texturas/Sky.png");
    skyQuad  = gluNewQuadric();
    gluQuadricTexture(skyQuad, GL_TRUE);

    iniciarNeve();
    iniciarAudio();

    srand((unsigned int)time(NULL));
    resetGame();

    glEnable(GL_DEPTH_TEST); // z-buffer
    glEnable(GL_CULL_FACE);  // descarta faces traseiras
    glEnable(GL_NORMALIZE);  // mantem as normais certas com glscalef
    glClearColor(0.01f, 0.01f, 0.02f, 1.0f);

    // neblina exponencial
    GLfloat fogColor[4] = { 0.01f, 0.01f, 0.02f, 1.0f };
    glFogfv(GL_FOG_COLOR, fogColor);
    glFogi(GL_FOG_MODE, GL_EXP2);
    glFogf(GL_FOG_DENSITY, 0.12f);

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyDown);
    glutKeyboardUpFunc(keyUp);
    glutTimerFunc(16, timer, 0);
    glutPassiveMotionFunc(mouseMove);
    glutMouseFunc(mouseClick);

    glutMainLoop();
    return 0;
}