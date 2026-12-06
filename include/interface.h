#pragma once

void drawText(float x, float y, const std::string& text) {
    glRasterPos2f(x, y);
    for (char c : text) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, c);
    }
}

// salva a projecao 3d e troca pra 2d (pixels da tela)
void beginOrtho2D() {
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
}

// volta pra projecao 3d normal
void endOrtho2D() {
    glEnable(GL_DEPTH_TEST);
    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
}

void drawMenu() {
    beginOrtho2D();

    // fundo do menu no centro da tela
    glColor3f(0.08f, 0.08f, 0.12f);
    glBegin(GL_QUADS);
        glVertex2f(winW / 2 - 180, winH / 2 - 80);
        glVertex2f(winW / 2 + 180, winH / 2 - 80);
        glVertex2f(winW / 2 + 180, winH / 2 + 80);
        glVertex2f(winW / 2 - 180, winH / 2 + 80);
    glEnd();

    if (gameResult == 1) {
        glColor3f(0.2f, 1.0f, 0.3f);
        drawText(winW / 2 - 80,  winH / 2 + 30, "VOCE ESCAPOU!");
        glColor3f(1.0f, 1.0f, 1.0f);
        drawText(winW / 2 - 140, winH / 2 - 10, "Clique ou ENTER p/ reiniciar");
    } else if (gameResult == 2) {
        glColor3f(1.0f, 0.15f, 0.15f);
        drawText(winW / 2 - 110, winH / 2 + 30, "O KRAMPUS TE PEGOU!");
        glColor3f(1.0f, 1.0f, 1.0f);
        drawText(winW / 2 - 140, winH / 2 - 10, "Clique ou ENTER p/ reiniciar");
    } else {
        glColor3f(1.0f, 0.2f, 0.2f);
        drawText(winW / 2 - 95,  winH / 2 + 30, "NOITE DO KRAMPUS");
        glColor3f(1.0f, 1.0f, 1.0f);
        drawText(winW / 2 - 135, winH / 2 - 10, "Clique ou ENTER para jogar");
    }
    drawText(winW / 2 - 90, winH / 2 - 45, "ESC para sair");

    endOrtho2D();
}

void drawHUD() {
    beginOrtho2D();

    float x = 20.0f, y = 20.0f, maxW = 200.0f, h = 18.0f;

    // fundo cinza da barra de estamina
    glColor3f(0.15f, 0.15f, 0.15f);
    glBegin(GL_QUADS);
        glVertex2f(x, y);
        glVertex2f(x + maxW, y);
        glVertex2f(x + maxW, y + h);
        glVertex2f(x, y + h);
    glEnd();

    // verde normal, vermelho se tiver exausto
    float curW = maxW * (stamina / 100.0f);
    if (exhausted) glColor3f(0.9f, 0.2f, 0.2f);
    else           glColor3f(0.2f, 0.85f, 0.35f);

    glBegin(GL_QUADS);
        glVertex2f(x, y);
        glVertex2f(x + curW, y);
        glVertex2f(x + curW, y + h);
        glVertex2f(x, y + h);
    glEnd();

    glColor3f(1.0f, 0.9f, 0.3f);
    drawText(20.0f, winH - 35.0f, "Chaves: " + std::to_string(keysCollected) + "/3");

    endOrtho2D();
}