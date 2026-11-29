#include <GL/glut.h>
#include <cmath> // para funcs matemáticas que serão usadas pra girar a camera
#include <string> 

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

// função auxiliar para desenhar texto na tela
void drawText(float x, float y, std::string text) {
    glRasterPos2f(x, y); // "cursor" do texto na tela
    for (char c : text) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, c);
    }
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
              float nx, float ny, float nz) {
    int div = 16;
    glNormal3f(nx, ny, nz);
    glBegin(GL_QUADS);
    for (int i = 0; i < div; i++) {
        float t0 = (float)i / div;
        float t1 = (float)(i + 1) / div;
        float xa = x0 + (x1 - x0) * t0, xb = x0 + (x1 - x0) * t1;
        float za = z0 + (z1 - z0) * t0, zb = z0 + (z1 - z0) * t1;

        for (int j = 0; j < div; j++) {
            float ya = y0 + (y1 - y0) * ((float)j / div);
            float yb = y0 + (y1 - y0) * ((float)(j + 1) / div);

            glVertex3f(xa, ya, za);
            glVertex3f(xb, ya, zb);
            glVertex3f(xb, yb, zb);
            glVertex3f(xa, yb, za);
        }
    }
    glEnd();
}

void drawWallBlock(float x, float z) {
    float x0 = x, x1 = x + CELL;
    float z0 = z, z1 = z + CELL;
    glColor3f(0.65f, 0.65f, 0.68f); // um pouco mais clara pra responder melhor à luz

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

    glColor3f(0.25f, 0.28f, 0.25f);
    glNormal3f(0.0f, 1.0f, 0.0f);
    glBegin(GL_QUADS);
    for (int i = 0; i < div; i++) {
        float xa = x + i * step;
        float xb = xa + step;
        for (int j = 0; j < div; j++) {
            float za = z + j * step;
            float zb = za + step;

            // Sentido anti-horário visto de cima (+Y) pro GL_CULL_FACE não esconder
            glVertex3f(xa, 0.0f, zb);
            glVertex3f(xb, 0.0f, zb);
            glVertex3f(xb, 0.0f, za);
            glVertex3f(xa, 0.0f, za);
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
    glCallList(mazeList);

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

    if (k == 'f' || k == 'F') flashlightOn = !flashlightOn;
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

    // cria uma display list do mapa pra desenhar mais rápido, chamando drawMaze() apenas uma vez
    mazeList = glGenLists(1);
    glNewList(mazeList, GL_COMPILE);
        drawMaze();
    glEndList();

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