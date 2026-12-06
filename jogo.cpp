#include <GL/glut.h>
#include <cstdlib>//bibliotecas para funções em c++
#include <cstdio>//bibliotecas para funções em c++
#include <cmath> // para funcs matemáticas que serão usadas pra girar a camera
#include <string> 
#include <vector>
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h" //biblioteca para texturas em png e jpeg
#define MINIAUDIO_IMPLEMENTATION
#include "miniaudio.h"



//Função para inimigo
GLuint makeProceduralTex(unsigned char rBase, unsigned char gBase, unsigned char bBase,
                         unsigned char rVar,  unsigned char gVar,  unsigned char bVar,
                         int seed) {
    const int W = 64, H = 64;
    std::vector<unsigned char> img(W * H * 3);
    unsigned int rng = (unsigned int)seed * 1664525u + 1013904223u;

    for (int y = 0; y < H; y++) {
        for (int x = 0; x < W; x++) {
            rng = rng * 1664525u + 1013904223u;
            int n = (int)((rng >> 24) & 0xFF) - 128; // -128..127
            float t = n / 128.0f;

            auto clampByte = [](int v) -> unsigned char {
                if (v < 0) return 0;
                if (v > 255) return 255;
                return (unsigned char)v;
            };

            int idx = (y * W + x) * 3;
            img[idx + 0] = clampByte((int)rBase + (int)(t * rVar));
            img[idx + 1] = clampByte((int)gBase + (int)(t * gVar));
            img[idx + 2] = clampByte((int)bBase + (int)(t * bVar));
        }
    } 

    GLuint id = 0;
    glGenTextures(1, &id);
    glBindTexture(GL_TEXTURE_2D, id);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, W, H, 0, GL_RGB, GL_UNSIGNED_BYTE, img.data());
    return id;
}

// Função para carregar as texturas
GLuint loadPNG(const char* filename) {
    stbi_set_flip_vertically_on_load(true);

    int width = 0, height = 0, channels = 0;
    unsigned char* data = stbi_load(filename, &width, &height, &channels, 0);
    if (!data) {
        return 0;
    }

    GLenum format = GL_RGB;
    if (channels == 4) format = GL_RGBA;
    else if (channels == 1) format = GL_LUMINANCE;

    GLuint texID = 0;
    glGenTextures(1, &texID);
    glBindTexture(GL_TEXTURE_2D, texID);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);

    glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0,
                 format, GL_UNSIGNED_BYTE, data);

    stbi_image_free(data);
    return texID;
}

// variaveis de posicao do jogador (camera) no mundo 3D
float px = 6.0f; // esquerda/direita (eixo x) - centro da coluna 1 (1 * 4 + 2)
float pz = 34.0f; // frente/trás (eixo z) - centro da linha 8 (8 * 4 + 2)

float stamina = 100.0f; // vai de 0 a 100
bool exhausted = false; // se zerar, trava a corrida até recuperar 1/4 

// variaveis de controle da camera
const float PI = 3.14159265f; 
float yaw = -90.0f;      // ângulo horizontal em graus (-90 olha pra -z)
float pitch = 0.0f;      // ângulo vertical: 0 = reto, pos é cima e neg é baixo
bool keys[256] = {false}; // guarda o estado das teclas (pressionada ou não) para movimentação contínua
int winW = 800, winH = 600; 

// variavel do menu começa no menu, pro mouse ficar livre até o jogador começar o jogo
bool inMenu = true;

bool flashlightOn = true; // liga/desliga a lanterna (tecla f)
bool debugLight = false;  // acende a luz geral do mapa (tecla l)
bool useFog = true;       // liga/desliga a neblina (tecla g)

// constantes do mapa
const int ROWS = 10;
const int COLS = 10;
const float CELL = 4.0f; // x/z de cada quadrado do mapa
const float WALL_H = 4.0f; // altura das paredes
GLuint mazeList = 0; // variável que guarda o ID da display list do mapa, pra desenhar mais rápido
GLuint texFloor = 0;
GLuint textWall = 0;
GLuint texKrampusFur  = 0; //Variaveis do modelo do krampus
GLuint texKrampusCoat = 0;
GLuint texKrampusHorn = 0;
GLuint texSky = 0;
GLUquadric *skyQuad = NULL;

float kx = 6.0f;
float kz = 26.0f;
float kyaw = 90.0f;
float kWalkPhase = 0.0f;

#include "drawKrampus.cpp"

// 1 = parede | 0 = livre
int maze[ROWS][COLS] = {
    {1,1,1,1,1,1,1,1,1,1},
    {1,0,0,0,0,0,0,0,0,1},
    {1,0,1,1,0,1,1,1,0,1},
    {1,0,1,0,0,0,0,1,0,1},
    {1,0,0,0,1,1,0,0,0,1},
    {1,0,1,0,0,0,0,1,0,1},
    {1,0,1,1,0,1,1,1,0,1},
    {1,0,0,0,0,0,0,0,0,1},
    {1,0,1,0,1,1,0,1,0,1},
    {1,1,1,1,1,1,1,1,1,1}
};

     // ---------------- neve ----------------
const int NUM_FLOCOS = 1500;
const float AREA_NEVE = 24.0f; // lado do quadrado de neve em volta do jogador
const float TETO_NEVE = 6.0f;
struct Floco { float x, y, z, vel, fase; };
Floco neve[NUM_FLOCOS];
 
float aleatorio(float a, float b) { return a + (b - a) * (rand() / (float)RAND_MAX); }
 
void iniciarNeve() {
    for (int i = 0; i < NUM_FLOCOS; i++)
        neve[i] = { aleatorio(0, AREA_NEVE), aleatorio(0, TETO_NEVE), aleatorio(0, AREA_NEVE),
                    aleatorio(0.012f, 0.035f), aleatorio(0.0f, 6.28f) };
}
 
void atualizarNeve() {
    for (int i = 0; i < NUM_FLOCOS; i++) {
        Floco &f = neve[i];
        f.y -= f.vel;
        f.fase += 0.03f;
        f.x += sin(f.fase) * 0.004f; // balanço do vento
        if (f.y < 0.0f) f.y += TETO_NEVE;
    }
}
 
// repete o floco em volta do centro, assim a neve acompanha o jogador sem "grudar" nele
float envolver(float v, float centro) {
    float d = fmod(v - centro, AREA_NEVE);
    if (d < 0) d += AREA_NEVE;
    return centro + d - AREA_NEVE / 2;
}
 
void desenharNeve() {
    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_POINT_BIT);
    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);
    glPointSize(2.5f);
    glColor3f(0.8f, 0.83f, 0.9f);
    glBegin(GL_POINTS);
    for (int i = 0; i < NUM_FLOCOS; i++)
        glVertex3f(envolver(neve[i].x, px), neve[i].y, envolver(neve[i].z, pz));
    glEnd();
    glPopAttrib();
}

// ---------------- áudio ----------------
ma_engine audio;
ma_sound musica, passos, somKrampus;
bool audioOk = false, temMusica = false, temPassos = false, temKrampus = false;

bool carregarLoop(ma_sound *s, const char *arquivo, ma_uint32 flags) {
    if (ma_sound_init_from_file(&audio, arquivo, flags, NULL, NULL, s) != MA_SUCCESS) {
        fprintf(stderr, "Nao consegui abrir %s\n", arquivo);
        return false;
    }
    ma_sound_set_looping(s, MA_TRUE);
    return true;
}

void iniciarAudio() {
    if (ma_engine_init(NULL, &audio) != MA_SUCCESS) return;
    audioOk = true;

    temMusica = carregarLoop(&musica, "WindWinter.wav", MA_SOUND_FLAG_STREAM);
    if (temMusica) {
        ma_sound_set_spatialization_enabled(&musica, MA_FALSE);
        ma_sound_set_volume(&musica, 0.07f);
        ma_sound_start(&musica);
    }

    temPassos = carregarLoop(&passos, "Passos.wav", 0);
    if (temPassos) ma_sound_set_spatialization_enabled(&passos, MA_FALSE);

    temKrampus = carregarLoop(&somKrampus, "krampus.wav", 0);
    if (temKrampus) {
        // volume máximo até 2 unidades, zero a partir de 28
        ma_sound_set_attenuation_model(&somKrampus, ma_attenuation_model_linear);
        ma_sound_set_min_distance(&somKrampus, 2.0f);
        ma_sound_set_max_distance(&somKrampus, 15.0f);
        ma_sound_set_rolloff(&somKrampus, 1.0f);
    }
}

void atualizarAudio(bool andando, bool correndo) {
    if (!audioOk) return;

    float rad = yaw * PI / 180.0f; // o ouvinte é a câmera
    ma_engine_listener_set_position(&audio, 0, px, 1.7f, pz);
    ma_engine_listener_set_direction(&audio, 0, cos(rad), 0.0f, sin(rad));

    if (temKrampus) {
        ma_sound_set_position(&somKrampus, kx, 2.0f, kz);
        if (!inMenu && !ma_sound_is_playing(&somKrampus)) ma_sound_start(&somKrampus);
        if (inMenu) ma_sound_stop(&somKrampus);
    }

    if (temPassos) {
        ma_sound_set_pitch(&passos, correndo ? 1.5f : 1.0f);
        if (andando && !ma_sound_is_playing(&passos)) ma_sound_start(&passos);
        if (!andando) ma_sound_stop(&passos);
    }
}

void tocarEfeito(const char *arquivo) {
    if (audioOk) ma_engine_play_sound(&audio, arquivo, NULL);
}

// função auxiliar para desenhar texto na tela
void drawText(float x, float y, std::string text) {
    glRasterPos2f(x, y); // "cursor" do texto na tela
    for (char c : text) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, c);
    }
}

void desenharCeu() {
    if (!texSky) return;
    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_DEPTH_BUFFER_BIT);
    glDisable(GL_LIGHTING);
    glDisable(GL_FOG);
    glDisable(GL_CULL_FACE);   // estamos olhando a esfera por dentro
    glDepthMask(GL_FALSE);     // o céu nunca tapa nada
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, texSky);
    glColor3f(0.40f, 0.45f, 0.60f); // escurece para combinar com o clima do jogo

    glPushMatrix();
    glTranslatef(px, 1.7f, pz);     // acompanha a câmera, parece infinitamente longe
    glRotatef(-90.0f, 1, 0, 0);     // polos para cima/baixo
    gluSphere(skyQuad, 50.0, 32, 32);
    glPopMatrix();

    glPopAttrib();                  // restaura luz, neblina, culling e depth mask
}

// 6. desenha o menu na tela
void drawMenu() {
    // salva a projeção 3D e troca temporariamente pra 2D (pixels da janela)
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    gluOrtho2D(0, winW, 0, winH);

    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();

    glDisable(GL_DEPTH_TEST); // garante que o menu fique na frente de tudo
    glDisable(GL_LIGHTING); glDisable(GL_FOG); // desliga iluminação e neblina pra não atrapalhar o menu

    // fundo escuro simples no centro
    glColor3f(0.08f, 0.08f, 0.12f);
    glBegin(GL_QUADS);
        glVertex2f(winW/2 - 180, winH/2 - 80);
        glVertex2f(winW/2 + 180, winH/2 - 80);
        glVertex2f(winW/2 + 180, winH/2 + 80);
        glVertex2f(winW/2 - 180, winH/2 + 80);
    glEnd();

    // textos
    glColor3f(1.0f, 0.2f, 0.2f);
    drawText(winW/2 - 95, winH/2 + 30, "EU Q- EU QUANDO... UHHH...");

    glColor3f(1.0f, 1.0f, 1.0f);
    drawText(winW/2 - 135, winH/2 - 10, "Clique ou ENTER para jogar");
    drawText(winW/2 - 90,  winH/2 - 45, "ESC para sair");

    glEnable(GL_DEPTH_TEST);

    // restaura a projeção 3D
    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
}

// 9. desenha a barra de estamina no canto inferior esquerdo da tela
// muito parecido com o que foi usado para desenhar o menu
void drawHUD() {
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    gluOrtho2D(0, winW, 0, winH);

    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();

    glDisable(GL_DEPTH_TEST);
    glDisable(GL_LIGHTING);
    glDisable(GL_FOG);

    float x = 20.0f, y = 20.0f, maxW = 200.0f, h = 18.0f;

    // fundo cinza escuro
    glColor3f(0.15f, 0.15f, 0.15f);
    glBegin(GL_QUADS);
        glVertex2f(x, y);
        glVertex2f(x + maxW, y);
        glVertex2f(x + maxW, y + h);
        glVertex2f(x, y + h);
    glEnd();

    // preenchimento atual (vermelho se exausto, verde normal)
    float curW = maxW * (stamina / 100.0f);
    if (exhausted) glColor3f(0.9f, 0.2f, 0.2f);
    else           glColor3f(0.2f, 0.85f, 0.35f);

    glBegin(GL_QUADS);
        glVertex2f(x, y);
        glVertex2f(x + curW, y);
        glVertex2f(x + curW, y + h);
        glVertex2f(x, y + h);
    glEnd();

    glEnable(GL_DEPTH_TEST);
    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
}

// 8. função que desenha uma parede (face) dividida em NxN pra luz da lanterna pegar no meio dela
void drawFace(float x0, float y0, float z0, float x1, float y1, float z1,
              float nx, float ny, float nz, float tileU = 1.0f, float tileV = 1.0f) {
    int div = 16;
    glNormal3f(nx, ny, nz);
    glBegin(GL_QUADS);
    for (int i = 0; i < div; i++) {
        float t0 = (float)i / div;
        float t1 = (float)(i + 1) / div;
        float u0 = t0 * tileU;
        float u1 = t1 * tileU;
        float xa = x0 + (x1 - x0) * t0, xb = x0 + (x1 - x0) * t1;
        float za = z0 + (z1 - z0) * t0, zb = z0 + (z1 - z0) * t1;

        for (int j = 0; j < div; j++) {
            float s0 = (float)j / div;
            float s1 = (float)(j + 1) / div;
            // v invertido porque loadPNG usa stbi_set_flip_vertically_on_load(true)
            float v0 = (1.0f - s0) * tileV;
            float v1 = (1.0f - s1) * tileV;

            float ya = y0 + (y1 - y0) * ((float)j / div);
            float yb = y0 + (y1 - y0) * ((float)(j + 1) / div);

            glTexCoord2f(u0, v0); glVertex3f(xa, ya, za);
            glTexCoord2f(u1, v0); glVertex3f(xb, ya, zb);
            glTexCoord2f(u1, v1); glVertex3f(xb, yb, zb);
            glTexCoord2f(u0, v1); glVertex3f(xa, yb, za);
        }
    }
    glEnd();
}

void drawWallBlock(float x, float z) {
    float x0 = x, x1 = x + CELL;
    float z0 = z, z1 = z + CELL;
    glColor3f(1.0f, 1.0f, 1.0f); // um pouco mais clara pra responder melhor à luz
    glBindTexture(GL_TEXTURE_2D, textWall); // Deixar a textura apenas no chão por enquanto

    // 4 lados do bloco (em sentido anti-horário pro Back-face Culling funcionar)
    drawFace(x0, 0, z1,  x1, WALL_H, z1,   0, 0,  1); // sul
    drawFace(x1, 0, z0,  x0, WALL_H, z0,   0, 0, -1); // norte
    drawFace(x1, 0, z1,  x1, WALL_H, z0,   1, 0,  0); // leste
    drawFace(x0, 0, z0,  x0, WALL_H, z1,  -1, 0,  0); // oeste
}

// desenha o chão dividido em NxN pra luz da lanterna pegar no meio de cada quadrado
void drawFloorCell(float x, float z) {
    int div = 16;
    float step = CELL / div;
    float tile = 2.0f;

    glBindTexture(GL_TEXTURE_2D, texFloor);
    glColor3f(1.0f, 1.0f, 1.0f);
    glNormal3f(0.0f, 1.0f, 0.0f);
    glBegin(GL_QUADS);
    for (int i = 0; i < div; i++) {
        float u0 = ((float)i / div) * tile;
        float u1 = ((float)(i + 1) / div) * tile;
        float xa = x + i * step;
        float xb = xa + step;

        for (int j = 0; j < div; j++) {
            float v0 = ((float)j / div) * tile;
            float v1 = ((float)(j + 1) / div) * tile;
            float za = z + j * step;
            float zb = za + step;

            glTexCoord2f(u0, v1); glVertex3f(xa, 0.0f, zb);
            glTexCoord2f(u1, v1); glVertex3f(xb, 0.0f, zb);
            glTexCoord2f(u1, v0); glVertex3f(xb, 0.0f, za);
            glTexCoord2f(u0, v0); glVertex3f(xa, 0.0f, za);
        }
    }
    glEnd();
}

// 7. função que percorre a matriz do mapa e desenha as paredes
void drawMaze() {
    float mapW = COLS * CELL;
    float mapH = ROWS * CELL;

    // paredes (onde maze[r][c] == 1)
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            if (maze[r][c] == 1) {
                float cx = c * CELL + CELL / 2.0f;
                float cz = r * CELL + CELL / 2.0f;

                drawWallBlock(c * CELL, r * CELL); 
            } else {
                drawFloorCell(c * CELL, r * CELL); // desenha o chão nos quadrados livres (maze[r][c] == 0)
            }
        }
    }
}

// 1. o que aparece na tela 
void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT); // limpa a tela e o z-buffer
    glLoadIdentity();                                   // reseta a cam

    // liga/desliga a neblina
    if (useFog && !debugLight) glEnable(GL_FOG);
    else glDisable(GL_FOG);

    glEnable(GL_LIGHTING);
    glEnable(GL_COLOR_MATERIAL); // permite que a cor do objeto seja usada como cor do material
   

    // luz ambiente geral do mapa (quase zero no escuro, alta no modo debug)
    GLfloat amb[] = {
        debugLight ? 0.85f : 0.04f,
        debugLight ? 0.85f : 0.04f,
        debugLight ? 0.85f : 0.06f, 1.0f
    };
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, amb);

    // luz da lanterna (GL_LIGHT0) na posição (0, 0, 0) da câmera, apontando pra frente (eixo -z)
    // a luz da lanterna é um spot light, com ângulo de corte e direção
    // como estamos usando gluLookAt DEPOIS de configurar a luz, a posição da luz é relativa à câmera
    if (flashlightOn) {
        glEnable(GL_LIGHT0);
        GLfloat pos[]  = { 0.0f, 0.0f, 0.0f, 1.0f };
        GLfloat dir[]  = { 0.0f, 0.0f, -0.1f };
        GLfloat diff[] = { 1.0f, 0.95f, 0.85f, 1.0f }; // cor da luz da lanterna (quase branca, levemente amarelada)
        glLightfv(GL_LIGHT0, GL_POSITION, pos);
        glLightfv(GL_LIGHT0, GL_SPOT_DIRECTION, dir);
        glLightfv(GL_LIGHT0, GL_DIFFUSE, diff);
        glLightf(GL_LIGHT0, GL_SPOT_CUTOFF, 25.0f); // ângulo do cone da lanterna
        glLightf(GL_LIGHT0, GL_SPOT_EXPONENT, 5.0f); // quanto maior, mais concentrada a luz no centro do cone
        glLightf(GL_LIGHT0, GL_CONSTANT_ATTENUATION, 0.5f); // brilho mais forte de perto
        glLightf(GL_LIGHT0, GL_LINEAR_ATTENUATION, 0.04f); // luz enfraquece com a distância
        glLightf(GL_LIGHT0, GL_QUADRATIC_ATTENUATION, 0.01f); // luz enfraquece rápido para não atravessar paredes
    } else {
        glDisable(GL_LIGHT0);
    }

    float radYaw   = yaw   * PI / 180.0f; // calcula direção da câmera a partir do ângulo yaw (horizontal)
    float radPitch = pitch * PI / 180.0f; // calcula direção da câmera a partir do ângulo pitch (vertical)

    // calcula a direção da câmera em 3D a partir dos ângulos yaw e pitch
    float dirX = cos(radPitch) * cos(radYaw);
    float dirY = sin(radPitch);
    float dirZ = cos(radPitch) * sin(radYaw);
    
    // camera: eye em (px, 1.7f, pz), ------, vup é o eixo y
    // usando float ao invés de double por convenção com OpenGL (glutSolidCube, glColor3f, etc)
    // antes, lookat olhava sempre para pz - 1, mas agora na direção do ângulo yaw, então a câmera pode girar
    gluLookAt(px, 1.7f, pz,
              px + dirX, 1.7f + dirY, pz + dirZ,
              0.0f, 1.0f, 0.0f);

    // desenha o mapa usando a display list, que já contém o desenho do mapa (paredes e chão)
    // isso é mais rápido do que chamar drawMaze() toda vez, porque o OpenGL compila a lista de comandos uma vez só
    glEnable(GL_TEXTURE_2D);
    glCallList(mazeList);
    glDisable(GL_TEXTURE_2D);
    drawKrampus(kx, kz, kyaw, kWalkPhase);
    desenharNeve();
    desenharCeu();

    if (inMenu) {
        drawMenu();
    } else {
        drawHUD();
    }

    glutSwapBuffers(); // mostra o desenho, trocando os buffers (double buffering)
}

// 2. config lente 3D
void reshape(int w, int h) {
    if (h == 0) h = 1; // evita divisão por zero
    winW = w; winH = h; // atualiza variáveis globais de largura e altura da janela
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION); 
    glLoadIdentity(); 
    gluPerspective(60.0, (double)w / h, 0.1, 100.0); // frustum: FOV 60 graus, perto 0.1, longe 100
    glMatrixMode(GL_MODELVIEW); 
}

// 4. teclado
// keyboard é substituído pelo par keyDown/keyUp, que permite detectar teclas pressionadas continuamente
void keyDown(unsigned char k, int x, int y) {
    keys[k] = true;

    if (k == 'f' || k == 'F') { flashlightOn = !flashlightOn;
    tocarEfeito("Click.wav"); 
    }
    if (k == 'l' || k == 'L') debugLight   = !debugLight;
    if (k == 'g' || k == 'G') useFog       = !useFog;
    
    if (k == 27) { // ESC
        if (!inMenu) {
            inMenu = true;
            glutSetCursor(GLUT_CURSOR_INHERIT); // devolve a setinha do mouse
        } else {
            exit(0); // se já tá no menu, fecha o jogo
        }
    }

    if (k == 13 && inMenu) { // ENTER
        inMenu = false;
        glutSetCursor(GLUT_CURSOR_NONE);
        glutWarpPointer(winW / 2, winH / 2);
    }
}
void keyUp(unsigned char k, int x, int y) {
    keys[k] = false;
}

// colisão
bool canWalk(float nx, float nz) {
    float rc = 0.6f; // raio de colisão do jogador
    float offsets[4][2] = { {rc, rc}, {-rc, rc}, {rc, -rc}, {-rc, -rc} };

    for (int i = 0; i < 4; i++) {
        int col = (int)((nx + offsets[i][0]) / CELL);
        int row = (int)((nz + offsets[i][1]) / CELL);

        // se sair dos limites da matriz ou bater num 1, bloqueia
        if (row < 0 || row >= ROWS || col < 0 || col >= COLS) return false;
        if (maze[row][col] == 1) return false;
    }
    return true;
}

// timer é chamado a cada 16 ms (aprox. 60 fps) e atualiza a posição da câmera de acordo com as teclas pressionadas
void timer(int value) {

    atualizarNeve();

    // se o menu está aberto, não atualiza a posição da câmera
    if (!inMenu) {
        float rad   = yaw * PI / 180.0f;
        float dirX  = cos(rad);
        float dirZ  = sin(rad);

        float dx = 0.0f, dz = 0.0f;

        // usando só o yaw pra movimentação pra ficar no chão, sem subir nem descer
        if (keys['w'] || keys['W']) { dx += dirX; dz += dirZ; }
        if (keys['s'] || keys['S']) { dx -= dirX; dz -= dirZ; }
        if (keys['d'] || keys['D']) { dx -= dirZ; dz += dirX; }
        if (keys['a'] || keys['A']) { dx += dirZ; dz -= dirX; }

        bool moving = (dx != 0.0f || dz != 0.0f);
        float speed = 0.12f; // velocidade normal

        // se o jogador segurar a barra de espaço, ele corre, mas gasta estamina
        // se a estamina zerar, ele fica exausto e não pode correr até recuperar 25%
        if (keys[' '] && moving && !exhausted && stamina > 0.0f) {
            speed = 0.22f; // velocidade correndo
            stamina -= 0.55f; // gasta estamina (~3s de corrida)
            if (stamina <= 0.0f) {
                stamina = 0.0f;
                exhausted = true;
            }
        } else {
            stamina += 0.35f; // recupera estamina enquanto anda ou fica parado (~5s pra recuperar 100%)
            if (stamina >= 100.0f) stamina = 100.0f;
            if (stamina >= 25.0f)  exhausted = false;
        }

        //float toX = px - kx;
        //float toZ = pz - kz;
        //float dist = sqrt(toX * toX + toZ * toZ);

        //if (dist > 1.2f) {
            //float kSpeed = 0.055f;
            //float kdx = (toX / dist) * kSpeed;
            //float kdz = (toZ / dist) * kSpeed;

           // kyaw = atan2(toZ, toX) * 180.0f / PI;

            //bool moved = false;
            //if (canWalk(kx + kdx, kz)) { kx += kdx; moved = true; }
            //if (canWalk(kx, kz + kdz)) { kz += kdz; moved = true; }

            //if (moved) {
             //   kWalkPhase += 0.16f;
           // }//
      // }

        // normaliza o vetor de movimento pra não andar mais rápido na diagonal
        float len = sqrt(dx * dx + dz * dz);
        if (len > 0.0f) {
            dx = (dx / len) * speed;
            dz = (dz / len) * speed;
            // testando z e x separadamente pra deslizar nas paredes, ao invés de travar completamente
            if (canWalk(px + dx, pz)) px += dx;
            if (canWalk(px, pz + dz)) pz += dz;
        }
    }
    glutPostRedisplay(); // desenha o novo frame com a nova posição da câmera
    glutTimerFunc(16, timer, 0); // chama o timer de novo em 16 ms (aprox. 60 fps)
}

// 5. mouse
void mouseMove(int x, int y) {

    if (inMenu) return; // evita que o mouse gire a câmera enquanto o menu está aberto

    int cx = winW / 2;
    int cy = winH / 2;

    if (x == cx && y == cy) return; // evita loop infinito quando a gente recentraliza

    float sens = 0.05f; // sensibilidade do mouse 
    int dx = x - cx; // quanto o mouse andou pro lado a partir do centro
    int dy = y - cy; // quanto o mouse andou pra cima/baixo a partir do centro

    yaw += dx * sens; // gira a câmera horizontalmente
    pitch -= dy * sens; // inverte o sinal pra que subir o mouse olhe pra cima

    // limita o ângulo vertical da câmera pra não virar de ponta cabeça
    if (pitch >  89.0f) pitch =  89.0f;
    if (pitch < -89.0f) pitch = -89.0f;

    glutWarpPointer(cx, cy); // teleporta o cursor de volta pro centro
    // o glutPostRedisplay não é mais necessário aqui, porque o loop de 60 fps vai redesenhar a tela o tempo todo
}

// função mouseclick para clicar na janela e voltar ao jogo, escondendo o cursor e centralizando ele na tela
void mouseClick(int button, int state, int x, int y) {
    if (inMenu && button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
        inMenu = false;
        glutSetCursor(GLUT_CURSOR_NONE);
        glutWarpPointer(winW / 2, winH / 2);
    }
}

// 3. init glut e loop 
int main(int argc, char** argv) {
    glutInit(&argc, argv); // init GLUT
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH); // dois buffers, cores RGB, z-buffer
    glutInitWindowSize(800, 600);
    glutCreateWindow("Resenha");

    texKrampusFur  = makeProceduralTex(34, 28, 26, 18, 15, 14, 11);
    texKrampusCoat = makeProceduralTex(125, 22, 24, 35, 10, 10, 22);
    texKrampusHorn = makeProceduralTex(110, 92, 70, 25, 20, 16, 33);

    glEnable(GL_TEXTURE_2D);
    texFloor = loadPNG("Floortexture_snow.png");
    textWall = loadPNG("Walltexture.jpg");
    texSky = loadPNG("Sky.png");
    skyQuad = gluNewQuadric();
    gluQuadricTexture(skyQuad, GL_TRUE);

    iniciarNeve();
    iniciarAudio();


    // cria uma display list do mapa pra desenhar mais rápido, chamando drawMaze() apenas uma vez
    mazeList = glGenLists(1);
    glNewList(mazeList, GL_COMPILE);
        drawMaze();
    glEndList();
    glDisable(GL_TEXTURE_2D);

    glEnable(GL_DEPTH_TEST); // z-buffer (o que está na frente tapa o que está atrás)
    glEnable(GL_CULL_FACE);  // descarta faces traseiras
    glEnable(GL_NORMALIZE);  // mantém as normais corretas após glScalef
    glClearColor(0.01f, 0.01f, 0.02f, 1.0f); // fundo quase preto, pra dar contraste com a lanterna

    // neblina 
    GLfloat fogColor[4] = {0.01f, 0.01f, 0.02f, 1.0f}; // mesma cor do fundo
    glFogfv(GL_FOG_COLOR, fogColor);
    glFogi(GL_FOG_MODE, GL_EXP2); // neblina exponencial
    glFogf(GL_FOG_DENSITY, 0.12f); // densidade da neblina (quanto maior, mais densa)

    glutDisplayFunc(display); // função de desenho
    glutReshapeFunc(reshape); // função de redimensionamento da janela

    // substitui glutKeyboardFunc por keyDown, keyUp e timer para permitir movimentação contínua
    glutKeyboardFunc(keyDown);
    glutKeyboardUpFunc(keyUp);
    glutTimerFunc(16, timer, 0);

    glutPassiveMotionFunc(mouseMove); // função de tratamento do movimento do mouse (sem clique)
    glutMouseFunc(mouseClick); // função de tratamento do clique do mouse, fazendo o mouse ficar
                               // invisível e centralizado na tela apenas quando o jogador clicar na tela

    glutMainLoop(); // loop principal do GLUT
    return 0;
}