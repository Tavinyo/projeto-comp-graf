#pragma once

// sistema de neve
const int   NUM_FLOCOS = 1500;
const float AREA_NEVE  = 24.0f; // area de neve em volta do jogador
const float TETO_NEVE  = 6.0f;

struct Floco { float x, y, z, vel, fase; };
Floco neve[NUM_FLOCOS];

void iniciarNeve() {
    for (int i = 0; i < NUM_FLOCOS; i++) {
        neve[i] = {
            aleatorio(0, AREA_NEVE),
            aleatorio(0, TETO_NEVE),
            aleatorio(0, AREA_NEVE),
            aleatorio(0.012f, 0.035f),
            aleatorio(0.0f, 6.28f)
        };
    }
}

void atualizarNeve() {
    for (int i = 0; i < NUM_FLOCOS; i++) {
        Floco& f = neve[i];
        f.y    -= f.vel;
        f.fase += 0.03f;
        f.x    += sin(f.fase) * 0.004f; // balanco do vento
        if (f.y < 0.0f) f.y += TETO_NEVE;
    }
}

// repete o floco em volta do jogador pra neve acompanhar sem grudar na camera
float envolver(float v, float centro) {
    float d = fmod(v - centro, AREA_NEVE);
    if (d < 0) d += AREA_NEVE;
    return centro + d - AREA_NEVE / 2.0f;
}

void desenharNeve() {
    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_POINT_BIT);
    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);
    glPointSize(2.5f);
    glColor3f(0.8f, 0.83f, 0.9f);

    glBegin(GL_POINTS);
    for (int i = 0; i < NUM_FLOCOS; i++) {
        glVertex3f(envolver(neve[i].x, px), neve[i].y, envolver(neve[i].z, pz));
    }
    glEnd();
    glPopAttrib();
}

// esfera de ceu seguindo a camera pra parecer longe
void desenharCeu() {
    if (!texSky) return;
    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_DEPTH_BUFFER_BIT);
    glDisable(GL_LIGHTING);
    glDisable(GL_FOG);
    glDisable(GL_CULL_FACE); // estamos vendo a esfera por dentro
    glDepthMask(GL_FALSE);   // ceu nao escreve no z-buffer pra nao tapar nada
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, texSky);
    glColor3f(0.40f, 0.45f, 0.60f); // escurece um pouco pra combinar com o clima

    glPushMatrix();
        glTranslatef(px, 1.7f, pz);
        glRotatef(-90.0f, 1, 0, 0);
        gluSphere(skyQuad, 50.0, 32, 32);
    glPopMatrix();

    glPopAttrib();
}