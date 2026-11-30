#include <GL/freeglut.h>
#include <cmath>
#include <cstdlib>

const float PI = 3.14159265f;

float angulo = 0;
float rotacao = 0;
bool pausado = false;
bool luzLigada = true;
int tempoAnterior = 0;

void configurarLuz() {
    GLfloat ambiente[] = {0.15f, 0.15f, 0.18f, 1};
    GLfloat difusa[] = {1, 0.96f, 0.85f, 1};
    GLfloat especular[] = {1, 1, 1, 1};
    GLfloat ambienteGlobal[] = {0, 0, 0, 1};
    GLfloat reflexo[] = {0.25f, 0.25f, 0.25f, 1};

    glEnable(GL_LIGHT0);
    glLightfv(GL_LIGHT0, GL_AMBIENT, ambiente);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, difusa);
    glLightfv(GL_LIGHT0, GL_SPECULAR, especular);
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, ambienteGlobal);
    glLightModeli(GL_LIGHT_MODEL_LOCAL_VIEWER, GL_TRUE);

    glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);
    glEnable(GL_COLOR_MATERIAL);

    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, reflexo);
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, 30);

    glEnable(GL_NORMALIZE);
    glShadeModel(GL_SMOOTH);
}

void desenharEstrelas() {
    glDisable(GL_LIGHTING);
    glPointSize(2);

    glBegin(GL_POINTS);
    for (int i = 0; i < 180; i++) {
        // Posicoes fixas: as estrelas nao mudam a cada quadro.
        float x = ((i * 73) % 360 - 180) / 10.0f;
        float y = ((i * 47) % 240 - 120) / 10.0f;
        float brilho = 0.4f + (i % 6) * 0.1f;

        glColor3f(brilho, brilho, brilho);
        glVertex3f(x, y, -25);
    }
    glEnd();
}

void desenharSol() {
    glDisable(GL_LIGHTING);

    // Halo transparente, voltado para a camera.
    glPushMatrix();
    glRotatef(-30, 1, 0, 0);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);

    glBegin(GL_TRIANGLE_STRIP);
    for (int i = 0; i <= 80; i++) {
        float a = 2 * PI * i / 80;

        glColor4f(1, 0.55f, 0.05f, 0.45f);
        glVertex3f(1.05f * std::cos(a),
                   1.05f * std::sin(a), 0);

        glColor4f(1, 0.35f, 0, 0);
        glVertex3f(1.65f * std::cos(a),
                   1.65f * std::sin(a), 0);
    }
    glEnd();

    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);
    glPopMatrix();

    glColor3f(1, 0.82f, 0.18f);
    glutSolidSphere(1.1, 48, 32);
}

// Converte latitude e longitude em um ponto sobre a Terra.
void pontoNaTerra(float latitude, float longitude, float raio) {
    float lat = latitude * PI / 180;
    float lon = longitude * PI / 180;

    float x = std::cos(lat) * std::cos(lon);
    float y = std::sin(lat);
    float z = std::cos(lat) * std::sin(lon);

    glNormal3f(x, y, z);
    glVertex3f(raio * x, raio * y, raio * z);
}

// Desenha uma area oval sobre a esfera.
void desenharArea(float latitude, float longitude,
                  float largura, float altura) {
    glBegin(GL_TRIANGLE_FAN);
    pontoNaTerra(latitude, longitude, 0.609f);

    for (int i = 0; i <= 48; i++) {
        float a = 2 * PI * i / 48;

        pontoNaTerra(latitude + altura * std::sin(a),
                     longitude + largura * std::cos(a),
                     0.609f);
    }
    glEnd();
}

void desenharTerra() {
    // Oceanos.
    glColor3f(0.05f, 0.38f, 0.85f);
    glutSolidSphere(0.6, 48, 32);

    // Areas verdes ilustrativas.
    glColor3f(0.2f, 0.65f, 0.3f);
    desenharArea(35, 20, 25, 18);
    desenharArea(8, 35, 16, 22);
    desenharArea(-25, 42, 10, 18);
    desenharArea(40, 155, 35, 17);
    desenharArea(5, 145, 17, 23);
    desenharArea(-32, -130, 18, 10);
}

void desenharOrbita() {
    glDisable(GL_LIGHTING);
    glColor3f(0.24f, 0.3f, 0.4f);

    glBegin(GL_LINE_LOOP);
    for (int i = 0; i < 180; i++) {
        float a = 2 * PI * i / 180;
        glVertex3f(4 * std::cos(a), 0, 4 * std::sin(a));
    }
    glEnd();
}

void desenhar() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    desenharEstrelas();

    // Afasta e inclina a cena para enxergar a orbita.
    glTranslatef(0, 0, -15);
    glRotatef(30, 1, 0, 0);

    GLfloat posicaoSol[] = {0, 0, 0, 1};
    glLightfv(GL_LIGHT0, GL_POSITION, posicaoSol);

    desenharOrbita();
    desenharSol();

    if (luzLigada)
        glEnable(GL_LIGHTING);
    else
        glDisable(GL_LIGHTING);

    glPushMatrix();

    glRotatef(angulo, 0, 1, 0);
    glTranslatef(4, 0, 0);
    glRotatef(-angulo, 0, 1, 0);

    // Inclinacao ilustrativa do eixo e rotacao propria.
    glRotatef(23.5f, 0, 0, 1);
    glRotatef(rotacao, 0, 1, 0);

    desenharTerra();
    glPopMatrix();

    glutSwapBuffers();
}

void redimensionar(int largura, int altura) {
    if (altura < 1) altura = 1;
    if (largura < 1) largura = 1;

    glViewport(0, 0, largura, altura);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    float proporcao = (float)largura / altura;
    float campo = 45;

    if (proporcao < 1)
        campo = 2 * std::atan(std::tan(PI / 8) / proporcao)
                * 180 / PI;

    gluPerspective(campo, proporcao, 1, 60);
    glMatrixMode(GL_MODELVIEW);
}

void atualizar(int) {
    int agora = glutGet(GLUT_ELAPSED_TIME);
    float segundos = (agora - tempoAnterior) / 1000.0f;
    tempoAnterior = agora;

    if (!pausado) {
        angulo = std::fmod(angulo + 18 * segundos, 360.0f);
        rotacao = std::fmod(rotacao + 45 * segundos, 360.0f);
    }

    glutPostRedisplay();
    glutTimerFunc(16, atualizar, 0);
}

void teclado(unsigned char tecla, int, int) {
    if (tecla == 27) std::exit(0);

    if (tecla == ' ')
        pausado = !pausado;

    if (tecla == 'l' || tecla == 'L')
        luzLigada = !luzLigada;

    if (tecla == 'r' || tecla == 'R') {
        angulo = 0;
        rotacao = 0;
    }

    tempoAnterior = glutGet(GLUT_ELAPSED_TIME);
    glutPostRedisplay();
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(950, 700);

    glutCreateWindow(
        "Terra e Sol | Espaco: pausa | L: luz | R: reinicia | Esc: sai"
    );

    glClearColor(0.015f, 0.02f, 0.045f, 1);
    glEnable(GL_DEPTH_TEST);
    configurarLuz();

    glutDisplayFunc(desenhar);
    glutReshapeFunc(redimensionar);
    glutKeyboardFunc(teclado);

    tempoAnterior = glutGet(GLUT_ELAPSED_TIME);
    glutTimerFunc(16, atualizar, 0);

    glutMainLoop();
    return 0;
}