#pragma once

// 3 mapas 15x15 mais fechados (1 = parede, 0 = livre)
int maps[3][ROWS][COLS] = {
    { // mapa 0: patrulha no anel do meio
        {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
        {1,0,0,0,1,0,0,0,0,0,1,0,0,0,1},
        {1,0,1,0,1,0,1,1,1,0,1,0,1,0,1},
        {1,0,1,0,0,0,0,0,0,0,0,0,1,0,1},
        {1,0,1,0,1,1,1,0,1,1,1,0,1,0,1},
        {1,0,0,0,1,0,0,0,0,0,1,0,0,0,1},
        {1,1,1,0,1,0,1,1,1,0,1,0,1,1,1},
        {1,0,0,0,0,0,1,0,0,0,0,0,0,0,1},
        {1,0,1,0,1,0,1,1,1,0,1,0,1,1,1},
        {1,0,1,0,1,0,0,0,0,0,1,0,0,0,1},
        {1,0,1,0,1,1,1,0,1,1,1,0,1,0,1},
        {1,0,1,0,0,0,0,0,0,0,0,0,1,0,1},
        {1,0,1,0,1,0,1,1,1,0,1,0,1,0,1},
        {1,0,0,0,1,0,0,0,0,0,1,0,0,0,1},
        {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1}
    },
    { // mapa 1: patrulha mais pra cima/direita
        {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
        {1,0,0,0,1,0,0,0,0,0,1,0,0,0,1},
        {1,0,1,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,1,1,0,1,1,0,1,1,1,1,0,1,1},
        {1,0,0,0,0,1,0,0,0,0,0,1,0,0,1},
        {1,1,1,1,0,1,0,1,1,1,0,1,0,1,1},
        {1,0,0,0,0,0,0,1,0,0,0,0,0,0,1},
        {1,0,1,1,0,1,0,1,0,1,1,1,0,1,1},
        {1,0,0,1,0,1,0,0,0,0,0,1,0,0,1},
        {1,1,0,1,0,1,1,1,0,1,1,1,0,1,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,1,1,1,0,1,1,1,0,1,1,1,0,1},
        {1,0,1,0,0,0,1,0,0,0,1,0,0,0,1},
        {1,0,0,0,1,0,0,0,1,0,0,0,1,0,1},
        {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1}
    },
    { // mapa 2: patrulha mais pra baixo/esquerda
        {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
        {1,0,0,0,0,1,0,0,0,1,0,0,0,0,1},
        {1,0,1,1,0,1,0,1,0,1,0,1,1,0,1},
        {1,0,1,0,0,0,0,1,0,0,0,0,1,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,1,1,0,1},
        {1,1,0,1,1,1,0,1,1,1,0,0,0,0,1},
        {1,0,0,1,0,0,0,0,0,1,0,1,1,1,1},
        {1,0,1,1,0,1,1,1,0,1,0,0,0,0,1},
        {1,0,0,0,0,1,0,0,0,0,0,1,1,0,1},
        {1,1,0,1,0,1,0,1,1,1,0,0,0,0,1},
        {1,0,0,1,0,0,0,0,0,1,0,1,1,0,1},
        {1,0,1,1,1,1,0,1,1,1,0,1,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,1,1},
        {1,0,1,1,0,1,1,1,0,1,1,0,0,0,1},
        {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1}
    }
};

// pontos de controle da curva catmull-rom de cada mapa
Pt2D patrolPts[3][NUM_PTS] = {
    {
        {14.0f,14.0f}, {30.0f,14.0f}, {46.0f,14.0f}, {46.0f,30.0f},
        {46.0f,46.0f}, {30.0f,46.0f}, {14.0f,46.0f}, {14.0f,30.0f}
    },
    {
        {18.0f,10.0f}, {34.0f,10.0f}, {50.0f,10.0f}, {50.0f,26.0f},
        {50.0f,42.0f}, {34.0f,42.0f}, {18.0f,42.0f}, {18.0f,26.0f}
    },
    {
        {10.0f,18.0f}, {26.0f,18.0f}, {42.0f,18.0f}, {42.0f,34.0f},
        {42.0f,50.0f}, {26.0f,50.0f}, {10.0f,50.0f}, {10.0f,34.0f}
    }
};

// calcula o ponto na curva catmull-rom entre p1 e p2 (t de 0 a 1)
Pt2D catmullRom(Pt2D p0, Pt2D p1, Pt2D p2, Pt2D p3, float t) {
    float t2 = t * t, t3 = t2 * t;
    Pt2D res;
    res.x = 0.5f * ((2.0f * p1.x) + (-p0.x + p2.x) * t +
                    (2.0f * p0.x - 5.0f * p1.x + 4.0f * p2.x - p3.x) * t2 +
                    (-p0.x + 3.0f * p1.x - 3.0f * p2.x + p3.x) * t3);
    res.z = 0.5f * ((2.0f * p1.z) + (-p0.z + p2.z) * t +
                    (2.0f * p0.z - 5.0f * p1.z + 4.0f * p2.z - p3.z) * t2 +
                    (-p0.z + 3.0f * p1.z - 3.0f * p2.z + p3.z) * t3);
    return res;
}

Pt2D pontoNaCurva(float u) {
    int i1 = ((int)floor(u)) % NUM_PTS;
    if (i1 < 0) i1 += NUM_PTS;
    int i0 = (i1 - 1 + NUM_PTS) % NUM_PTS;
    int i2 = (i1 + 1) % NUM_PTS;
    int i3 = (i1 + 2) % NUM_PTS;
    return catmullRom(patrolPts[currentMap][i0], patrolPts[currentMap][i1],
                      patrolPts[currentMap][i2], patrolPts[currentMap][i3], u - floor(u));
}

// colisao com raio 0.6 pra nao entrar nas paredes
bool canWalk(float nx, float nz) {
    float rc = 0.6f;
    float offsets[4][2] = { {rc, rc}, {-rc, rc}, {rc, -rc}, {-rc, -rc} };

    for (int i = 0; i < 4; i++) {
        int col = (int)((nx + offsets[i][0]) / CELL);
        int row = (int)((nz + offsets[i][1]) / CELL);
        if (row < 0 || row >= ROWS || col < 0 || col >= COLS) return false;
        if (maze[row][col] == 1) return false;
    }
    return true;
}

// checa se tem parede no meio entre dois pontos pro krampus nao ver atraves da parede
bool temLinhaDeVisao(float x1, float z1, float x2, float z2) {
    float dx = x2 - x1, dz = z2 - z1;
    float dist = hypot(dx, dz);
    int steps = (int)(dist / 0.35f);

    for (int i = 1; i < steps; i++) {
        float t = (float)i / steps;
        int col = (int)((x1 + dx * t) / CELL);
        int row = (int)((z1 + dz * t) / CELL);
        if (row < 0 || row >= ROWS || col < 0 || col >= COLS) return false;
        if (maze[row][col] == 1) return false;
    }
    return true;
}

// divide a parede em 16x16 pra luz da lanterna pegar bem no meio dela
void drawFace(float x0, float y0, float z0, float x1, float y1, float z1,
              float nx, float ny, float nz, float tileU = 1.0f, float tileV = 1.0f) {
    const int div = 16;
    glNormal3f(nx, ny, nz);
    glBegin(GL_QUADS);
    for (int i = 0; i < div; i++) {
        float t0 = (float)i / div, t1 = (float)(i + 1) / div;
        float u0 = t0 * tileU,     u1 = t1 * tileU;
        float xa = x0 + (x1 - x0) * t0, xb = x0 + (x1 - x0) * t1;
        float za = z0 + (z1 - z0) * t0, zb = z0 + (z1 - z0) * t1;

        for (int j = 0; j < div; j++) {
            float s0 = (float)j / div, s1 = (float)(j + 1) / div;
            float v0 = (1.0f - s0) * tileV;
            float v1 = (1.0f - s1) * tileV;
            float ya = y0 + (y1 - y0) * s0;
            float yb = y0 + (y1 - y0) * s1;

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
    glColor3f(1.0f, 1.0f, 1.0f);
    glBindTexture(GL_TEXTURE_2D, texWall);

    // 4 lados em sentido anti-horario pro back-face culling funcionar
    drawFace(x0, 0, z1, x1, WALL_H, z1,  0, 0,  1); // sul
    drawFace(x1, 0, z0, x0, WALL_H, z0,  0, 0, -1); // norte
    drawFace(x1, 0, z1, x1, WALL_H, z0,  1, 0,  0); // leste
    drawFace(x0, 0, z0, x0, WALL_H, z1, -1, 0,  0); // oeste
}

// divide o chao em 16x16 pelo mesmo motivo das paredes
void drawFloorCell(float x, float z) {
    const int div = 16;
    float step = CELL / div;
    float tile = 2.0f;

    glBindTexture(GL_TEXTURE_2D, texFloor);
    glColor3f(1.0f, 1.0f, 1.0f);
    glNormal3f(0.0f, 1.0f, 0.0f);
    glBegin(GL_QUADS);
    for (int i = 0; i < div; i++) {
        float u0 = ((float)i / div) * tile;
        float u1 = ((float)(i + 1) / div) * tile;
        float xa = x + i * step, xb = xa + step;

        for (int j = 0; j < div; j++) {
            float v0 = ((float)j / div) * tile;
            float v1 = ((float)(j + 1) / div) * tile;
            float za = z + j * step, zb = za + step;

            glTexCoord2f(u0, v1); glVertex3f(xa, 0.0f, zb);
            glTexCoord2f(u1, v1); glVertex3f(xb, 0.0f, zb);
            glTexCoord2f(u1, v0); glVertex3f(xb, 0.0f, za);
            glTexCoord2f(u0, v0); glVertex3f(xa, 0.0f, za);
        }
    }
    glEnd();
}

void drawMaze() {
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            if (maze[r][c] == 1) drawWallBlock(c * CELL, r * CELL);
            else                 drawFloorCell(c * CELL, r * CELL);
        }
    }
}

// compila o mapa numa display list pra rodar mais leve
void rebuildMazeList() {
    if (mazeList != 0) glDeleteLists(mazeList, 1);
    glEnable(GL_TEXTURE_2D);
    mazeList = glGenLists(1);
    glNewList(mazeList, GL_COMPILE);
        drawMaze();
    glEndList();
    glDisable(GL_TEXTURE_2D);
}

void drawCurve() {
    if (!showCurve) return;
    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_LINE_BIT);
    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);
    glLineWidth(2.5f);
    glColor3f(1.0f, 0.2f, 0.2f);
    glBegin(GL_LINE_LOOP);
    for (int i = 0; i < NUM_PTS * 16; i++) {
        Pt2D p = pontoNaCurva((float)i / 16.0f);
        glVertex3f(p.x, 0.15f, p.z);
    }
    glEnd();
    glPopAttrib();
}

void drawKeys() {
    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT);
    glDisable(GL_TEXTURE_2D);
    for (int i = 0; i < 3; i++) {
        if (keyItems[i].collected) continue;
        glPushMatrix();
            glTranslatef(keyItems[i].x, 1.1f + 0.15f * sin(keyAngle * 0.05f), keyItems[i].z);
            glRotatef(keyAngle, 0.0f, 1.0f, 0.0f);
            glColor3f(1.0f, 0.85f, 0.15f);
            glutSolidTorus(0.06, 0.22, 8, 16);
            glTranslatef(0.32f, 0.0f, 0.0f);
            glScalef(0.55f, 0.08f, 0.08f);
            glutSolidCube(1.0);
        glPopMatrix();
    }
    glPopAttrib();
}

void drawExitDoor() {
    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT);
    glDisable(GL_TEXTURE_2D);
    glPushMatrix();
        glTranslatef(exitX, 1.5f, exitZ);
        if (keysCollected >= 3) glColor3f(0.15f, 0.85f, 0.25f); // verde = aberta
        else                    glColor3f(0.75f, 0.12f, 0.12f); // vermelha = trancada
        glScalef(2.0f, 3.0f, 0.25f);
        glutSolidCube(1.0);
    glPopMatrix();
    glPopAttrib();
}

// sorteia 3 lugares livres pras chaves longe do spawn e da porta
void initRandomKeys() {
    std::vector<Pt2D> livres;
    for (int r = 1; r < ROWS - 1; r++) {
        for (int c = 1; c < COLS - 1; c++) {
            if (maze[r][c] == 0) {
                float cx = c * CELL + CELL / 2.0f;
                float cz = r * CELL + CELL / 2.0f;
                if (hypot(cx - 6.0f, cz - 54.0f) > 14.0f && hypot(cx - exitX, cz - exitZ) > 8.0f) {
                    livres.push_back({ cx, cz });
                }
            }
        }
    }
    for (int i = 0; i < 3; i++) {
        int idx = rand() % livres.size();
        keyItems[i] = { livres[idx].x, livres[idx].z, false };
        livres.erase(livres.begin() + idx);
    }
    keysCollected = 0;
}