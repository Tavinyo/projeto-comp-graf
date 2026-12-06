// ===================== KRAMPUS ARTICULADO (OpenGL 2.1) =====================
// Usa: texKrampusFur, texKrampusCoat, texKrampusHorn (ja carregadas no seu codigo)
// Precisa de <math.h> e <stdlib.h>

enum {
    TRONCO, PEITO, PESCOCO, CABECA, MANDIBULA, LINGUA1, LINGUA2, LINGUA3,
    OMBRO_D, COTOVELO_D, PULSO_D, OMBRO_E, COTOVELO_E, PULSO_E, DEDO1, DEDO2,
    QUADRIL_D, JOELHO_D, TORNOZELO_D, QUADRIL_E, JOELHO_E, TORNOZELO_E,
    CASACO, CORRENTE, NUM_J
};
struct Rot { float x, y, z; };
const Rot base[NUM_J] = {
    {8,0,0},{5,0,0},{5,0,0},{-8,0,0},{18,0,0},{-12,0,0},{4,0,0},{22,0,0},
    {-15,0,-35},{-55,0,0},{-10,0,0},{0,0,28},{-25,0,0},{0,0,0},
    {-15,0,0},{-30,0,0},
    {-30,0,-10},{45,0,0},{-23,0,0},{-22,0,10},{35,0,0},{-21,0,0},
    {0,0,0},{0,0,0}
};
static Rot anim[NUM_J];
static float tempo = 0.0f;
static const float PI_K = 3.14159265f;

static void junta(int j) {
    glRotatef(base[j].z + anim[j].z, 0, 0, 1);
    glRotatef(base[j].y + anim[j].y, 0, 1, 0);
    glRotatef(base[j].x + anim[j].x, 1, 0, 0);
}

// troca de material: com textura (tom claro) ou cor lisa
static void textura(GLuint t, float r, float g, float b) {
    glEnable(GL_TEXTURE_2D); glBindTexture(GL_TEXTURE_2D, t); glColor3f(r, g, b);
}
static void lisa(float r, float g, float b) { glDisable(GL_TEXTURE_2D); glColor3f(r, g, b); }

// ---------------- primitivas (normais por face = visual facetado) ----------
void pele()   { textura(texKrampusFur, .65f,.60f,.58f); }
void pelo()   { textura(texKrampusFur, 1,1,1); }
void casaco() { textura(texKrampusCoat, 1,1,1); }
void couro()  { textura(texKrampusHorn, .85f,.78f,.68f); }
void osso()   { lisa(.80f,.74f,.60f); }
void preto()  { textura(texKrampusFur, .35f,.32f,.30f); }

// emite a face com normal e coordenadas de textura (projecao pelo eixo dominante)
void face(const float* const* v, int n, const float* nm) {
    float ax = fabsf(nm[0]), ay = fabsf(nm[1]), az = fabsf(nm[2]);
    int u = (ax >= ay && ax >= az) ? 2 : 0;
    int w = (ay > ax && ay >= az) ? 2 : 1;
    glNormal3fv(nm);
    glBegin(GL_POLYGON);
    for (int i = 0; i < n; i++) { glTexCoord2f(v[i][u]*2.0f, v[i][w]*2.0f); glVertex3fv(v[i]); }
    glEnd();
}
void tri(const float* a, const float* b, const float* c) {
    float u[3] = {b[0]-a[0], b[1]-a[1], b[2]-a[2]};
    float v[3] = {c[0]-a[0], c[1]-a[1], c[2]-a[2]};
    float n[3] = {u[1]*v[2]-u[2]*v[1], u[2]*v[0]-u[0]*v[2], u[0]*v[1]-u[1]*v[0]};
    const float* p[3] = {a, b, c};
    face(p, 3, n);
}
// tronco de cone ao longo de Y: de y0 (raio r0) ate y1 (raio r1), com tampas
void prisma(float y0, float r0, float y1, float r1, int n = 7) {
    if (y1 < y0) { float t=y0; y0=y1; y1=t; t=r0; r0=r1; r1=t; }
    for (int i = 0; i < n; i++) {
        float a = 2*PI_K*i/n, b = 2*PI_K*(i+1)/n;
        float p[3] = {r0*sinf(a), y0, r0*cosf(a)}, q[3] = {r0*sinf(b), y0, r0*cosf(b)};
        float s[3] = {r1*sinf(b), y1, r1*cosf(b)}, t[3] = {r1*sinf(a), y1, r1*cosf(a)};
        float c0[3] = {0,y0,0}, c1[3] = {0,y1,0};
        if (r0 > 0) { tri(p, q, s); tri(c0, q, p); }
        else tri(p, q, s);
        if (r1 > 0) { tri(p, s, t); tri(c1, t, s); }
    }
}
// elipsoide de poucos poligonos
void bola(float x, float y, float z, float rx, float ry, float rz, int n = 8, int m = 5) {
    glPushMatrix(); glTranslatef(x, y, z); glScalef(rx, ry, rz);
    for (int j = 0; j < m; j++) {
        float u = -PI_K/2 + PI_K*j/m, v = -PI_K/2 + PI_K*(j+1)/m;
        for (int i = 0; i < n; i++) {
            float a = 2*PI_K*i/n, b = 2*PI_K*(i+1)/n;
            float p[3] = {cosf(u)*sinf(a), sinf(u), cosf(u)*cosf(a)};
            float q[3] = {cosf(u)*sinf(b), sinf(u), cosf(u)*cosf(b)};
            float s[3] = {cosf(v)*sinf(b), sinf(v), cosf(v)*cosf(b)};
            float t[3] = {cosf(v)*sinf(a), sinf(v), cosf(v)*cosf(a)};
            if (j > 0) tri(p, q, s);
            if (j < m-1) tri(p, s, t);
        }
    }
    glPopMatrix();
}
void caixa(float x, float y, float z, float sx, float sy, float sz) {
    static const int f[6][4] = {{0,4,6,2},{1,3,7,5},{0,1,5,4},{2,6,7,3},{0,2,3,1},{4,5,7,6}};
    float v[8][3];
    for (int i = 0; i < 8; i++) {
        v[i][0] = x + ((i&1)?sx:-sx)/2; v[i][1] = y + ((i&2)?sy:-sy)/2; v[i][2] = z + ((i&4)?sz:-sz)/2;
    }
    for (int k = 0; k < 6; k++) {
        const int* q = f[k];
        // garante a normal apontando para fora
        float *a=v[q[0]], *b=v[q[1]], *c=v[q[2]], *d=v[q[3]];
        float u[3]={b[0]-a[0],b[1]-a[1],b[2]-a[2]}, w[3]={c[0]-a[0],c[1]-a[1],c[2]-a[2]};
        float nx=u[1]*w[2]-u[2]*w[1], ny=u[2]*w[0]-u[0]*w[2], nz=u[0]*w[1]-u[1]*w[0];
        if (nx*(a[0]+c[0]-2*x) + ny*(a[1]+c[1]-2*y) + nz*(a[2]+c[2]-2*z) < 0) { nx=-nx; ny=-ny; nz=-nz; }
        float nm[3] = {nx, ny, nz};
        const float* p[4] = {a, b, c, d};
        face(p, 4, nm);
    }
}
// cone de (ax,ay,az) ate (bx,by,bz)
void osso3(float ax,float ay,float az,float bx,float by,float bz,float r0,float r1,int n=5) {
    float dx=bx-ax, dy=by-ay, dz=bz-az, L=sqrtf(dx*dx+dy*dy+dz*dz);
    glPushMatrix(); glTranslatef(ax,ay,az);
    float ang = acosf(dy/L)*180/PI_K;
    if (fabsf(dx)+fabsf(dz) > 1e-5f) glRotatef(ang, dz, 0, -dx);
    else if (dy < 0) glRotatef(180, 1, 0, 0);
    prisma(0, r0, L, r1, n);
    glPopMatrix();
}

// ---------------- partes do corpo ----------------
void chifre(float lado) {
    glPushMatrix();
    glTranslatef(lado*.22f, .55f, 0);
    glRotatef(-lado*28, 0, 0, 1);
    glRotatef(-8, 1, 0, 0);
    float r = .145f;
    for (int i = 0; i < 11; i++) {
        float r2 = r*.86f, h = .13f;
        textura(texKrampusHorn, 1,1,1); prisma(0, r*1.12f, h*.35f, r*1.08f, 7);   // anel
        textura(texKrampusHorn, .75f,.72f,.68f); prisma(h*.3f, r*.96f, h*1.12f, r2, 7);
        glTranslatef(0, h, 0);
        glRotatef(-lado*(i < 2 ? -3 : 11), 0, 0, 1);
        glRotatef(-6, 1, 0, 0);
        r = r2;
    }
    textura(texKrampusHorn, .5f,.46f,.42f); prisma(0, r, .16f, 0, 6);
    glPopMatrix();
}

void lingua() {
    lisa(.80f,.16f,.22f);
    glPushMatrix();
    glTranslatef(.03f, 0, .49f);
    const int j[3] = {LINGUA1, LINGUA2, LINGUA3};
    const float w[4] = {.19f,.18f,.14f,.01f};
    for (int i = 0; i < 3; i++) {
        junta(j[i]);
        glPushMatrix(); glScalef(1, 1, .35f); prisma(0, w[i]/1.6f, -.22f, w[i+1]/1.6f, 6); glPopMatrix();
        glTranslatef(0, -.2f, 0);
    }
    glPopMatrix();
}

void cabeca() {
    pele();
    bola(0, .30f, 0, .39f, .40f, .35f);
    bola(0, .17f, .27f, .25f, .15f, .24f, 7, 4);               // focinho
    preto(); bola(-.07f,.22f,.50f,.035f,.03f,.02f,5,3); bola(.07f,.22f,.50f,.035f,.03f,.02f,5,3);
    for (int s = -1; s <= 1; s += 2) {
        pele();
        osso3(s*.32f,.34f,0, s*.64f,.50f,-.05f, .12f, 0, 4);     // orelha
        osso3(s*.04f,.37f,.34f, s*.30f,.51f,.27f, .065f,.035f, 4); // sobrancelha
        // olhos emissivos
        glPushAttrib(GL_ENABLE_BIT);
        glDisable(GL_LIGHTING); glDisable(GL_TEXTURE_2D);
        lisa(.9f,.12f,0);  bola(s*.16f,.35f,.31f,.095f,.062f,.05f,6,4);
        lisa(1,.85f,.1f);  bola(s*.15f,.35f,.355f,.048f,.040f,.022f,6,4);
        glPopAttrib();
        chifre((float)s);
    }
    lisa(.22f,.02f,.02f); bola(0,.02f,.20f,.22f,.09f,.19f,7,4);    // boca
    osso();
    for (int i = -3; i <= 3; i++) {                               // dentes de cima
        float x = i*.062f, z = .45f - .012f*i*i, h = (abs(i)==2) ? .15f : .07f;
        osso3(x,.09f,z, x,.09f-h,z+.01f, .027f, 0, 4);
    }
    glPushMatrix();                                               // mandibula
    glTranslatef(0, .06f, .04f);
    junta(MANDIBULA);
    pele(); bola(0,-.07f,.20f,.22f,.075f,.23f,7,4);
    osso3(0,-.08f,.2f, 0,-.34f,.2f, .13f, 0, 5);                  // barbicha
    osso();
    for (int i = -3; i <= 3; i++) {
        float x = i*.055f, z = .40f - .011f*i*i, h = (abs(i)==2) ? .13f : .055f;
        osso3(x,-.04f,z, x,-.04f+h,z, .024f, 0, 4);
    }
    lingua();
    glPopMatrix();
}

// um dedo com 2 articulacoes + garra
void dedo(float x, float ang, float comp) {
    glPushMatrix();
    glTranslatef(x, -.20f, 0);
    glRotatef(ang, 0, 0, 1);
    junta(DEDO1);
    pele(); prisma(0,.042f,-comp,.034f,5);
    glTranslatef(0,-comp,0); bola(0,0,0,.038f,.038f,.038f,5,3);
    junta(DEDO2);
    prisma(0,.034f,-comp*.8f,.028f,5);
    glTranslatef(0,-comp*.8f,0);
    glRotatef(-25,1,0,0);
    lisa(.50f,.40f,.26f); prisma(0,.028f,-.19f,0,4);
    glPopMatrix();
}

void feixeDeVaras() {
    glPushMatrix();
    glTranslatef(0, -.13f, .08f);
    // aponta para cima e para fora, compensando a pose do braco
    glRotatef(100, 1, 0, 0);
    glRotatef(20, 0, 0, 1);
    for (int i = 0; i < 9; i++) {
        float a = (i-4)*.075f, b = ((i*37)%5-2)*.05f, L = 1.05f + ((i*13)%4)*.07f;
        osso(); osso3((i-4)*.012f, -.28f, 0,  a*L*1.25f, L, b, .024f, .011f, 4);
        osso3(a*.65f*L, .55f*L, b*.55f,  a*L*1.25f+((i&1)?.12f:-.12f), .85f*L, b, .014f, .004f, 3);
    }
    couro(); prisma(-.12f,.085f,-.04f,.085f,7); prisma(.13f,.09f,.19f,.09f,7);
    glPopMatrix();
}

void corrente() {
    glPushMatrix();
    glTranslatef(0, -.2f, .02f);
    // mantem a corrente pendurada para baixo
    glRotatef(75, 1, 0, 0); glRotatef(30, 0, 0, 1);
    lisa(.24f,.24f,.27f);
    for (int i = 0; i < 8; i++) {
        junta(CORRENTE);
        glPushMatrix();
        if (i & 1) glRotatef(90, 0, 1, 0);
        caixa(-.04f,-.06f,0, .025f,.13f,.025f); caixa(.04f,-.06f,0, .025f,.13f,.025f);
        caixa(0,0,0, .105f,.025f,.025f);        caixa(0,-.12f,0, .105f,.025f,.025f);
        glPopMatrix();
        glTranslatef(0,-.105f,0);
    }
    glPopMatrix();
}

void braco(int lado) { // -1 = esquerda da tela (varas), +1 = direita (garras)
    int om = lado < 0 ? OMBRO_D : OMBRO_E;
    glPushMatrix();
    glTranslatef(lado*.56f, .66f, 0);
    junta(om);
    casaco(); bola(0,0,0,.21f,.20f,.21f,7,4); prisma(0,.19f,-.68f,.14f,7);
    glTranslatef(0,-.68f,0);
    junta(om+1);
    bola(0,0,0,.14f,.14f,.14f,6,4); prisma(0,.14f,-.50f,.17f,7);
    for (int i = 0; i < 7; i++) {                 // punho rasgado
        float a = 2*PI_K*i/7;
        osso3(.14f*sinf(a),-.48f,.14f*cosf(a), .18f*sinf(a),-.62f-.05f*(i%3),.18f*cosf(a), .06f,0,3);
    }
    pelo(); prisma(-.45f,.09f,-.68f,.08f,6);
    glTranslatef(0,-.68f,0);
    junta(om+2);
    pele(); bola(0,-.10f,0,.14f,.14f,.095f,6,4);
    if (lado > 0) {
        for (int i = 0; i < 4; i++) dedo((i-1.5f)*.075f, (i-1.5f)*11, .17f);
        dedo(-.14f, -48, .12f);                   // polegar
    } else {
        feixeDeVaras();
        corrente();
        pele();
        for (int i = 0; i < 4; i++) caixa(0,-.04f-.065f*i,.12f, .25f,.055f,.11f); // dedos fechados
    }
    glPopMatrix();
}

void perna(int lado) {
    int q = lado < 0 ? QUADRIL_D : QUADRIL_E;
    glPushMatrix();
    glTranslatef(lado*.26f, 0, 0);
    junta(q);
    pelo(); prisma(.05f,.21f,-.70f,.13f,7);
    for (int i = 0; i < 9; i++) {                 // tufos de pelo
        float a = 2*PI_K*i/9;
        osso3(.12f*sinf(a),-.52f,.12f*cosf(a), .17f*sinf(a),-.77f,.17f*cosf(a), .06f,0,3);
    }
    glTranslatef(0,-.72f,0);
    junta(q+1);
    pele(); bola(0,0,0,.145f,.145f,.145f,7,5);
    preto(); prisma(0,.11f,-.68f,.095f,7);
    glTranslatef(0,-.70f,0);
    junta(q+2);
    pele(); bola(0,0,0,.11f,.11f,.11f,7,4);
    prisma(0,.10f,-.12f,.12f,6);
    textura(texKrampusHorn, .45f,.40f,.36f);
    for (int s = -1; s <= 1; s += 2) {            // casco fendido
        glPushMatrix(); glTranslatef(s*.085f,-.28f,.07f); glRotatef(s*12,0,1,0);
        glScalef(.75f,1,1.35f); prisma(0,.15f,.19f,.08f,5); glPopMatrix();
    }
    glPopMatrix();
}

// painel do casaco com barra rasgada, preso na cintura
void aba(float angulo, float comp, int i) {
    glPushMatrix();
    glRotatef(angulo, 0, 1, 0);
    glTranslatef(0, .08f, .35f);
    junta(CASACO);
    glRotatef(-17 - 2*sinf(tempo*3 + i), 1, 0, 0);
    casaco();
    float a[3]={-.15f,0,0}, b[3]={.15f,0,0}, c[3]={.18f,-comp,0}, d[3]={-.18f,-comp,0};
    tri(a,d,c); tri(a,c,b);
    for (int k = 0; k < 3; k++) {
        float x = -.18f + .12f*k;
        float p[3]={x,-comp,0}, r[3]={x+.12f,-comp,0};
        float t[3]={x+.04f*(1+(k+i)%2), -comp-.12f-.08f*((k*7+i*3)%3), 0};
        tri(p,t,r);
    }
    glPopMatrix();
}

void saco() {
    couro();
    bola(.30f,.62f,-.62f,.56f,.66f,.44f,7,5);
    bola(.28f,1.20f,-.55f,.22f,.18f,.20f,6,4);
    textura(texKrampusHorn, 1,.9f,.75f);                          // alca atravessada
    osso3(.44f,.95f,.22f, .40f,.50f,.39f, .065f,.065f,4);
    osso3(.40f,.50f,.39f, .30f,.04f,.34f, .065f,.065f,4);
    osso3(.44f,.95f,.22f, .36f,1.05f,-.35f, .065f,.065f,4);
}

static void animarKrampus(float phase) {
    tempo = phase / 5.0f;
    for (int i = 0; i < NUM_J; i++) anim[i] = Rot{0,0,0};
    float s = sinf(tempo*2);
    anim[PEITO].x = 1.5f*s; anim[CABECA].y = 4*sinf(tempo*.9f);
    anim[MANDIBULA].x = 4*s; anim[LINGUA2].x = 8*sinf(tempo*4); anim[LINGUA3].z = 14*sinf(tempo*5);
    anim[DEDO1].x = 8*sinf(tempo*3); anim[DEDO2].x = 10*sinf(tempo*3+1);
    anim[CORRENTE].z = 2.5f*sinf(tempo*2.5f);
    {
        float p = sinf(phase);
        anim[QUADRIL_D].x = 25*p;  anim[QUADRIL_E].x = -25*p;
        anim[JOELHO_D].x = p < 0 ? -35*p : 0; anim[JOELHO_E].x = p > 0 ? 35*p : 0;
        anim[TORNOZELO_D].x = -10*p; anim[TORNOZELO_E].x = 10*p;
        anim[OMBRO_D].x = -12*p; anim[OMBRO_E].x = 20*p; anim[COTOVELO_E].x = -10*fabsf(p);
        anim[TRONCO].y = 6*p; anim[CASACO].x = -6*fabsf(p);
    }
}

void drawKrampus(float x, float z, float yawDeg, float phase)
{
    animarKrampus(phase);

    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_LIGHTING_BIT | GL_TEXTURE_BIT);
    glEnable(GL_NORMALIZE);
    glEnable(GL_COLOR_MATERIAL);
    glShadeModel(GL_FLAT);

    glPushMatrix();
    glTranslatef(x, fabsf(sinf(phase)) * 0.05f, z);
    glRotatef(-yawDeg, 0.0f, 1.0f, 0.0f);
    glScalef(0.85f, 0.85f, 0.85f);           // tamanho geral
    glTranslatef(0.0f, 1.60f, 0.0f);         // altura do quadril

    perna(-1); perna(1);
    pelo(); bola(0,.02f,0,.38f,.24f,.28f,8,4);
    for (int i = 0; i < 11; i++) {                // abas (abertura na frente)
        float ang = 42 + i*27.6f;
        aba(ang, .62f + .10f*(i%3), i);
    }
    couro(); prisma(.06f,.37f,.17f,.37f,10);

    junta(TRONCO);
    pelo(); prisma(0,.34f,.52f,.38f,8);
    junta(PEITO);                                 // pivo na base do peito
    glTranslatef(0,.05f,0);
    pelo(); bola(0,.52f,.07f,.36f,.50f,.28f,8,5);
    for (int i = 0; i < 18; i++) {                // pelos no peito
        float x = ((i%3)-1)*.13f + ((i/3)&1)*.05f, y = .18f + (i/3)*.13f;
        osso3(x,y+.1f,.30f, x,y-.07f,.37f, .045f,0,3);
    }
    casaco();
    bola(0,.50f,-.12f,.52f,.58f,.31f,9,5);        // costas
    for (int s = -1; s <= 1; s += 2) {
        casaco();
        glPushMatrix(); glTranslatef(s*.36f,.38f,.08f); glRotatef(s*8,0,0,1);
        prisma(-.45f,.19f,.35f,.25f,6); glPopMatrix();
        textura(texKrampusCoat, .75f,.75f,.75f);                      // lapelas e gola
        float a[3]={s*.16f,.90f,.34f}, b[3]={s*.52f,.82f,.30f}, c[3]={s*.19f,.20f,.38f};
        if (s > 0) tri(a,c,b); else tri(a,b,c);
        float d[3]={s*.20f,.88f,.28f}, e[3]={s*.52f,1.16f,.02f}, f[3]={s*.52f,.82f,.26f};
        if (s > 0) tri(d,f,e); else tri(d,e,f);
    }
    saco();
    braco(-1); braco(1);
    glTranslatef(0,.92f,.04f);
    junta(PESCOCO);
    pele(); prisma(0,.20f,.24f,.18f,7);
    glTranslatef(0,.12f,.04f);
    junta(CABECA);
    glScalef(.98f,.98f,.98f);
    cabeca();
    glPopMatrix();
    glPopAttrib();
}
