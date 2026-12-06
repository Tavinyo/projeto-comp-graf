#pragma once

// configs basicas e tamanho do mapa
const float PI     = 3.14159265f;
const int   ROWS   = 15;
const int   COLS   = 15;
const float CELL   = 4.0f;
const float WALL_H = 5.5f;

// posicao do jogador, camera e estamina
float px = 6.0f, pz = 54.0f;
float yaw = -90.0f, pitch = 0.0f;
float stamina = 100.0f; // vai de 0 a 100
bool  exhausted = false; // se zerar trava a corrida ate recuperar 25%

// estado das teclas e tamanho da janela
bool keys[256] = { false };
int  winW = 800, winH = 600;

// estados do jogo e atalhos de debug
bool inMenu       = true;
int  gameResult   = 0;     // 0 = jogando, 1 = ganhou, 2 = morreu
bool flashlightOn = true;  // f: lanterna
bool debugLight   = false; // l: luz geral do mapa
bool useFog       = true;  // g: neblina
bool showCurve    = false; // c: mostra a curva catmull-rom

// display list, texturas e ceu
GLuint mazeList       = 0;
GLuint texFloor       = 0;
GLuint texWall        = 0;
GLuint texSky         = 0;
GLuint texKrampusFur  = 0;
GLuint texKrampusCoat = 0;
GLuint texKrampusHorn = 0;
GLUquadric* skyQuad   = NULL;

// posicao e animacao do krampus
float kx = 6.0f, kz = 26.0f;
float kyaw = 90.0f;
float kWalkPhase = 0.0f;

// mapa atual, chaves e controle da curva
struct Pt2D    { float x, z; };
struct KeyItem { float x, z; bool collected; };

int maze[ROWS][COLS];
int currentMap = 0;

KeyItem keyItems[3];
int     keysCollected = 0;
float   keyAngle      = 0.0f;

// porta de saida encostada na parede norte (col 7, lin 1)
float exitX = 30.0f, exitZ = 4.2f;

const int NUM_PTS = 8;
float curveT   = 0.0f;
float curveDir = 1.0f; // +1 horario, -1 anti-horario

float aleatorio(float a, float b) {
    return a + (b - a) * (rand() / (float)RAND_MAX);
}